# GTA RP by Sam

**A standalone Discord Rich Presence companion for GTA VI on Windows.**

GTA RP by Sam detects the VODKA process and displays a GTA VI activity through Discord Rich Presence. It is an independent Windows application with a multilingual Qt interface and a Rust background service.

## Current version: v0.4.3-hotfix1

**v0.4.3-hotfix1 is the current stable release.**

### What's new in v0.4.3

- Polished the dashboard and overall Qt interface styling.
- Removed unwanted widget background bars for a cleaner layout.
- Rebuilt Patch Notes as a scrollable view so cards remain readable when resizing the window.
- Added clear red (waiting) and blue (detected) rectangular game-status badges.
- Removed the extra activity text from the Discord Presence preview.

### What's new in v0.4.3-hotfix1

- Fixed updater helper staging by using a unique temporary folder for every update attempt, avoiding collisions with a helper executable that Windows still has locked.
- Corrected Windows startup registry command quoting and added validation for the application path.
- Startup errors now show Windows' returned details; the checkbox reverts if the setting cannot be changed.

### Included from v0.4.2

- Complete interface redesign using Qt 6.
- Live VODKA process detection and Discord Rich Presence status.
- Working pause and resume controls.
- Seven languages: English, French, Spanish, German, Russian, Chinese and Japanese, with saved preference.
- Windows startup integration and system tray behaviour.
- Integrated GitHub stable-release update checks and installation.
- Full-package OTA installer with SHA-256 verification, settings preservation and rollback protection.
- Windows GUI application mode, so the app does not open an unwanted console window.

Download the Windows portable ZIP from the [latest GitHub release](https://github.com/SamLaStreet/GTA-RP-by-Sam/releases/latest), extract it, and launch `gta-rp-by-sam.exe`. No Rust, Cargo or Qt installation is required.

## Features

- Discord Rich Presence integration.
- Automatic VODKA process detection.
- Seven supported languages with saved preferences.
- Custom GTA VI application and system tray icon.
- Close to tray; left-click the tray icon to reopen and use the tray menu to exit.
- Optional launch with Windows.
- Dark, resizable Qt interface.
- Patch Notes and release history.
- GitHub update checks, verified portable downloads, in-place installation and rollback handling.

## Roadmap

The roadmap below records the current development direction. Planned features and version scope may evolve as implementation and testing progress.

| Version | Focus | Planned work |
|---|---|---|
| **v0.4.3-hotfix1** | Startup and updater hotfix | Fixes locked updater-helper staging and makes Start with Windows changes report clear errors and revert the toggle on failure. |
| **v0.4.4** | Update channel selector | Add a compact selector at the bottom of the sidebar for **Stable**, **Beta** and **Older versions**. Stable remains the default. Clearly identify beta builds, show version numbers and release dates for older versions, preserve user settings when changing versions, and add compatibility checks and rollback protection. |
| **v0.5.0** | Custom Rich Presence | Add configurable status text, details and state; custom presence images where supported; multiple presence profiles; a live preview; and the ability to save and load configurations. |

### Update channel behaviour planned for v0.4.4

- **Stable:** latest official release; selected by default.
- **Beta:** preview builds for users who opt in, clearly marked as testing versions.
- **Older versions:** browse available previous releases and select a version to install.
- Switching channels or versions should not silently downgrade the app. The selected channel should control which releases are considered for updates, with compatibility checks and rollback safeguards.

## Building on Windows

The v0.4.3-hotfix1 application uses a Qt 6 frontend and a Rust backend/updater.

Requirements:
- Windows 10 or Windows 11.
- Rust stable toolchain.
- CMake 3.21 or newer.
- Qt 6.8.2 for MSVC 2022 x64.
- Visual Studio 2022 C++ build tools.

The GitHub Actions Windows workflow runs the Rust tests, builds the backend and updater, configures and builds the Qt frontend, bundles the Qt runtime, and uploads a portable ZIP artifact.

## Release History

| Version | Description |
|---|---|
| v0.1 | Initial Discord Rich Presence implementation. |
| v0.1.1 | Added VODKA process detection. |
| v0.2 | Introduced the first graphical interface. |
| v0.2.1 | GUI improvements and fixes. |
| v0.3.0 | New branding, interface and automatic detection. |
| v0.3.1 | VODKA-inspired interface redesign. |
| v0.3.2 | Resizable window and navigation improvements. |
| v0.3.3 | Windows startup and system tray improvements. |
| v0.3.4 | Added seven-language support. |
| v0.3.4-hotfix1 | Fixed GTA VI system tray branding. |
| v0.3.5 | Redesigned Patch Notes with larger text and translations. |
| v0.3.5-hotfix1 | Improved Patch Notes scrolling and reduced flickering. |
| v0.4.0 | GitHub OTA update checks, verified portable package downloads and safer in-place updates. |
| v0.4.1 | Improved Presence panel layout and spacing. |
| v0.4.2 | Official Qt 6 interface release, connected Rust backend, updated controls and settings, and full-package OTA installer. |
| v0.4.3 | GUI polish: cleaner styling, scrollable Patch Notes, improved game-status badges, and simplified Presence preview. |
| v0.4.3-hotfix1 | Fixed OTA updater helper file-lock collisions and improved Windows startup error reporting and checkbox rollback. |

## Credits

**Created by Sam La Street**

Developed with the assistance of AI.

## Disclaimer

GTA RP by Sam is an independent fan-made project. It is not affiliated with, endorsed by, or sponsored by Rockstar Games, Take-Two Interactive or Discord. Grand Theft Auto and related trademarks belong to their respective owners.
