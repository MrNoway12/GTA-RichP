# GTA RP by Sam

**A standalone Discord Rich Presence companion for GTA VI on Windows.**

GTA RP by Sam detects the VODKA process and displays a GTA VI activity through Discord Rich Presence. It is an independent Windows application with a multilingual Qt interface and a Rust background service.

## Current development version: v0.4.2 (preview)

**v0.4.2 is in preview and has not been released.** The production release remains v0.4.1 until the new interface and update flow have been tested and approved.

### What's new in v0.4.2

- Complete interface redesign using Qt 6.
- Live VODKA process detection and Discord Rich Presence status.
- Working pause and resume controls.
- Seven languages: English, French, Spanish, German, Russian, Chinese and Japanese, with saved preference.
- Windows startup integration and system tray behaviour.
- Integrated GitHub stable-release update checks and installation.
- Full-package OTA installer with SHA-256 verification, settings preservation and rollback protection.
- Windows GUI application mode, so the app does not open an unwanted console window.

The v0.4.2 preview is distributed as a portable ZIP through the GitHub Actions artifact on the [v0.4.2 integration pull request](https://github.com/SamLaStreet/GTA-RP-by-Sam/pull/4). Extract the ZIP and launch `gta-rp-by-sam.exe`. No Rust, Cargo or Qt installation is required to run the portable build.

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

## Building on Windows

The v0.4.2 application uses a Qt 6 frontend and a Rust backend/updater.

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
| v0.4.2 (preview) | Qt 6 interface, connected Rust backend, updated controls and settings, and full-package OTA installer. |

## Credits

**Created by Sam La Street**

Developed with the assistance of AI.

## Disclaimer

GTA RP by Sam is an independent fan-made project. It is not affiliated with, endorsed by, or sponsored by Rockstar Games, Take-Two Interactive or Discord. Grand Theft Auto and related trademarks belong to their respective owners.
