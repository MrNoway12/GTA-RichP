#![cfg_attr(windows, windows_subsystem = "windows")]

use std::{env, fs, path::{Path, PathBuf}, process::Command};
use zip::ZipArchive;

#[cfg(windows)]
fn wait_for_process(pid: u32) -> Result<(), String> {
    use winapi::um::{handleapi::CloseHandle, processthreadsapi::OpenProcess, synchapi::WaitForSingleObject};
    use winapi::um::winnt::SYNCHRONIZE;
    unsafe {
        let handle = OpenProcess(SYNCHRONIZE, 0, pid);
        if handle.is_null() {
            // ERROR_INVALID_PARAMETER means the parent has already exited.
            let error = winapi::um::errhandlingapi::GetLastError();
            if error == 87 { return Ok(()); }
            return Err(format!("Cannot wait for GTA RP to close (Windows error {error})."));
        }
        let result = WaitForSingleObject(handle, 30_000);
        CloseHandle(handle);
        if result == 0 { Ok(()) } else { Err("Timed out waiting for GTA RP to close.".into()) }
    }
}

#[cfg(not(windows))]
fn wait_for_process(_: u32) -> Result<(), String> { Ok(()) }

fn safe_extract(archive_path: &Path, staging: &Path) -> Result<(), String> {
    let file = fs::File::open(archive_path).map_err(|e| format!("Cannot open update archive: {e}"))?;
    let mut archive = ZipArchive::new(file).map_err(|e| format!("Invalid update ZIP: {e}"))?;
    let mut found_exe = false;

    for index in 0..archive.len() {
        let mut entry = archive.by_index(index).map_err(|e| format!("Cannot read ZIP entry: {e}"))?;
        if entry.is_dir() { continue; }
        let name = entry.name().replace('\\', "/");
        let basename = name.rsplit('/').next().unwrap_or("");
        let target_name = match basename.to_ascii_lowercase().as_str() {
            "gta-rp-by-sam.exe" => { found_exe = true; "gta-rp-by-sam.exe" },
            "icon.ico" => "icon.ico",
            // Never extract settings.json: user preferences must survive updates.
            _ => continue,
        };
        let target = staging.join(target_name);
        let mut output = fs::File::create(&target).map_err(|e| format!("Cannot stage {target_name}: {e}"))?;
        std::io::copy(&mut entry, &mut output).map_err(|e| format!("Cannot extract {target_name}: {e}"))?;
    }
    if !found_exe { return Err("Update ZIP does not contain gta-rp-by-sam.exe.".into()); }
    Ok(())
}

fn rollback(install_dir: &Path, backup: &Path) {
    for name in ["gta-rp-by-sam.exe", "icon.ico"] {
        let current = install_dir.join(name);
        let saved = backup.join(name);
        if saved.exists() {
            let _ = fs::remove_file(&current);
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
    fs::create_dir_all(&backup).map_err(|e| format!("Cannot create backup folder: {e}"))?;

    if let Err(error) = safe_extract(archive, &staging) {
        let _ = fs::remove_dir_all(&staging);
        let _ = fs::remove_dir_all(&backup);
        return Err(error);
    }

    for name in ["gta-rp-by-sam.exe", "icon.ico"] {
        let new_file = staging.join(name);
        if !new_file.exists() { continue; }
        let current = install_dir.join(name);
        let saved = backup.join(name);
        if current.exists() {
            if let Err(error) = fs::copy(&current, &saved) {
                rollback(install_dir, &backup);
                return Err(format!("Cannot back up {name}: {error}"));
            }
            if let Err(error) = fs::remove_file(&current) {
                rollback(install_dir, &backup);
                return Err(format!("Cannot replace {name}: {error}"));
            }
        }
        if let Err(error) = fs::rename(&new_file, &current) {
            rollback(install_dir, &backup);
            return Err(format!("Installation failed while replacing {name}: {error}"));
        }
    }
    let _ = fs::remove_dir_all(&staging);
    Ok(backup)
}

fn run() -> Result<(), String> {
    let args: Vec<String> = env::args().collect();
    if args.len() != 4 {
        return Err("Usage: gta-rp-updater.exe <parent-pid> <install-folder> <update-zip>".into());
    }
    let pid = args[1].parse::<u32>().map_err(|_| "Invalid parent process ID.")?;
    let install_dir = PathBuf::from(&args[2]);
    let archive = PathBuf::from(&args[3]);
    if !install_dir.is_dir() || !archive.is_file() {
        return Err("Install folder or update archive was not found.".into());
    }

    wait_for_process(pid)?;
    let backup = install(&install_dir, &archive)?;
    let app = install_dir.join("gta-rp-by-sam.exe");
    if let Err(error) = Command::new(app).current_dir(&install_dir).spawn() {
        rollback(&install_dir, &backup);
        return Err(format!("Could not restart GTA RP; previous files were restored: {error}"));
    }
    let _ = fs::remove_dir_all(&backup);
    let _ = fs::remove_file(&archive);
    Ok(())
}

#[cfg(windows)]
fn show_error(message: &str) {
    use std::{ffi::OsStr, os::windows::ffi::OsStrExt};
    use winapi::um::winuser::{MessageBoxW, MB_ICONERROR, MB_OK};
    let text: Vec<u16> = OsStr::new(message).encode_wide().chain(Some(0)).collect();
    let title: Vec<u16> = OsStr::new("GTA RP by Sam Updater").encode_wide().chain(Some(0)).collect();
    unsafe { MessageBoxW(std::ptr::null_mut(), text.as_ptr(), title.as_ptr(), MB_OK | MB_ICONERROR); }
}

#[cfg(not(windows))]
fn show_error(message: &str) { eprintln!("GTA RP updater: {message}"); }

fn main() {
    if let Err(error) = run() { show_error(&error); }
}
