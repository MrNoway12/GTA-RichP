use serde::Deserialize;
use std::{
    io::Read,
    sync::{Mutex, OnceLock},
    time::{Duration, Instant},
};

const RELEASE_API: &str = "https://api.github.com/repos/MrNoway12/GTA-RichP/releases";
const USER_AGENT: &str = "GTA-RichP";
const RELEASE_CACHE_TTL: Duration = Duration::from_secs(90);
const RELEASE_REQUEST_TIMEOUT: Duration = Duration::from_secs(8);
static RELEASE_CACHE: OnceLock<Mutex<Option<(Instant, Vec<ReleaseInfo>)>>> = OnceLock::new();

#[derive(Debug, Clone)]
pub struct ReleaseInfo {
    pub tag: String,
    pub name: String,
    pub page_url: String,
    pub asset_name: String,
    pub asset_url: String,
    pub sha256: Option<String>,
    pub published_at: String,
}

#[derive(Deserialize)]
struct GithubRelease {
    tag_name: String,
    name: Option<String>,
    html_url: String,
    draft: bool,
    prerelease: bool,
    published_at: Option<String>,
    assets: Vec<GithubAsset>,
}

#[derive(Deserialize)]
struct GithubAsset {
    name: String,
    browser_download_url: String,
    digest: Option<String>,
}

/// Lists published stable and prerelease packages, newest first.
pub fn releases() -> Result<Vec<ReleaseInfo>, String> {
    let cache = RELEASE_CACHE.get_or_init(|| Mutex::new(None));
    if let Ok(guard) = cache.lock() {
        if let Some((saved_at, releases)) = guard.as_ref() {
            if saved_at.elapsed() < RELEASE_CACHE_TTL {
                return Ok(releases.clone());
            }
        }
    }

    let agent = ureq::AgentBuilder::new()
        .timeout_connect(RELEASE_REQUEST_TIMEOUT)
        .timeout_read(RELEASE_REQUEST_TIMEOUT)
        .build();
    let response = agent.get(RELEASE_API)
        .set("User-Agent", USER_AGENT)
        .set("Accept", "application/vnd.github+json").call()
        .map_err(|e| format!("GitHub release check failed: {e}"))?;
    let mut body = String::new();
    response.into_reader().read_to_string(&mut body)
        .map_err(|e| format!("Could not read GitHub response: {e}"))?;
    let all: Vec<GithubRelease> = serde_json::from_str(&body)
        .map_err(|e| format!("Invalid GitHub releases response: {e}"))?;
    let parsed: Vec<ReleaseInfo> = all.into_iter().filter_map(|release| {
        if release.draft { return None; }
        let asset = release.assets.iter().find(|item| item.name.ends_with("-portable.zip"))?;
        let sha256 = asset.digest.as_deref().and_then(|d| d.strip_prefix("sha256:")).map(|v| v.to_ascii_lowercase());
        Some(ReleaseInfo { tag: release.tag_name, name: release.name.unwrap_or_default(),
            page_url: release.html_url, asset_name: asset.name.clone(), asset_url: asset.browser_download_url.clone(),
            sha256, published_at: release.published_at.unwrap_or_default() })
    }).collect();
    let mut parsed = parsed;
    parsed.sort_by(|a,b| {
        // sort_by expects Less when the left-hand version belongs first.
        // Compare semantic versions directly so both channels are newest-first.
        let a_is_newer = is_newer(&a.tag, &b.tag);
        let b_is_newer = is_newer(&b.tag, &a.tag);
        match (a_is_newer, b_is_newer) {
            (true, false) => std::cmp::Ordering::Less,
            (false, true) => std::cmp::Ordering::Greater,
            _ => b.published_at.cmp(&a.published_at),
        }
    });
    if let Ok(mut guard) = cache.lock() {
        *guard = Some((Instant::now(), parsed.clone()));
    }
    Ok(parsed)
}
pub fn latest_release(channel: &str) -> Result<ReleaseInfo, String> {
    releases()?.into_iter().find(|r| is_supported_release(&r.tag) && matches_channel(&r.tag, channel))
        .ok_or_else(|| format!("No supported published {} release with a portable ZIP package is available.", channel))
}
pub fn release_by_tag(tag: &str, channel: &str) -> Result<ReleaseInfo, String> {
    releases()?.into_iter().find(|r| r.tag == tag && is_supported_release(&r.tag)
        && matches_channel(&r.tag, channel))
        .ok_or_else(|| format!("Release {tag} is unavailable, unsupported, or does not belong to the {channel} channel."))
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
    fn parse(value: &str) -> Option<(u64,u64,u64,u8,u64,u64,u64)> {
        let value=value.trim().strip_prefix("v").unwrap_or(value.trim());
        let (base, suffix)=value.split_once("-").map(|(a,b)|(a,Some(b))).unwrap_or((value,None));
        let mut parts=base.split(".");
        let major=parts.next()?.parse().ok()?;
        let minor=parts.next()?.parse().ok()?;
        let patch=parts.next()?.parse().ok()?;
        if parts.next().is_some(){return None;}
        match suffix {
            Some(s) if s.starts_with("alpha.") || s.starts_with("beta.") || s.starts_with("rc.") => {
                // Prerelease ordering: channel, sequence, revision, then hotfix.
                let (prefix, stage) = if s.starts_with("alpha.") { (6, 0) }
                    else if s.starts_with("beta.") { (5, 1) }
                    else { (3, 2) };
                let sequence = &s[prefix..];
                let (release, fix) = if let Some((v, h)) = sequence.split_once("hotfix") {
                    (v, h)
                } else if let Some((v, h)) = sequence.split_once("hf") {
                    (v, h)
                } else { (sequence, "0") };
                let mut revisions = release.split('.');
                let number = revisions.next()?.parse().ok()?;
                let revision = match revisions.next() { Some(v) => v.parse().ok()?, None => 0 };
                if revisions.next().is_some() { return None; }
                Some((major, minor, patch, stage, number, revision, fix.parse().ok()?))
            },
            Some(s) if s.starts_with("hotfix") => Some((major, minor, patch, 4, s[6..].parse().ok()?, 0, 0)),
            Some(s) if s.starts_with("hf") => Some((major, minor, patch, 4, s[2..].parse().ok()?, 0, 0)),
            None => Some((major, minor, patch, 3, 0, 0, 0)),
            _ => None,
        }
    }
    match (parse(remote),parse(installed)){(Some(r),Some(i))=>r>i,_=>false}
}

