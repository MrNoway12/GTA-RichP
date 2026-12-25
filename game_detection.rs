use std::ffi::OsStr;

pub fn is_vodka_process_name(name: &str) -> bool {
    let name = name.trim();
    name.eq_ignore_ascii_case("vodka.exe")
        || name.eq_ignore_ascii_case("vodka-continued.exe")
        || name.eq_ignore_ascii_case("vodka-continued-launcher.exe")
}

fn is_americas_window_title(title: &str) -> bool {
    let title = title.trim();
    title.eq_ignore_ascii_case("Americas")
        || title.get(..10).map(|prefix| prefix.eq_ignore_ascii_case("Americas |")).unwrap_or(false)
}

#[cfg(windows)]
pub fn has_americas_game_window() -> bool {
    use winapi::shared::minwindef::{BOOL, LPARAM};
    use winapi::shared::windef::HWND;
    use winapi::um::winuser::{EnumWindows, GetWindowTextLengthW, GetWindowTextW, IsWindowVisible};

    unsafe extern "system" fn visit(hwnd: HWND, state: LPARAM) -> BOOL {
        let found = &mut *(state as *mut bool);
        if *found || IsWindowVisible(hwnd) == 0 {
            return if *found { 0 } else { 1 };
        }

        let length = GetWindowTextLengthW(hwnd);
        if length <= 0 {
            return 1;
        }
        let mut buffer = vec![0u16; length as usize + 1];
        let copied = GetWindowTextW(hwnd, buffer.as_mut_ptr(), buffer.len() as i32);
        if copied <= 0 {
            return 1;
        }
        let title = String::from_utf16_lossy(&buffer[..copied as usize]);
        if is_americas_window_title(&title) {
            *found = true;
            return 0;
        }
        1
    }

    let mut found = false;
    unsafe {
        EnumWindows(Some(visit), &mut found as *mut bool as LPARAM);
    }
    found
}

#[cfg(not(windows))]
pub fn has_americas_game_window() -> bool {
    false
}

#[cfg(test)]
mod tests {
    use super::{is_americas_window_title, is_vodka_process_name};

    #[test]
    fn recognises_the_game_window_title_without_matching_similar_titles() {
        assert!(is_americas_window_title("Americas"));
        assert!(is_americas_window_title("Americas | VODKA 60 fps 16.7 ms/frame 12 draws/frame"));
        assert!(!is_americas_window_title("VODKA"));
        assert!(!is_americas_window_title("Americas launcher"));
    }

    #[test]
    fn identifies_vodka_processes_as_non_game_processes() {
        assert!(is_vodka_process_name("vodka.exe"));
        assert!(is_vodka_process_name("VODKA-CONTINUED.EXE"));
        assert!(is_vodka_process_name("vodka-continued-launcher.exe"));
        assert!(!is_vodka_process_name("GTA6.exe"));
    }
}
