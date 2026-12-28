#![cfg_attr(windows, windows_subsystem = "windows")]

use std::{env, fs, io::Read, path::{Component, Path, PathBuf}, process::Command, time::Duration};
use zip::ZipArchive;

#[cfg(windows)]
fn wait_for_processes(processes: &[(u32, &'static str)]) -> Result<(), String> {
    use winapi::um::{handleapi::CloseHandle, processthreadsapi::OpenProcess, synchapi::WaitForSingleObject};
    use winapi::um::winnt::SYNCHRONIZE;
    for (pid, label) in processes {
        if *pid == 0 { continue; }
        unsafe {
            let handle = OpenProcess(SYNCHRONIZE, 0, *pid);
            if handle.is_null() {
                let error = winapi::um::errhandlingapi::GetLastError();
                // ERROR_INVALID_PARAMETER means the process has already exited.
                if error == 87 { continue; }
                return Err(format!("Cannot wait for {label} process {pid} to close (Windows error {error})."));
            }
            let result = WaitForSingleObject(handle, 30_000);
            CloseHandle(handle);
            if result == 0 { continue; }
            if result == 258 {
                return Err(format!("Timed out waiting for {label} process {pid} to close."));
            }
            return Err(format!("Could not confirm that {label} process {pid} closed (Windows wait result {result})."));
        }
    }
    Ok(())
}
#[cfg(not(windows))]
fn wait_for_processes(_: &[(u32, &'static str)]) -> Result<(), String> { Ok(()) }

fn log_event(install_dir: &Path, level: &str, message: &str) {
    use std::io::Write;
    let path = install_dir.join("logs").join("updater.log");
    if let Some(parent) = path.parent() { let _ = fs::create_dir_all(parent); }
    if let Ok(mut file) = fs::OpenOptions::new().create(true).append(true).open(path) {
        let timestamp = std::time::SystemTime::now()
            .duration_since(std::time::UNIX_EPOCH).unwrap_or_default().as_secs();
        let _ = writeln!(file, "[{timestamp}] [{level}] {message}");
        let _ = file.flush();
    }
}

fn safe_relative(name: &str) -> Result<PathBuf, String> {
    let normalized = name.replace('\\', "/");
    let path = Path::new(&normalized);
    let mut parts = path.components();
    let _package_root = parts.next();
    let mut relative = PathBuf::new();
    for component in parts {
        match component {
            Component::Normal(part) => relative.push(part),
            Component::CurDir => {},
            _ => return Err(format!("Unsafe path in update archive: {name}")),
        }
    }
    if relative.as_os_str().is_empty() { return Err(format!("Invalid path in update archive: {name}")); }
    Ok(relative)
}

fn safe_extract(archive_path: &Path, staging: &Path, include_default_settings: bool) -> Result<Vec<PathBuf>, String> {
    let file = fs::File::open(archive_path).map_err(|e| format!("Cannot open update archive: {e}"))?;
    let mut archive = ZipArchive::new(file).map_err(|e| format!("Invalid update ZIP: {e}"))?;
    let mut files = Vec::new();
    let mut found_exe = false;
    let mut found_icon = false;
    for index in 0..archive.len() {
        let mut entry = archive.by_index(index).map_err(|e| format!("Cannot read ZIP entry: {e}"))?;
        if entry.is_dir() { continue; }
        let relative = safe_relative(entry.name())?;
        if relative == Path::new("config/settings.json") && !include_default_settings { continue; }
        if relative == Path::new("GTA-RichP.exe") { found_exe = true; }
        if relative == Path::new("icon.ico") { found_icon = true; }
        let target = staging.join(&relative);
        if let Some(parent) = target.parent() {
            fs::create_dir_all(parent).map_err(|e| format!("Cannot create staging folder: {e}"))?;
        }
        let mut output = fs::File::create(&target).map_err(|e| format!("Cannot stage update file: {e}"))?;
        std::io::copy(&mut entry, &mut output).map_err(|e| format!("Cannot extract update file: {e}"))?;
        files.push(relative);
    }
    if !found_exe { return Err("Update ZIP does not contain GTA-RichP.exe.".into()); }
    if !found_icon { return Err("Update ZIP does not contain icon.ico; installation was stopped to protect the application and tray icons.".into()); }
    Ok(files)
}

fn read_installed_channel(install_dir: &Path) -> Result<String, String> {
    let marker = install_dir.join("release-channel.txt");
    if marker.is_file() {
        let channel = fs::read_to_string(marker).map_err(|e| format!("Cannot read installed release channel: {e}"))?;
        let channel = channel.trim();
        if ["stable", "beta", "alpha"].contains(&channel) { return Ok(channel.to_string()); }
        return Err("The installed release-channel.txt contains an unknown channel.".into());
    }
    if let Some(channel) = option_env!("APP_RELEASE_CHANNEL") {
        if ["stable", "beta", "alpha"].contains(&channel) { return Ok(channel.to_string()); }
    }
    let version = read_installed_version(install_dir);
    let raw = fs::read_to_string(install_dir.join("config/settings.json")).unwrap_or_default();
    let settings: serde_json::Value = serde_json::from_str(&raw).unwrap_or_default();
    let preference = settings.get("update_channel").and_then(|v| v.as_str());
    Ok(legacy_channel_from_version(&version, preference))
}

fn legacy_channel_from_version(version: &str, saved_preference: Option<&str>) -> String {
    if version.contains("-alpha.") { return "alpha".into(); }
    if version.contains("-beta.") || version.contains("-rc.") { return "beta".into(); }
    // Stable hotfix tags are final Stable releases even when an older saved
    // update preference still says Beta.
    if version.contains("-hf") || version.contains("-hotfix") { return "stable".into(); }
    if saved_preference == Some("beta") { return "beta".into(); }
    "stable".into()
}

fn read_installed_version(install_dir: &Path) -> String {
    fs::read_to_string(install_dir.join("release-version.txt"))
        .map(|v| v.trim().to_string())
        .ok().filter(|v| !v.is_empty())
        .unwrap_or_else(|| env!("CARGO_PKG_VERSION").to_string())
}


fn set_settings_channel(settings_path: &Path, channel: &str) -> Result<(), String> {
    if !["stable", "beta", "alpha"].contains(&channel) {
        return Err("Cannot save an unknown update channel.".into());
    }
    let raw = fs::read_to_string(settings_path)
        .map_err(|e| format!("Cannot read user settings before updating the release channel: {e}"))?;
    let mut settings: serde_json::Value = serde_json::from_str(&raw)
        .map_err(|e| format!("Cannot parse user settings before updating the release channel: {e}"))?;
    settings["update_channel"] = serde_json::Value::from(channel);
    fs::write(settings_path, serde_json::to_string_pretty(&settings)
        .map_err(|e| format!("Cannot serialize user settings: {e}"))?)
        .map_err(|e| format!("Cannot save the installed release channel: {e}"))
}

fn read_archive_metadata(archive_path: &Path) -> Result<(String, String), String> {
    let file = fs::File::open(archive_path).map_err(|e| format!("Cannot open update archive: {e}"))?;
    let mut archive = ZipArchive::new(file).map_err(|e| format!("Invalid update ZIP: {e}"))?;
    let mut channel = None;
    let mut version = None;
    let mut inferred_version = None;
    for index in 0..archive.len() {
        let mut entry = archive.by_index(index).map_err(|e| format!("Cannot read ZIP entry: {e}"))?;
        let name = entry.name().replace('\\', "/");
        if let Some(root) = name.split('/').next() {
            if let Some(value) = root.strip_prefix("GTA-RichP-v") {
                if !value.is_empty() { inferred_version = Some(value.to_string()); }
            }
        }
        let filename = name.rsplit('/').next().unwrap_or("");
        if filename == "release-channel.txt" {
            let mut value = String::new();
            entry.read_to_string(&mut value).map_err(|e| format!("Cannot read release channel from update package: {e}"))?;
            channel = Some(value.trim().to_string());
        } else if filename == "release-version.txt" {
            let mut value = String::new();
            entry.read_to_string(&mut value).map_err(|e| format!("Cannot read release version from update package: {e}"))?;
            version = Some(value.trim().to_string());
        }
    }
    let version = version.or(inferred_version).ok_or_else(|| "Update package is missing release-version metadata.".to_string())?;
    let channel = channel.unwrap_or_else(|| {
        if version.contains("-alpha.") { "alpha".into() }
        else if version.contains("-beta.") || version.contains("-rc.") { "beta".into() }
        else { "stable".into() }
    });
    if !["stable", "beta", "alpha"].contains(&channel.as_str()) {
        return Err("Update package declares an unknown release channel.".into());
    }
    Ok((channel, version))
}

fn alpha_version_key(value: &str) -> Option<(u64, u64, u64, u64, u64, u64)> {
    let value = value.trim().strip_prefix('v').unwrap_or(value.trim());
    let (base, suffix) = value.split_once("-alpha.")?;
    let mut parts = base.split('.');
    let major = parts.next()?.parse().ok()?;
    let minor = parts.next()?.parse().ok()?;
    let patch = parts.next()?.parse().ok()?;
    if parts.next().is_some() { return None; }
    let (release, hotfix) = if let Some((number, fix)) = suffix.split_once("hotfix") {
        (number, fix)
    } else if let Some((number, fix)) = suffix.split_once("hf") {
        (number, fix)
    } else { (suffix, "0") };
    let mut release_parts = release.split('.');
    let sequence = release_parts.next()?.parse().ok()?;
    let revision = match release_parts.next() {
        Some(value) => value.parse().ok()?,
        None => 0,
    };
    if release_parts.next().is_some() { return None; }
    Some((major, minor, patch, sequence, revision, hotfix.parse().ok()?))
}

fn validate_channel_transition(
    current: &str, target: &str, alpha_opt_in: bool, current_version: &str, target_version: &str,
) -> Result<(), String> {
    match (current, target) {
        ("alpha", "alpha") => {
            match (alpha_version_key(current_version), alpha_version_key(target_version)) {
                (Some(current), Some(target)) if target > current => Ok(()),
                _ => Err("Alpha installations can only update to a newer Alpha build. Downgrades and channel changes are disabled.".into()),
            }
        }
        ("alpha", "stable") => Ok(()),
        ("alpha", "beta") => Err("Alpha installations can return to Stable, but cannot switch directly to Beta.".into()),
        ("stable", "alpha") if alpha_opt_in => {
            match alpha_version_key(target_version) {
                Some(target) if target >= (0, 5, 5, 1, 0, 0) => Ok(()),
                _ => Err("The first supported Alpha build is v0.5.5-alpha.1.".into()),
            }
        }
        ("stable", "alpha") => Err("Joining Alpha requires a deliberate opt-in from the Stable application.".into()),
        ("beta", "alpha") => Err("Beta installations cannot switch directly to Alpha.".into()),
        ("stable" | "beta", "stable" | "beta") => Ok(()),
        _ => Err("The installed or target release channel is invalid.".into()),
    }
}

fn rollback(install_dir: &Path, backup: &Path) {
    let manifest = fs::read_to_string(backup.join("manifest.txt")).unwrap_or_default();
    for line in manifest.lines() {
        let relative = match safe_relative(&format!("package/{line}")) { Ok(p) => p, Err(_) => continue };
        let current = install_dir.join(&relative);
        let saved = backup.join("files").join(&relative);
        let _ = fs::remove_file(&current);
        if saved.is_file() {
            if let Some(parent) = current.parent() { let _ = fs::create_dir_all(parent); }
            let _ = fs::copy(saved, current);
        }
    }
}

fn install(install_dir: &Path, archive: &Path) -> Result<PathBuf, String> {
    if !install_dir.join("config/settings.json").is_file() {
        return Err("The existing config/settings.json is missing; update was stopped.".into());
    }
    let current_channel = read_installed_channel(install_dir)?;
    let current_version = read_installed_version(install_dir);
    let (target_channel, target_version) = read_archive_metadata(archive)?;
    let raw_settings = fs::read_to_string(install_dir.join("config/settings.json")).unwrap_or_default();
    let settings: serde_json::Value = serde_json::from_str(&raw_settings).unwrap_or_default();
    let alpha_opt_in = settings.get("alpha_opt_in").and_then(|v| v.as_bool()).unwrap_or(false);
    validate_channel_transition(&current_channel, &target_channel, alpha_opt_in, &current_version, &target_version)?;
    let staging = install_dir.join(".gta-rp-update-staging");
    let backup = install_dir.join(".gta-rp-update-backup");
    let _ = fs::remove_dir_all(&staging);
    let _ = fs::remove_dir_all(&backup);
    fs::create_dir_all(&staging).map_err(|e| format!("Cannot create staging folder: {e}"))?;
    fs::create_dir_all(backup.join("files")).map_err(|e| format!("Cannot create backup folder: {e}"))?;
    let reset_to_stable = current_channel == "alpha" && target_channel == "stable";
    let files = match safe_extract(archive, &staging, reset_to_stable) {
        Ok(v) => v,
        Err(e) => { let _=fs::remove_dir_all(&staging);let _=fs::remove_dir_all(&backup);return Err(e); }
    };
    if reset_to_stable && !files.iter().any(|path| path == Path::new("config/settings.json")) {
        let _ = fs::remove_dir_all(&staging);
        let _ = fs::remove_dir_all(&backup);
        return Err("The selected Stable package is missing its default settings; Alpha reset was stopped.".into());
    }
    // Include the legacy GUI executable in rollback so RC.1 installs migrate safely.
    let legacy_exe = PathBuf::from("gta-rp-by-sam.exe");
    let remove_legacy_exe = install_dir.join(&legacy_exe).is_file()
        && !files.iter().any(|path| path == &legacy_exe);
    let mut manifest_files: Vec<PathBuf> = Vec::new();
    if remove_legacy_exe {
        let saved = backup.join("files").join(&legacy_exe);
        if let Some(parent) = saved.parent() { fs::create_dir_all(parent).map_err(|e| e.to_string())?; }
        fs::copy(install_dir.join(&legacy_exe), &saved)
            .map_err(|e| format!("Cannot back up legacy executable: {e}"))?;
        manifest_files.push(legacy_exe.clone());
    }
    // Preserve user settings for ordinary updates. Alpha -> Stable deliberately
    // installs the Stable package defaults, while retaining the Alpha settings
    // backup until the new application has successfully restarted.
    let settings_relative = PathBuf::from("config/settings.json");
    let settings_backup = backup.join("files").join(&settings_relative);
    if let Some(parent) = settings_backup.parent() {
        fs::create_dir_all(parent).map_err(|e| format!("Cannot create settings backup folder: {e}"))?;
    }
    fs::copy(install_dir.join(&settings_relative), &settings_backup)
        .map_err(|e| format!("Cannot back up user settings: {e}"))?;
    manifest_files.push(settings_relative.clone());

    // Always replace the installed metadata with the target package identity.
    // Older releases may not contain marker files; without this step a
    // downgrade could leave the newer package's channel/version markers behind.
    let channel_relative = PathBuf::from("release-channel.txt");
    let version_relative = PathBuf::from("release-version.txt");
    for relative in [&channel_relative, &version_relative] {
        if !manifest_files.iter().any(|entry| entry == relative) {
            let current = install_dir.join(relative);
            if current.is_file() {
                let saved = backup.join("files").join(relative);
                if let Some(parent) = saved.parent() {
                    fs::create_dir_all(parent).map_err(|e| format!("Cannot create metadata backup folder: {e}"))?;
                }
                fs::copy(&current, &saved)
                    .map_err(|e| format!("Cannot back up {}: {e}", relative.display()))?;
            }
            manifest_files.push(relative.clone());
        }
    }
    fs::write(backup.join("manifest.txt"), manifest_files.iter().map(|p|p.to_string_lossy()).collect::<Vec<_>>().join("\n"))
        .map_err(|e| format!("Cannot write update manifest: {e}"))?;
    for relative in &files {
        let new_file = staging.join(relative);
        let current = install_dir.join(relative);
        let saved = backup.join("files").join(relative);
        let already_backed_up = manifest_files.iter().any(|entry| entry == relative);
        if current.exists() && !already_backed_up {
            if let Some(parent)=saved.parent(){fs::create_dir_all(parent).map_err(|e|e.to_string())?;}
            if let Err(error)=fs::copy(&current,&saved){
                rollback(install_dir,&backup);
                return Err(format!("Cannot back up {}: {error}",relative.display()));
            }
        }
        if !already_backed_up {
            manifest_files.push(relative.clone());
            if let Err(error)=fs::write(
                backup.join("manifest.txt"),
                manifest_files.iter().map(|p|p.to_string_lossy()).collect::<Vec<_>>().join("\n")
            ) {
                rollback(install_dir,&backup);
                return Err(format!("Cannot update installation rollback manifest: {error}"));
            }
        }
        if current.exists() {
            if let Err(error)=fs::remove_file(&current){
                rollback(install_dir,&backup);
                return Err(format!("Cannot replace {}: {error}",relative.display()));
            }
        }
        if let Some(parent)=current.parent(){if let Err(error)=fs::create_dir_all(parent){rollback(install_dir,&backup);return Err(error.to_string());}}
        if let Err(error)=fs::rename(&new_file,&current){rollback(install_dir,&backup);return Err(format!("Installation failed while replacing {}: {error}",relative.display()));}
    }
    // Keep the selected update channel aligned with the package that was
    // actually installed. This prevents a preserved Beta preference from
    // relabelling a Stable hotfix after a downgrade.
    if !reset_to_stable {
        if let Err(error) = set_settings_channel(&install_dir.join(&settings_relative), &target_channel) {
            rollback(install_dir, &backup);
            return Err(error);
        }
    }
    for (relative, value) in [
        (&channel_relative, target_channel.as_str()),
        (&version_relative, target_version.as_str()),
    ] {
        if let Err(error) = fs::write(install_dir.join(relative), value) {
            rollback(install_dir, &backup);
            return Err(format!("Cannot write installed release metadata {}: {error}", relative.display()));
        }
    }
    // Back up and remove the old GUI executable only after new files are installed.
    if remove_legacy_exe {
        let current = install_dir.join(&legacy_exe);
        if let Err(error) = fs::remove_file(&current) {
            rollback(install_dir, &backup);
            return Err(format!("Cannot remove legacy executable: {error}"));
        }
    }
    let _ = fs::remove_dir_all(&staging);
    Ok(backup)
}

fn run() -> Result<(), String> {
    let args: Vec<String> = env::args().collect();
    if args.len() != 5 {
        return Err("Usage: gta-rp-updater.exe <backend-pid> <application-pid> <install-folder> <update-zip>".into());
    }
    let backend_pid = args[1].parse::<u32>().map_err(|_| "Invalid backend process ID.")?;
    let application_pid = args[2].parse::<u32>().map_err(|_| "Invalid application process ID.")?;
    let install_dir = PathBuf::from(&args[3]);
    let archive = PathBuf::from(&args[4]);
    if !install_dir.is_dir() || !archive.is_file() {
        return Err("Install folder or update archive was not found.".into());
    }

    let log_path = install_dir.join("logs").join("updater.log");
    if let Some(parent) = log_path.parent() { fs::create_dir_all(parent).map_err(|e| format!("Cannot create updater log folder: {e}"))?; }
    fs::write(&log_path, "").map_err(|e| format!("Cannot initialise updater log: {e}"))?;
    log_event(&install_dir, "INFO", "Updater helper started.");
    log_event(&install_dir, "INFO", &format!("Waiting for application process {application_pid} and backend process {backend_pid} to exit."));
    wait_for_processes(&[(application_pid, "GTA RichP application"), (backend_pid, "GTA RichP backend")])?;
    log_event(&install_dir, "INFO", "Application and backend processes have exited.");

    log_event(&install_dir, "INFO", "Preparing update package and backup.");
    let backup = install(&install_dir, &archive).map_err(|error| {
        log_event(&install_dir, "ERROR", &format!("Installation failed: {error}"));
        error
    })?;
    log_event(&install_dir, "INFO", "Update files installed successfully.");

    let app = install_dir.join("GTA-RichP.exe");
    let mut child = match Command::new(&app).current_dir(&install_dir).spawn() {
        Ok(child) => child,
        Err(error) => {
            rollback(&install_dir, &backup);
            let message = format!("Could not launch the updated GTA RichP application; previous files were restored: {error}");
            log_event(&install_dir, "ERROR", &message);
            return Err(message);
        }
    };
    // A successful CreateProcess call does not prove that the new application
    // can initialise. Keep the rollback snapshot until the GUI survives its
    // startup window; an immediate crash must restore the previous package.
    log_event(&install_dir, "INFO", "Updated application launched; checking startup health.");
    let startup_deadline = std::time::Instant::now() + Duration::from_secs(8);
    loop {
        match child.try_wait() {
            Ok(Some(status)) => {
                rollback(&install_dir, &backup);
                let message = format!("The updated application exited during startup ({status}); previous files were restored.");
                log_event(&install_dir, "ERROR", &message);
                return Err(message);
            }
            Ok(None) if std::time::Instant::now() < startup_deadline => {
                std::thread::sleep(Duration::from_millis(200));
            }
            Ok(None) => break,
            Err(error) => {
                rollback(&install_dir, &backup);
                let message = format!("Could not verify updated application startup; previous files were restored: {error}");
                log_event(&install_dir, "ERROR", &message);
                return Err(message);
            }
        }
    }
    log_event(&install_dir, "INFO", "Updated application remained running through the startup health window.");
    let _ = fs::remove_dir_all(&backup);
    let _ = fs::remove_file(&archive);
    log_event(&install_dir, "INFO", "Update completed; temporary files cleaned up.");
    Ok(())
}
#[cfg(windows)]
fn show_error(message:&str){
    use std::{ffi::OsStr,os::windows::ffi::OsStrExt};
    use winapi::um::winuser::{MessageBoxW,MB_ICONERROR,MB_OK};
    let text:Vec<u16>=OsStr::new(message).encode_wide().chain(Some(0)).collect();
    let title:Vec<u16>=OsStr::new("GTA RichP Updater").encode_wide().chain(Some(0)).collect();
    unsafe{MessageBoxW(std::ptr::null_mut(),text.as_ptr(),title.as_ptr(),MB_OK|MB_ICONERROR);}
}
#[cfg(not(windows))]
fn show_error(message:&str){eprintln!("GTA RP updater: {message}");}
fn main() {
    if let Err(error) = run() {
        let args: Vec<String> = env::args().collect();
        if args.len() == 5 {
            let install_dir = PathBuf::from(&args[3]);
            log_event(&install_dir, "ERROR", &error);
        }
        show_error(&error);
    }
}

#[cfg(test)]
mod tests {
    use super::{alpha_version_key, legacy_channel_from_version, safe_extract, validate_channel_transition};
    use std::{fs, io::Write, path::Path};
    use zip::{write::FileOptions, ZipWriter};

    #[test]
    fn enforces_alpha_channel_isolation() {
        assert!(validate_channel_transition("stable", "alpha", true, "0.5.4", "0.5.5-alpha.1").is_ok());
        assert!(validate_channel_transition("stable", "alpha", false, "0.5.4", "0.5.5-alpha.1").is_err());
        assert!(validate_channel_transition("stable", "alpha", true, "0.5.4", "0.5.4-alpha.99").is_err());
        assert!(validate_channel_transition("beta", "alpha", true, "0.5.4-beta.1", "0.5.5-alpha.1").is_err());
        assert!(validate_channel_transition("alpha", "stable", true, "0.5.5-alpha.1", "0.5.5").is_ok());
        assert!(validate_channel_transition("alpha", "beta", true, "0.5.5-alpha.1", "0.5.6-beta.1").is_err());
        assert!(validate_channel_transition("alpha", "alpha", false, "0.5.5-alpha.1", "0.5.5-alpha.2").is_ok());
        assert!(validate_channel_transition("alpha", "alpha", false, "0.5.5-alpha.2", "0.5.5-alpha.1").is_err());
        assert!(validate_channel_transition("alpha", "alpha", false, "invalid-version", "0.5.5-alpha.2").is_err());
        assert!(validate_channel_transition("alpha", "alpha", false, "0.5.5-alpha.1", "0.5.5-alpha.1hotfix1").is_ok());
        assert!(validate_channel_transition("beta", "stable", false, "0.5.4-beta.1", "0.5.4").is_ok());
    }

    #[test]
    fn alpha_to_stable_installs_clean_defaults_and_preserves_rollback() {
        let root = std::env::temp_dir().join(format!("gta-rp-alpha-reset-test-{}", std::process::id()));
        let _ = fs::remove_dir_all(&root);
        let install_dir = root.join("install");
        fs::create_dir_all(install_dir.join("config")).unwrap();
        fs::write(install_dir.join("config/settings.json"),
            r#"{"language":6,"update_channel":"alpha","alpha_opt_in":true,"custom_presence_profiles":[{"name":"tester"}],"automatic_activity_enabled":true}"#).unwrap();
        fs::write(install_dir.join("release-channel.txt"), "alpha").unwrap();
        fs::write(install_dir.join("release-version.txt"), "0.5.5-alpha.2.1").unwrap();
        fs::write(install_dir.join("GTA-RichP.exe"), b"alpha-exe").unwrap();
        fs::write(install_dir.join("icon.ico"), b"alpha-icon").unwrap();

        let archive_path = root.join("stable.zip");
        let file = fs::File::create(&archive_path).unwrap();
        let mut zip = ZipWriter::new(file);
        let options = FileOptions::default();
        for (name, bytes) in [
            ("GTA-RichP-v0.5.5-hf1/GTA-RichP.exe", b"stable-exe".as_slice()),
            ("GTA-RichP-v0.5.5-hf1/icon.ico", b"stable-icon".as_slice()),
            ("GTA-RichP-v0.5.5-hf1/release-channel.txt", b"stable".as_slice()),
            ("GTA-RichP-v0.5.5-hf1/release-version.txt", b"0.5.5-hf1".as_slice()),
            ("GTA-RichP-v0.5.5-hf1/config/settings.json", br#"{"language":0,"update_channel":"stable","minimize_to_tray":true,"automatic_activity_enabled":false}"#.as_slice()),
        ] {
            zip.start_file(name, options).unwrap();
            zip.write_all(bytes).unwrap();
        }
        zip.finish().unwrap();

        let backup = super::install(&install_dir, &archive_path).unwrap();
        let reset: serde_json::Value = serde_json::from_str(
            &fs::read_to_string(install_dir.join("config/settings.json")).unwrap()
        ).unwrap();
        assert_eq!(reset["language"], 0);
        assert_eq!(reset["update_channel"], "stable");
        assert!(reset.get("alpha_opt_in").is_none());
        assert!(reset.get("custom_presence_profiles").is_none());
        assert_eq!(reset["automatic_activity_enabled"], false);
        assert_eq!(fs::read_to_string(install_dir.join("release-channel.txt")).unwrap(), "stable");
        assert_eq!(fs::read_to_string(install_dir.join("release-version.txt")).unwrap(), "0.5.5-hf1");
        assert_eq!(fs::read(install_dir.join("GTA-RichP.exe")).unwrap(), b"stable-exe");

        super::rollback(&install_dir, &backup);
        let restored: serde_json::Value = serde_json::from_str(
            &fs::read_to_string(install_dir.join("config/settings.json")).unwrap()
        ).unwrap();
        assert_eq!(restored["language"], 6);
        assert_eq!(restored["update_channel"], "alpha");
        assert_eq!(restored["alpha_opt_in"], true);
        assert_eq!(restored["custom_presence_profiles"][0]["name"], "tester");
        assert_eq!(fs::read_to_string(install_dir.join("release-channel.txt")).unwrap(), "alpha");
        assert_eq!(fs::read(install_dir.join("GTA-RichP.exe")).unwrap(), b"alpha-exe");

        let _ = fs::remove_dir_all(&backup);
        let _ = fs::remove_dir_all(&root);
    }

    #[test]
    fn legacy_stable_hotfixes_override_a_saved_beta_preference() {
        assert_eq!(legacy_channel_from_version("0.5.3-hf1", Some("beta")), "stable");
        assert_eq!(legacy_channel_from_version("0.4.8-hotfix2", Some("beta")), "stable");
        assert_eq!(legacy_channel_from_version("0.5.0-beta.3", Some("stable")), "beta");
        assert_eq!(legacy_channel_from_version("0.5.0-rc.2", Some("stable")), "beta");
        assert_eq!(legacy_channel_from_version("0.5.5-alpha.1", Some("stable")), "alpha");
        assert_eq!(legacy_channel_from_version("0.5.0", Some("beta")), "beta");
    }

    #[test]
    fn compares_alpha_sequences_and_hotfixes() {
        assert!(alpha_version_key("0.5.5-alpha.2") > alpha_version_key("0.5.5-alpha.1"));
        assert!(alpha_version_key("0.5.5-alpha.1hotfix2") > alpha_version_key("0.5.5-alpha.1hotfix1"));
        assert!(alpha_version_key("0.5.5-alpha.1hotfix1") > alpha_version_key("0.5.5-alpha.1"));
        assert!(alpha_version_key("0.5.5-alpha.1") < alpha_version_key("0.5.5-alpha.2"));
        assert!(alpha_version_key("0.5.5-alpha.2") < alpha_version_key("0.5.5-alpha.2.1"));
        assert!(alpha_version_key("0.5.5-alpha.2.1") < alpha_version_key("0.5.5-alpha.3"));
        assert!(alpha_version_key("0.5.5-alpha.1hotfix1") < alpha_version_key("0.5.5-alpha.2"));
    }

    #[test]
    fn update_keeps_icon_and_preserves_user_settings() {
        let root = std::env::temp_dir().join(format!("gta-rp-updater-icon-test-{}", std::process::id()));
        let _ = fs::remove_dir_all(&root);
        fs::create_dir_all(&root).unwrap();
        let archive_path = root.join("update.zip");
        let file = fs::File::create(&archive_path).unwrap();
        let mut zip = ZipWriter::new(file);
        let options = FileOptions::default();
        for (name, bytes) in [
            ("GTA-RichP-v0.4.6/GTA-RichP.exe", b"exe".as_slice()),
            ("GTA-RichP-v0.4.6/icon.ico", b"icon".as_slice()),
            ("GTA-RichP-v0.4.6/config/settings.json", b"{\"language\":1}".as_slice()),
        ] {
            zip.start_file(name, options).unwrap();
            zip.write_all(bytes).unwrap();
        }
        zip.finish().unwrap();

        let staging = root.join("staging");
        fs::create_dir_all(&staging).unwrap();
        let extracted = safe_extract(&archive_path, &staging, false).unwrap();
        assert!(extracted.iter().any(|p| p == Path::new("icon.ico")));
        assert!(staging.join("icon.ico").is_file());
        assert!(!extracted.iter().any(|p| p == Path::new("config/settings.json")));
        assert!(!staging.join("config/settings.json").exists());
        let _ = fs::remove_dir_all(&root);
    }


    #[test]
    fn full_install_preserves_existing_user_settings() {
        let root = std::env::temp_dir().join(format!("gta-rp-updater-settings-test-{}", std::process::id()));
        let _ = fs::remove_dir_all(&root);
        let install_dir = root.join("install");
        fs::create_dir_all(install_dir.join("config")).unwrap();

        let user_settings = r#"{"language":3,"update_channel":"beta","custom_preference":"keep-me"}"#;
        fs::write(install_dir.join("config/settings.json"), user_settings).unwrap();
        // Simulate a newer package being downgraded to a legacy archive that
        // does not contain release metadata of its own.
        fs::write(install_dir.join("release-channel.txt"), "beta").unwrap();
        fs::write(install_dir.join("release-version.txt"), "0.5.4").unwrap();
        fs::write(install_dir.join("gta-rp-by-sam.exe"), b"old-exe").unwrap();
        fs::write(install_dir.join("icon.ico"), b"old-icon").unwrap();

        let archive_path = root.join("update.zip");
        let file = fs::File::create(&archive_path).unwrap();
        let mut zip = ZipWriter::new(file);
        let options = FileOptions::default();
        for (name, bytes) in [
            ("GTA-RichP-v0.4.7/GTA-RichP.exe", b"new-exe".as_slice()),
            ("GTA-RichP-v0.4.7/icon.ico", b"new-icon".as_slice()),
            ("GTA-RichP-v0.4.7/config/settings.json", b"{\"language\":0,\"update_channel\":\"stable\"}".as_slice()),
        ] {
            zip.start_file(name, options).unwrap();
            zip.write_all(bytes).unwrap();
        }
        zip.finish().unwrap();

        let backup = super::install(&install_dir, &archive_path).unwrap();
        let updated_settings: serde_json::Value = serde_json::from_str(
            &fs::read_to_string(install_dir.join("config/settings.json")).unwrap()
        ).unwrap();
        assert_eq!(updated_settings["language"], 3);
        assert_eq!(updated_settings["custom_preference"], "keep-me");
        assert_eq!(updated_settings["update_channel"], "stable");
        assert_eq!(fs::read_to_string(install_dir.join("release-channel.txt")).unwrap(), "stable");
        assert_eq!(fs::read_to_string(install_dir.join("release-version.txt")).unwrap(), "0.4.7");
        assert_eq!(fs::read(install_dir.join("GTA-RichP.exe")).unwrap(), b"new-exe");
        assert!(!install_dir.join("gta-rp-by-sam.exe").exists());
        assert_eq!(fs::read(install_dir.join("icon.ico")).unwrap(), b"new-icon");

        let _ = fs::remove_dir_all(&backup);
        let _ = fs::remove_dir_all(&root);
    }

    #[test]
    fn failed_install_restores_only_files_already_touched_and_keeps_unprocessed_paths() {
        let root = std::env::temp_dir().join(format!("gta-rp-updater-partial-rollback-test-{}", std::process::id()));
        let _ = fs::remove_dir_all(&root);
        let install_dir = root.join("install");
        fs::create_dir_all(install_dir.join("config")).unwrap();
        fs::write(install_dir.join("config/settings.json"), r#"{"language":2,"update_channel":"stable"}"#).unwrap();
        fs::write(install_dir.join("release-channel.txt"), "stable").unwrap();
        fs::write(install_dir.join("release-version.txt"), "0.5.4").unwrap();
        fs::write(install_dir.join("GTA-RichP.exe"), b"old-exe").unwrap();
        fs::create_dir_all(install_dir.join("icon.ico")).unwrap();
        fs::write(install_dir.join("icon.ico/keep.txt"), b"keep").unwrap();

        let archive_path = root.join("update.zip");
        let file = fs::File::create(&archive_path).unwrap();
        let mut zip = ZipWriter::new(file);
        let options = FileOptions::default();
        for (name, bytes) in [
            ("GTA-RichP-v0.5.5/GTA-RichP.exe", b"new-exe".as_slice()),
            ("GTA-RichP-v0.5.5/icon.ico", b"new-icon".as_slice()),
        ] {
            zip.start_file(name, options).unwrap();
            zip.write_all(bytes).unwrap();
        }
        zip.finish().unwrap();

        let error = super::install(&install_dir, &archive_path).unwrap_err();
        assert!(error.contains("Cannot back up icon.ico"));
        assert_eq!(fs::read(install_dir.join("GTA-RichP.exe")).unwrap(), b"old-exe");
        assert_eq!(fs::read(install_dir.join("icon.ico/keep.txt")).unwrap(), b"keep");
        assert_eq!(fs::read_to_string(install_dir.join("release-channel.txt")).unwrap(), "stable");
        assert_eq!(fs::read_to_string(install_dir.join("release-version.txt")).unwrap(), "0.5.4");
        let settings: serde_json::Value = serde_json::from_str(
            &fs::read_to_string(install_dir.join("config/settings.json")).unwrap()
        ).unwrap();
        assert_eq!(settings["language"], 2);
        assert_eq!(settings["update_channel"], "stable");

        let _ = fs::remove_dir_all(&root);
    }

    #[test]
    fn full_install_refuses_to_proceed_without_existing_settings() {
        let root = std::env::temp_dir().join(format!("gta-rp-updater-missing-settings-test-{}", std::process::id()));
        let _ = fs::remove_dir_all(&root);
        fs::create_dir_all(&root).unwrap();
        let archive_path = root.join("missing-update.zip");
        let file = fs::File::create(&archive_path).unwrap();
        let mut zip = ZipWriter::new(file);
        for (name, bytes) in [
            ("GTA-RichP-v0.4.7/GTA-RichP.exe", b"new-exe".as_slice()),
            ("GTA-RichP-v0.4.7/icon.ico", b"new-icon".as_slice()),
        ] {
            zip.start_file(name, FileOptions::default()).unwrap();
            zip.write_all(bytes).unwrap();
        }
        zip.finish().unwrap();

        let error = super::install(&root, &archive_path).unwrap_err();
        assert!(error.contains("existing config/settings.json is missing"));
        assert!(!root.join(".gta-rp-update-staging").exists());
        assert!(!root.join("GTA-RichP.exe").exists());
        let _ = fs::remove_dir_all(&root);
    }

    #[test]
    fn update_without_icon_is_rejected_before_installation() {
        let root = std::env::temp_dir().join(format!("gta-rp-updater-no-icon-test-{}", std::process::id()));
        let _ = fs::remove_dir_all(&root);
        fs::create_dir_all(&root).unwrap();
        let archive_path = root.join("update.zip");
        let file = fs::File::create(&archive_path).unwrap();
        let mut zip = ZipWriter::new(file);
        zip.start_file("GTA-RichP-v0.4.6/GTA-RichP.exe", FileOptions::default()).unwrap();
        zip.write_all(b"exe").unwrap();
        zip.finish().unwrap();
        let staging = root.join("staging");
        fs::create_dir_all(&staging).unwrap();
        let error = safe_extract(&archive_path, &staging, false).unwrap_err();
        assert!(error.contains("does not contain icon.ico"));
        let _ = fs::remove_dir_all(&root);
    }
}