/// Returns whether a version tag is a prerelease (beta, alpha, or release candidate).
pub fn is_prerelease(value: &str) -> bool {
    let value = value.trim().strip_prefix("v").unwrap_or(value.trim());
    match value.split_once('-') {
        Some((_, suffix)) => suffix.starts_with("beta.")
            || suffix.starts_with("alpha.")
            || suffix.starts_with("rc."),
        None => false,
    }
}

/// Returns whether a release tag belongs to the selected update channel.
/// v0.5.3 HF1 is the minimum supported Stable/Beta release. Alpha discovery
/// begins at v0.5.5-alpha.1, the agreed Alpha foundation. Older packages are
/// intentionally hidden from the in-app version selector.
pub fn is_supported_release(value: &str) -> bool {
    if matches_channel(value, "alpha") {
        // Alpha begins from the agreed v0.5.5 foundation; do not expose
        // earlier experimental tags even if they are newer than Stable v0.5.3 HF1.
        value.trim().trim_start_matches('v') == "0.5.5-alpha.1"
            || is_newer(value, "v0.5.5-alpha.1")
    } else {
        value.trim().trim_start_matches('v') == "0.5.3-hf1"
            || is_newer(value, "v0.5.3-hf1")
    }
}

/// Returns whether a release tag belongs to the selected channel, independent
/// of whether it meets the current updater's minimum supported version.
pub fn matches_channel(value: &str, channel: &str) -> bool {
    let value = value.trim().strip_prefix("v").unwrap_or(value.trim());
    let suffix = value.split_once('-').map(|(_, suffix)| suffix);
    match channel {
        "alpha" => suffix.is_some_and(|s| s.starts_with("alpha.")),
        "beta" => suffix.is_some_and(|s| s.starts_with("beta.") || s.starts_with("rc.")),
        "stable" => suffix.is_none() || suffix.is_some_and(|s| s.starts_with("hf") || s.starts_with("hotfix")),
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
    let expected = release.sha256.as_ref().ok_or_else(|| "GitHub did not provide a SHA-256 digest for this update package.".to_string())?;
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

    let actual = format!("{:x}", hasher.finalize());
    if &actual != expected {
        let _ = std::fs::remove_file(destination);
        return Err("Update package integrity check failed (SHA-256 mismatch).".into());
    }
    Ok(())
}

#[cfg(test)]
mod tests {
    use super::{is_newer, is_prerelease, is_supported_release, matches_channel, releases, ReleaseInfo};

    #[test]
    fn compares_release_and_hotfix_versions() {
        assert!(is_newer("v0.4.0", "v0.3.5-hotfix1"));
        assert!(is_newer("v0.3.5-hotfix2", "v0.3.5-hotfix1"));
        assert!(is_newer("v0.5.3-hf1", "v0.5.3"));
        assert!(is_newer("v0.5.3-hf2", "v0.5.3-hf1"));
        assert!(is_newer("v0.3.5-hotfix1", "v0.3.5"));
        assert!(!is_newer("v0.3.5-hotfix1", "v0.3.5-hotfix1"));
        assert!(!is_newer("not-a-version", "v0.3.5"));
        assert!(is_newer("v0.4.5-beta.1", "v0.4.4"));
        assert!(is_newer("v0.5.5-alpha.2", "v0.5.5-alpha.1"));
        assert!(is_newer("v0.5.5-alpha.2.1hf1", "v0.5.5-alpha.2"));
        assert!(is_newer("v0.5.5-alpha.2.1hf2", "v0.5.5-alpha.2.1hf1"));
        assert!(is_newer("v0.5.5-alpha.1hotfix1", "v0.5.5-alpha.1"));
        assert!(is_newer("v0.5.5-alpha.1hotfix2", "v0.5.5-alpha.1hotfix1"));
        assert!(!is_newer("v0.5.5-alpha.1hotfix1", "v0.5.5-alpha.1hotfix1"));
        assert!(!is_newer("v0.5.5-alpha.1", "v0.5.5"));
        assert!(is_newer("v0.5.5-beta.1", "v0.5.5-alpha.1"));
        assert!(is_newer("v0.5.5-rc.1", "v0.5.5-beta.1"));
        assert!(is_newer("v0.4.5", "v0.4.5-beta.1"));
        assert!(is_newer("v0.5.0-beta.2", "v0.5.0-beta.1"));
        assert!(is_newer("v0.5.0-beta.6hotfix1", "v0.5.0-beta.6"));
        assert!(is_newer("v0.5.0-beta.7", "v0.5.0-beta.6hotfix1"));
        assert!(is_newer("v0.5.0-rc.1", "v0.5.0-beta.7"));
        assert!(is_newer("v0.5.0-rc.2", "v0.5.0-rc.1"));
        assert!(is_newer("v0.5.0", "v0.5.0-rc.1"));
        assert!(!is_newer("v0.5.0-beta.7", "v0.5.0-rc.1"));
        assert!(!is_newer("v0.5.0-beta.6hotfix1", "v0.5.0-beta.6hotfix1"));
        assert!(!is_newer("v0.4.5-beta.1", "v0.4.5"));
    }

    #[test]
    fn sorts_newest_versions_before_older_versions_for_both_channels() {
        let mut versions = vec!["v0.4.5", "v0.4.8", "v0.4.6-hotfix1", "v0.4.7"];
        versions.sort_by(|a,b| {
            if is_newer(a,b) { std::cmp::Ordering::Less }
            else if is_newer(b,a) { std::cmp::Ordering::Greater }
            else { std::cmp::Ordering::Equal }
        });
        assert_eq!(versions, vec!["v0.4.8", "v0.4.7", "v0.4.6-hotfix1", "v0.4.5"]);

        let mut beta = vec!["v0.5.0-beta.5", "v0.5.0-beta.7", "v0.5.0-beta.6hotfix1"];
        beta.sort_by(|a,b| {
            if is_newer(a,b) { std::cmp::Ordering::Less }
            else if is_newer(b,a) { std::cmp::Ordering::Greater }
            else { std::cmp::Ordering::Equal }
        });
        assert_eq!(beta, vec!["v0.5.0-beta.7", "v0.5.0-beta.6hotfix1", "v0.5.0-beta.5"]);
    }

    #[test]
    fn excludes_releases_older_than_updater_introduction() {
        assert!(!is_supported_release("v0.4.4"));
        assert!(!is_supported_release("v0.4.5"));
        assert!(!is_supported_release("v0.5.0-beta.7"));
        assert!(!is_supported_release("v0.5.0-rc.2"));
        assert!(!is_supported_release("v0.5.3"));
        assert!(is_supported_release("v0.5.3-hf1"));
        assert!(is_supported_release("v0.5.4"));
        assert!(is_supported_release("v0.6.0-beta.1"));
        assert!(!is_supported_release("v0.5.4-alpha.1"));
        assert!(is_supported_release("v0.5.5-alpha.1"));
        assert!(is_supported_release("v0.5.6-alpha.1"));
        assert!(matches_channel("v0.5.3-hf1", "stable"));
        assert!(matches_channel("v0.5.3", "stable"));
        assert!(matches_channel("v0.5.0-beta.7", "beta"));
        assert!(!is_supported_release("v0.5.3"));
        assert!(!is_supported_release("v0.5.0-beta.7"));
    }

    #[test]
    fn detects_prerelease_tags() {
        assert!(is_prerelease("v0.5.0-beta.1"));
        assert!(is_prerelease("0.5.0-alpha.2"));
        assert!(is_prerelease("v0.5.0-rc.1"));
        assert!(!is_prerelease("v0.4.6"));
        assert!(!is_prerelease("v0.4.6-hotfix1"));
        assert!(!is_prerelease("v0.5.0-preview.1"));
        assert!(!is_prerelease("not-a-version"));
    }

    #[test]
    fn validates_release_channel_membership() {
        assert!(matches_channel("v0.4.6", "stable"));
        assert!(matches_channel("v0.4.6-hotfix1", "stable"));
        assert!(matches_channel("v0.5.3-hf1", "stable"));
        assert!(matches_channel("v0.5.0-beta.1", "beta"));
        assert!(matches_channel("v0.5.0-alpha.1", "alpha"));
        assert!(!matches_channel("v0.5.0-alpha.1", "beta"));
        assert!(matches_channel("v0.5.0-rc.1", "beta"));
        assert!(matches_channel("v0.5.0-beta.1", "beta"));
        assert!(!matches_channel("v0.5.0-beta.1", "stable"));
        assert!(!matches_channel("v0.4.6", "beta"));
        assert!(!matches_channel("v0.4.6", "unknown"));
    }
}
