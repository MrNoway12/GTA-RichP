#![cfg_attr(windows, windows_subsystem = "windows")]

use std::{env, fs, path::{Component, Path, PathBuf}, process::Command};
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

fn safe_extract(archive_path: &Path, staging: &Path) -> Result<Vec<PathBuf>, String> {
    let file = fs::File::open(archive_path).map_err(|e| format!("Cannot open update archive: {e}"))?;
    let mut archive = ZipArchive::new(file).map_err(|e| format!("Invalid update ZIP: {e}"))?;
    let mut files = Vec::new();
    let mut found_exe = false;
    let mut found_icon = false;
    for index in 0..archive.len() {
        let mut entry = archive.by_index(index).map_err(|e| format!("Cannot read ZIP entry: {e}"))?;
        if entry.is_dir() { continue; }
        let relative = safe_relative(entry.name())?;
        if relative == Path::new("config/settings.json") { continue; }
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
    let staging = install_dir.join(".gta-rp-update-staging");
    let backup = install_dir.join(".gta-rp-update-backup");
    let _ = fs::remove_dir_all(&staging);
    let _ = fs::remove_dir_all(&backup);
    fs::create_dir_all(&staging).map_err(|e| format!("Cannot create staging folder: {e}"))?;
    fs::create_dir_all(backup.join("files")).map_err(|e| format!("Cannot create backup folder: {e}"))?;
    let files = match safe_extract(archive, &staging) {
        Ok(v) => v,
        Err(e) => { let _=fs::remove_dir_all(&staging);let _=fs::remove_dir_all(&backup);return Err(e); }
    };
    // Include the legacy GUI executable in rollback so RC.1 installs migrate safely.
    let legacy_exe = PathBuf::from("gta-rp-by-sam.exe");
    let remove_legacy_exe = install_dir.join(&legacy_exe).is_file()
        && !files.iter().any(|path| path == &legacy_exe);
    let mut manifest_files = files.clone();
    if remove_legacy_exe {
        let saved = backup.join("files").join(&legacy_exe);
        if let Some(parent) = saved.parent() { fs::create_dir_all(parent).map_err(|e| e.to_string())?; }
        fs::copy(install_dir.join(&legacy_exe), &saved)
            .map_err(|e| format!("Cannot back up legacy executable: {e}"))?;
        manifest_files.push(legacy_exe.clone());
    }
    fs::write(backup.join("manifest.txt"), manifest_files.iter().map(|p|p.to_string_lossy()).collect::<Vec<_>>().join("\n"))
        .map_err(|e| format!("Cannot write update manifest: {e}"))?;
    for relative in &files {
        let new_file = staging.join(relative);
        let current = install_dir.join(relative);
        let saved = backup.join("files").join(relative);
        if current.exists() {
            if let Some(parent)=saved.parent(){fs::create_dir_all(parent).map_err(|e|e.to_string())?;}
            if let Err(error)=fs::copy(&current,&saved){rollback(install_dir,&backup);return Err(format!("Cannot back up {}: {error}",relative.display()));}
            if let Err(error)=fs::remove_file(&current){rollback(install_dir,&backup);return Err(format!("Cannot replace {}: {error}",relative.display()));}
        }
        if let Some(parent)=current.parent(){if let Err(error)=fs::create_dir_all(parent){rollback(install_dir,&backup);return Err(error.to_string());}}
        if let Err(error)=fs::rename(&new_file,&current){rollback(install_dir,&backup);return Err(format!("Installation failed while replacing {}: {error}",relative.display()));}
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
    if let Err(error) = Command::new(app).current_dir(&install_dir).spawn() {
        rollback(&install_dir, &backup);
        let message = format!("Could not restart GTA RP; previous files were restored: {error}");
        log_event(&install_dir, "ERROR", &message);
        return Err(message);
    }
    log_event(&install_dir, "INFO", "GTA RichP restarted successfully.");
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
    use super::safe_extract;
    use std::{fs, io::Write, path::Path};
    use zip::{write::FileOptions, ZipWriter};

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
        let extracted = safe_extract(&archive_path, &staging).unwrap();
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
        assert_eq!(fs::read_to_string(install_dir.join("config/settings.json")).unwrap(), user_settings);
        assert_eq!(fs::read(install_dir.join("GTA-RichP.exe")).unwrap(), b"new-exe");
        assert!(!install_dir.join("gta-rp-by-sam.exe").exists());
        assert_eq!(fs::read(install_dir.join("icon.ico")).unwrap(), b"new-icon");

        let _ = fs::remove_dir_all(&backup);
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
        let error = safe_extract(&archive_path, &staging).unwrap_err();
        assert!(error.contains("does not contain icon.ico"));
        let _ = fs::remove_dir_all(&root);
    }
}
