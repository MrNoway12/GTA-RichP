# GTA RP by Sam

**A standalone Discord Rich Presence companion for GTA VI on Windows.**

GTA RP by Sam detects the VODKA process and displays a GTA VI activity through Discord Rich Presence. It is an independent Windows application with a multilingual Qt interface and a Rust background service.

## Current version: v0.4.8-hotfix1

**v0.4.8-hotfix1 is a corrective Stable-channel branding hotfix.**

### What's new in v0.4.8-hotfix1

- **Stable branding correction:** Corrected the release build configuration so Stable builds cannot inherit the Beta compile definition. The window title is unbranded for Stable, and the sidebar displays the green STABLE badge.
- **Build verification:** The Windows release workflow now checks the generated Qt project to ensure Beta branding is enabled only for Beta tags.
- **In-app patch notes:** Added the v0.4.8 and v0.4.8-hotfix1 entries to the Patch Notes page.


**v0.4.7 focuses on update reliability, correct Stable/Beta channel handling, and safer version rollback.**

### What's new in v0.4.7

- **Version history reliability:** Fixed backend responses being read incompletely when data arrived in multiple TCP fragments.
- **Channel separation:** Stable and Beta release histories are filtered correctly, and manual installs are validated against the selected channel.
- **Beta-to-Stable switching:** Added support for moving from a Beta build back to the latest Stable release, including the required downgrade path.
- **Settings protection:** Added full-install regression tests verifying that existing user settings survive updates and downgrades, and that installation stops safely if the settings file is missing.


### What's new in v0.4.6-hotfix1

- **In-app patch notes:** Added the missing v0.4.5 and v0.4.6 release entries to the application's Patch Notes page.
- **Version display:** The sidebar version is now generated from the Cargo package version, preventing it from becoming stale on future releases.

### What's new in v0.4.6

- **Windows application icon:** Fixed the application icon disappearing after an in-app update by embedding it into the Qt executable.
- **Update package validation:** The updater now requires `icon.ico` before installation.
- **Settings preservation:** User settings remain untouched during updates.
- **Regression tests:** Added tests for icon retention and missing-icon rejection.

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
