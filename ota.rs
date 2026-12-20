use serde::Deserialize;
use std::io::Read;

const RELEASE_API: &str = "https://api.github.com/repos/SamLaStreet/GTA-RP-by-Sam/releases/latest";
const USER_AGENT: &str = "GTA-RP-by-Sam";

#[derive(Debug, Clone)]
pub struct ReleaseInfo {
    pub tag: String,
    pub name: String,
    pub page_url: String,
    pub asset_name: String,
    pub asset_url: String,
    pub sha256: Option<String>,
}

#[derive(Deserialize)]
struct GithubRelease {
    tag_name: String,
    name: Option<String>,
    html_url: String,
    draft: bool,
    prerelease: bool,
    assets: Vec<GithubAsset>,
}

#[derive(Deserialize)]
struct GithubAsset {
    name: String,
    browser_download_url: String,
    digest: Option<String>,
}

/// Checks the latest published stable GitHub release. Drafts and prereleases are
/// rejected even if GitHub's "latest" endpoint is ever configured unexpectedly.
pub fn latest_release() -> Result<ReleaseInfo, String> {
    let response = ureq::get(RELEASE_API)
        .set("User-Agent", USER_AGENT)
        .set("Accept", "application/vnd.github+json")
        .call()
        .map_err(|e| format!("GitHub release check failed: {e}"))?;

    let mut body = String::new();
    response.into_reader().read_to_string(&mut body)
        .map_err(|e| format!("Could not read GitHub response: {e}"))?;
    let release: GithubRelease = serde_json::from_str(&body)
        .map_err(|e| format!("Invalid GitHub release response: {e}"))?;

    if release.draft || release.prerelease {
        return Err("The latest GitHub release is not a stable release.".into());
    }

    let asset = release.assets.iter()
        .find(|a| a.name.ends_with("-portable.zip"))
        .ok_or_else(|| "The latest stable release has no portable ZIP package.".to_string())?;

    let sha256 = asset.digest.as_deref()
        .and_then(|d| d.strip_prefix("sha256:"))
        .map(|s| s.to_ascii_lowercase())
        .ok_or_else(|| "GitHub did not provide a SHA-256 digest for this update package.".to_string())?;

    Ok(ReleaseInfo {
        tag: release.tag_name,
        name: release.name.unwrap_or_default(),
        page_url: release.html_url,
        asset_name: asset.name.clone(),
        asset_url: asset.browser_download_url.clone(),
        sha256: Some(sha256),
    })
}

/// Extracts only the updater helper from the downloaded portable ZIP.
/// This lets installations from pre-OTA versions update without already having
/// an updater executable beside the main application.
pub fn extract_updater(archive_path: &std::path::Path, destination: &std::path::Path) -> Result<(), String> {
    let file = std::fs::File::open(archive_path)
        .map_err(|e| format!("Cannot open update package: {e}"))?;
    let mut archive = zip::ZipArchive::new(file)
        .map_err(|e| format!("Invalid update ZIP: {e}"))?;
    for index in 0..archive.len() {
        let mut entry = archive.by_index(index)
            .map_err(|e| format!("Cannot read update package: {e}"))?;
        let name = entry.name().replace('\\', "/");
        if entry.is_dir() || !name.rsplit('/').next().unwrap_or("").eq_ignore_ascii_case("gta-rp-updater.exe") {
            continue;
        }
        let mut output = std::fs::OpenOptions::new().write(true).create_new(true).open(destination)
            .map_err(|e| format!("Cannot create updater helper at {}: {e}", destination.display()))?;
        std::io::copy(&mut entry, &mut output)
            .map_err(|e| format!("Cannot extract updater helper: {e}"))?;
        output.sync_all().map_err(|e| format!("Cannot finish writing updater helper: {e}"))?;
        return Ok(());
    }
    Err("The update package does not contain gta-rp-updater.exe.".into())
}

/// Supports the project's public tags, including v0.3.5-hotfix1.
/// Returns true only when the remote version is newer.
pub fn is_newer(remote: &str, installed: &str) -> bool {
    fn parse(value: &str) -> Option<(u64, u64, u64, u64)> {
        let v = value.trim().strip_prefix('v').unwrap_or(value.trim());
        let (base, hotfix) = match v.split_once("-hotfix") {
            Some((base, suffix)) => (base, suffix.parse::<u64>().ok()?),
            None => (v, 0),
        };
        let mut parts = base.split('.');
        let major = parts.next()?.parse().ok()?;
        let minor = parts.next()?.parse().ok()?;
        let patch = parts.next()?.parse().ok()?;
        if parts.next().is_some() { return None; }
        Some((major, minor, patch, hotfix))
    }
    match (parse(remote), parse(installed)) {
        (Some(r), Some(i)) => r > i,
        _ => false,
    }
}

/// Downloads the release archive to the supplied path and verifies GitHub's
/// SHA-256 asset digest when GitHub provides one.
pub fn download_verified(release: &ReleaseInfo, destination: &std::path::Path) -> Result<(), String> {
    use sha2::{Digest, Sha256};
    use std::{fs::File, io::Write};

    let response = ureq::get(&release.asset_url)
        .set("User-Agent", USER_AGENT)
        .call()
        .map_err(|e| format!("Update download failed: {e}"))?;

    let mut file = File::create(destination)
        .map_err(|e| format!("Could not create update archive: {e}"))?;
    let mut hasher = Sha256::new();
    let mut reader = response.into_reader();
    let mut buffer = [0u8; 32 * 1024];
    loop {
        let count = reader.read(&mut buffer)
            .map_err(|e| format!("Update download interrupted: {e}"))?;
        if count == 0 { break; }
        file.write_all(&buffer[..count])
            .map_err(|e| format!("Could not save update archive: {e}"))?;
        hasher.update(&buffer[..count]);
    }
    file.sync_all().map_err(|e| format!("Could not flush update archive: {e}"))?;

    if let Some(expected) = &release.sha256 {
        let actual = format!("{:x}", hasher.finalize());
        if &actual != expected {
            let _ = std::fs::remove_file(destination);
            return Err("Update package integrity check failed (SHA-256 mismatch).".into());
        }
    }
    Ok(())
}

#[cfg(test)]
mod tests {
    use super::is_newer;

    #[test]
    fn compares_release_and_hotfix_versions() {
        assert!(is_newer("v0.4.0", "v0.3.5-hotfix1"));
        assert!(is_newer("v0.3.5-hotfix2", "v0.3.5-hotfix1"));
        assert!(is_newer("v0.3.5-hotfix1", "v0.3.5"));
        assert!(!is_newer("v0.3.5-hotfix1", "v0.3.5-hotfix1"));
        assert!(!is_newer("not-a-version", "v0.3.5"));
    }
}
