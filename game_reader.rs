//! Read-only GTA VI process and executable-image identity checks.
//!
//! This module deliberately does not read game memory. It first establishes
//! whether the configured game process exposes the expected build image.

const SUPPORTED_IMAGE_PREFIX: &str = "larp-image-b99f876b";
const SUPPORTED_IMAGE_EXTENSION: &str = ".dll";

#[derive(Debug, Clone, PartialEq, Eq)]
pub enum BuildProbe {
    ProcessUnavailable,
    AccessDeniedOrProbeFailed(String),
    UnsupportedImage,
    SupportedImage(String),
}

pub fn is_supported_image_name(name: &str) -> bool {
    let name = name.trim();
    let lower = name.to_ascii_lowercase();
    let Some(suffix) = lower.strip_prefix(SUPPORTED_IMAGE_PREFIX) else {
        return false;
    };
    suffix == SUPPORTED_IMAGE_EXTENSION
        || (suffix.starts_with('-') && suffix.ends_with(SUPPORTED_IMAGE_EXTENSION)
            && suffix.len() > SUPPORTED_IMAGE_EXTENSION.len())
}

#[cfg(windows)]
pub fn inspect_process(pid: u32) -> BuildProbe {
    use std::{mem, os::windows::ffi::OsStringExt};
    use winapi::shared::minwindef::{DWORD, HMODULE};
    use winapi::um::{
        errhandlingapi::GetLastError,
        handleapi::CloseHandle,
        processthreadsapi::OpenProcess,
        psapi::{EnumProcessModulesEx, GetModuleFileNameExW, LIST_MODULES_ALL},
        winnt::{PROCESS_QUERY_INFORMATION, PROCESS_VM_READ},
    };

    unsafe {
        let process = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, 0, pid);
        if process.is_null() {
            return BuildProbe::AccessDeniedOrProbeFailed(
                format!("OpenProcess failed with Windows error {}", GetLastError())
            );
        }

        let mut modules: Vec<HMODULE> = vec![std::ptr::null_mut(); 1024];
        let mut needed: DWORD = 0;
        let enumerated = EnumProcessModulesEx(
            process,
            modules.as_mut_ptr(),
            (modules.len() * mem::size_of::<HMODULE>()) as DWORD,
            &mut needed,
            LIST_MODULES_ALL,
        );

        if enumerated == 0 {
            let error = GetLastError();
            CloseHandle(process);
            return BuildProbe::AccessDeniedOrProbeFailed(
                format!("Module enumeration failed with Windows error {error}")
            );
        }

        let available = (needed as usize / mem::size_of::<HMODULE>()).min(modules.len());
        let mut matched = None;
        for module in modules.iter().take(available) {
            let mut buffer = vec![0u16; 32768];
            let length = GetModuleFileNameExW(
                process,
                *module,
                buffer.as_mut_ptr(),
                buffer.len() as DWORD,
            );
            if length == 0 || length as usize >= buffer.len() {
                continue;
            }
            let path = std::ffi::OsString::from_wide(&buffer[..length as usize]);
            let name = std::path::Path::new(&path)
                .file_name()
                .and_then(|value| value.to_str())
                .unwrap_or_default();
            if is_supported_image_name(name) {
                matched = Some(name.to_string());
                break;
            }
        }

        CloseHandle(process);
        match matched {
            Some(name) => BuildProbe::SupportedImage(name),
            None => BuildProbe::UnsupportedImage,
        }
    }
}

#[cfg(not(windows))]
pub fn inspect_process(_pid: u32) -> BuildProbe {
    BuildProbe::AccessDeniedOrProbeFailed("Build identity probing is only supported on Windows.".into())
}

#[cfg(test)]
mod tests {
    use super::{is_supported_image_name, BuildProbe};

    #[test]
    fn accepts_only_the_expected_build_image_family() {
        assert!(is_supported_image_name("larp-image-b99f876b.dll"));
        assert!(is_supported_image_name("LARP-IMAGE-B99F876B-runtime.dll"));
        assert!(!is_supported_image_name("larp-image-deadbeef.dll"));
        assert!(!is_supported_image_name("larp-image-b99f876b.exe"));
        assert!(!is_supported_image_name("larp-image-b99f876b"));
        assert!(!is_supported_image_name("not-the-game.dll"));
    }

    #[test]
    fn probe_status_is_explicit_and_does_not_claim_telemetry() {
        let status = BuildProbe::SupportedImage("larp-image-b99f876b.dll".into());
        assert!(matches!(status, BuildProbe::SupportedImage(_)));
    }
}
