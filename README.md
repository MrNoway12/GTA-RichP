# GTA RP by Sam

**A standalone Discord Rich Presence companion for GTA VI on Windows.**

GTA RP by Sam detects the VODKA process and displays a GTA VI activity through Discord Rich Presence. It is an independent Windows application with a multilingual Qt interface and a Rust background service.

## Development version: v0.5.0-beta.4

### Stable v0.4.7 improvements integrated into Beta

The Beta branch includes the maintenance and updater reliability work delivered in Stable v0.4.7:

- Reliable newline-terminated backend responses, including fragmented TCP response handling and JSON validation.
- Correct Stable/Beta release-history filtering and validation of manually selected releases against the active channel.
- Support for returning from a Beta prerelease to the latest Stable release, including the downgrade path.
- Protection of existing user settings during full updates and downgrades, with safer handling when settings are missing.
- Updater package validation requiring the application icon, plus regression tests for settings preservation and incomplete packages.

These are shared reliability improvements; the Beta version, branding, update-channel defaults and feature roadmap remain Beta-specific.

## Beta release notes

### v0.5.0-beta.4 — Functional Custom Details and State

- Enabled the Details and State fields on the Custom Presence page.
- Added an Apply to Discord action that sends the custom text to the Rust background service.
- Updates the live Discord Rich Presence without restarting the application; the worker picks up changes on its next presence refresh.
- Added 128-character limits and backend validation for both fields.
- Custom text is currently session-only and resets when the background service restarts. Persistent settings and profile management remain future Beta work.

### v0.5.0-beta.3 — Custom Presence UI foundations

- Added a dedicated Custom Presence page.
- Added visual placeholders for Details and State.
- Added Large Image and Small Image sections.
- Added a Profiles section and a Live Preview layout.
- Refreshed vertical and horizontal scrollbars.
- These controls are visual-only in Beta.3. Functional customisation is planned for Beta.4.

### v0.5.0-beta.2 — Stable v0.4.7 reliability integration

- Integrated reliable backend response handling, including fragmented TCP response handling and JSON validation.
- Corrected Stable/Beta release-history filtering and validation of manually selected releases against the active channel.
- Added support for switching from Beta back to the latest Stable release, including downgrades.
- Strengthened settings preservation during updates and downgrades, including safer handling when settings are missing.
- Improved updater package validation, including required application icon checks.
- Added regression tests for prerelease detection, channel membership and settings preservation.

Beta.2 focused on updater and channel reliability. Beta.3 builds on those changes with the first Custom Presence interface foundations. Beta branding and Beta update-channel defaults are retained.

The Stable channel remains on the v0.4.x release line. The Beta channel is used to preview v0.5.x builds. Beta.4 has passed the Windows build and portable ZIP validation and is ready for publication as a GitHub prerelease.

**v0.4.5 introduces the first integration of the Stable and Beta update channels.**

### What's new in v0.4.5

- **Stable and Beta channels:** Choose between the regular Stable channel and the Beta channel for preview builds. Stable is selected by default.
- **Independent release discovery:** Stable and Beta updates are checked separately, so each channel receives the appropriate releases.
- **Version history:** Browse previous releases and manually install an older version.
- **Verified updates:** Portable update downloads are checked with SHA-256 before installation.
- **Beta build identification:** Development/Beta builds display clear Beta branding. The production Stable build does not display Beta branding.

### Included from previous releases

- Complete interface redesign using Qt 6.
- Live VODKA process detection and Discord Rich Presence status.
- Working pause and resume controls.
- Seven languages: English, French, Spanish, German, Russian, Chinese and Japanese, with saved preference.
- Windows startup integration and system tray behaviour.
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
- Stable and Beta update channels, with Stable selected by default.
- GitHub update checks, verified portable downloads, in-place installation and rollback handling.
- Browse previous releases and manually install older versions.

## Release strategy

- **Stable / v0.4.x:** maintenance releases are developed on `release/0.4.x` and merged back into `main` after testing.
- **Beta / v0.5.0:** active feature development continues on `develop`. Published tags such as `v0.5.0-beta.3` are GitHub prereleases and are offered only to users who select the Beta channel.
- Stable and Beta releases use separate version tags and update-channel discovery. A Beta build is never published as the latest Stable release.

## Roadmap

| Version | Focus | Planned work |
|---|---|---|
| **v0.5.x** | Custom Rich Presence | Beta.1 foundations; Beta.2 reliability integration; Beta.3 UI foundations; Beta.4 functional Details and State; remaining work includes custom images, multiple profiles, persistence, save/load/reset and live preview. |
| **v0.6** | Feature expansion | Expand the application with the next agreed user-facing features and quality-of-life improvements. |
| **v0.7** | Further functionality | Continue feature development and refine companion-app capabilities. |
| **v0.8** | Real-time game integration | Investigate reliable, permitted game-state detection and reflect supported in-game activity in Discord Rich Presence. |
| **v0.9** | Optimisation and reliability | Performance, architecture cleanup, bug fixing, compatibility and full regression testing before v1.0. |
| **v1.0** | First major release | Deliver the first major release with the completed, tested feature set and polished update/recovery experience. |

## Building on Windows

The v0.5.0 beta application uses a Qt 6 frontend and a Rust backend/updater.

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
| v0.4.4 | Prevented redundant update prompts, replaced shell-based startup registration with direct registry access, and restored v0.4.3 in-app patch notes. |
| v0.4.5 | First integration of Stable and Beta update channels, independent release discovery, version history with manual older-version installation, SHA-256 update verification, and Beta-only development branding. |
| v0.5.0-beta.1 | First development build for the Custom Rich Presence feature line. |\n| v0.5.0-beta.2 | Integrated and tested Stable v0.4.7 update reliability, channel validation, Beta-to-Stable downgrade support, and settings-preservation fixes into the Beta branch.\n| v0.5.0-beta.3 | Added the Custom Presence UI foundations with visual-only fields, image/profile placeholders and live preview layout; refreshed vertical and horizontal scrollbars. |
| v0.5.0-beta.4 | Made Custom Details and State functional, added Apply to Discord with live updates and 128-character validation, and documented that custom text is session-only in this first implementation. |

## Credits

**Created by Sam La Street**

Developed with the assistance of AI.

## Disclaimer

GTA RP by Sam is an independent fan-made project. It is not affiliated with, endorsed by, or sponsored by Rockstar Games, Take-Two Interactive or Discord. Grand Theft Auto and related trademarks belong to their respective owners.
