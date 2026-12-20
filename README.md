# GTA RP by Sam — v0.3.4

Standalone Discord Rich Presence companion for GTA VI / VODKA.

## v0.3.4 — Multilingual support
- Added language selector in Settings.
- Languages: English, Français, Español, Deutsch, Русский, 中文, 日本語.
- Language selection is saved in `config/settings.json` and restored at launch.
- Language changes apply immediately.

## Build
1. Install the Rust toolchain for Windows.
2. Run `build-release.bat`.
3. The executable is created at `target\release\gta-rp-by-sam.exe`.

Keep the `config` folder and `icon.ico` beside the executable.

Note: This source package has not been compiled in this environment because the Rust/Cargo toolchain is unavailable here. Please run the included build script on Windows and share any compiler output if a fix is needed.


## v0.3.4-hotfix1
Fixes the Windows notification-area icon by using the supplied Grand Theft Auto VI logo for the tray icon and embedded application icon.


## v0.3.5-hotfix1
- Redesigned Patch Notes page with individual release cards, clearer typography, spacing, and mouse-wheel scrolling through the full release history.
- Patch Notes titles, descriptions, and navigation hints now follow the selected app language (English, French, Spanish, German, Russian, Chinese, or Japanese).
