# GTA RP by Sam

**A standalone Discord Rich Presence companion for GTA VI on Windows.**

GTA RP by Sam detects the VODKA process and displays a GTA VI activity through Discord Rich Presence. It is an independent Windows application with a multilingual Qt interface and a Rust background service.

## Current version: v0.4.6

**v0.4.6 fixes the Windows application icon disappearing after an in-app update.**

### What's new in v0.4.6

- **Embedded Windows application icon:** The GTA RP icon is now compiled into the Qt executable, so Windows can display it even when the external icon file is unavailable.
- **Protected update package:** The updater now requires `icon.ico` in every update archive and installs it alongside the application.
- **User settings preserved:** The updater continues to leave `config/settings.json` untouched.
- **Regression tests:** Added tests to verify that updates retain the icon and reject packages that omit it.

### Included from previous releases

- Complete interface redesign using Qt 6.
- Live VODKA process detection and Discord Rich Presence status.
- Working pause and resume controls.
- Seven languages: English, French, Spanish, German, Russian, Chinese and Japanese, with saved preference.
- Windows startup integration and system tray behaviour.
- Full-package OTA installer with SHA-256 verification, settings preservation and rollback protection.
- Windows GUI application mode, so the app does not open an unwanted console window.

Download the Windows portable ZIP from the latest GitHub release, extract it, and launch `gta-rp-by-sam.exe`. No Rust, Cargo or Qt installation is required.

## Features

- Discord Rich Presence integration.
- Automatic VODKA process detection.
- Seven supported languages with saved preferences.
- Custom GTA VI application and system tray icon.
- Close to tray; left-click the tray icon to reopen and use the tray menu to exit.
- Optional launch with Windows.
- Dark, resizable Qt interface.
- Patch Notes and release history.
- Stable and Beta update channels, with Stable selected by default.
- GitHub update checks, verified portable downloads, in-place installation and rollback handling.
- Browse previous releases and manually install older versions.

## Roadmap

The roadmap below records the current development direction. Planned features and future improvements are tracked in the repository.
