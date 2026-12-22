# GTA RichP

**A standalone Discord Rich Presence companion for GTA VI on Windows.**

GTA RichP detects the VODKA process and displays a GTA VI activity through Discord Rich Presence. It is an independent Windows application with a multilingual Qt interface and a Rust background service.

> **One-time manual migration for RC.1 and earlier Beta builds:** The older updater expects the previous executable name, `gta-rp-by-sam.exe`, and cannot install the renamed `GTA-RichP.exe` package. Complete this one-time migration:
>
> 1. Download the `GTA-RichP-v0.5.0-rc.2-portable.zip` package from the [GitHub Releases page](https://github.com/MrNoway12/GTA-RichP/releases).
> 2. Extract the ZIP into a **new folder**. Do not extract over your existing installation.
> 3. From your old GTA RichP installation folder, copy the entire `config` folder into the newly extracted RC.2 folder. If Windows asks whether to merge folders, allow it; do not replace the new application files.
> 4. Launch `GTA-RichP.exe` from the new folder.
> 5. After confirming RC.2 starts and your settings are present, you can remove the old installation folder.
>
> This preserves your saved settings, language, update-channel choice and Custom Presence configuration. Do not delete the old folder until you have verified the new installation. **RC.2 and later builds can use the in-app updater normally.**

## Release candidate: v0.5.0-rc.2

The v0.5.0 release candidate consolidates the full Beta development cycle. RC.2 completes the Custom Presence master toggle and Restore Defaults fixes, validates main-only, no-image and dual-image presence configurations, and removes remaining user-facing “by Sam” application branding. The Windows executable is now GTA-RichP.exe. RC.1 and earlier installations require the one-time manual migration described above; after that, RC.2's updater handles subsequent updates and legacy executable cleanup with rollback protection. RC builds remain prereleases on the Beta update channel.

## v0.5.0 release notes

### v0.5.0 — Custom Rich Presence and application reliability

The v0.5.0 release consolidates the work delivered throughout the Beta development cycle.

- **Custom Presence foundations:** Added a dedicated Custom Presence workspace and live-preview layout, then connected the controls to the Rust service.
- **Live Details and State:** Edit Discord activity text and apply changes without restarting, with required-field and length validation.
- **Persistent settings and profiles:** Preserve custom text across restarts and create, load, overwrite and delete named presence profiles.
- **Custom Discord images:** Select a main image and optional small image from uploaded Discord application assets or enter keys manually. Configure independent hover text, preview the actual images and apply changes live.
- **Seven-language support:** Localised Custom Presence controls, status messages and Patch Notes in English, French, Spanish, German, Russian, Chinese and Japanese.
- **Logs and usability:** Added a dedicated Logs page with backend diagnostics, collapsed Patch Notes, a clearer version-history selector, faster startup and release checks, and interface refinements.
- **Reset and validation:** Added a one-click reset to defaults and consistent backend validation for required text and asset limits.
- **Pause and resume:** Added a clear PAUSED state and prompt worker response. Pausing clears Discord Rich Presence and closes the IPC session.
- **Presence continuity:** Preserved default Rich Presence behaviour, timestamps, profile compatibility and existing process detection.
- **Updater reliability:** Integrated tested Stable maintenance improvements, improved Stable/Beta channel filtering and manual release validation, preserved user settings, and added safer package handling and rollback.
- **Correct version discovery:** Sort Stable and Beta releases by semantic version, including compound Beta hotfix versions; show newest supported versions first and exclude releases older than v0.4.5.
- **Verified updates:** Verify downloaded portable packages with SHA-256 and protect user settings during in-place updates.
- **Regression coverage:** Added tests for version precedence, release filtering, image asset parsing, input validation, settings preservation and updater package safety.


## Stable v0.4.7 improvements integrated into Beta

The Beta branch includes the maintenance and updater reliability work delivered in Stable v0.4.7:

- Reliable newline-terminated backend responses, including fragmented TCP response handling and JSON validation.
- Correct Stable/Beta release-history filtering and validation of manually selected releases against the active channel.
- Support for returning from a Beta prerelease to the latest Stable release, including the downgrade path.
- Protection of existing user settings during full updates and downgrades, with safer handling when settings are missing.
- Updater package validation requiring the application icon, plus regression tests for settings preservation and incomplete packages.

These are shared reliability improvements; the Beta version, branding, update-channel defaults and feature roadmap remain Beta-specific.

The Stable channel remains on the v0.4.x release line. The Beta channel previews v0.5.x builds. Beta releases are prereleases and are offered only to users who select the Beta update channel.

**v0.4.5 introduced the first integration of the Stable and Beta update channels.**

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

Download the Windows portable ZIP from the [latest GitHub release](https://github.com/MrNoway12/GTA-RichP/releases/latest), extract it, and launch `GTA-RichP.exe`. No Rust, Cargo or Qt installation is required.

## Features

- Discord Rich Presence integration.
- Automatic VODKA process detection.
- Seven supported languages with saved preferences.
- Custom GTA VI application and system tray icon.
- Close to tray; left-click the tray icon to reopen and use the tray menu to exit.
- Optional launch with Windows.
- Dark, resizable Qt interface.
- Custom Details and State with persistent settings.
- Named Custom Presence profiles.
- Patch Notes and release history.
- Stable and Beta update channels, with Stable selected by default.
- GitHub update checks, verified portable downloads, in-place installation and rollback handling.
- Browse previous releases and manually install older versions.
- Dedicated Logs tab with live backend diagnostics for startup, settings, service connections, Discord presence, game detection, GitHub release checks, update downloads/verification, updater activity and errors.

## Release strategy

- **Stable / v0.4.x:** maintenance releases are developed on `release/0.4.x` and merged back into `main` after testing.
- **v0.5.0:** release-candidate testing is performed on `feature/v0.5.0-rc` before any promotion to `main`. RC tags remain prereleases and use the Beta update channel.
- Stable and Beta releases use separate version tags and update-channel discovery. A Beta build is never published as the latest Stable release.
- The v0.5.0 release notes consolidate the complete Beta development history into one user-facing feature summary.

## Roadmap

| Version | Focus | Planned work |
|---|---|---|
| **v0.5.0** | Custom Rich Presence | Release candidate consolidating the full Beta development cycle, including custom text, profiles, images, localisation, diagnostics and updater reliability. |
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
| v0.5.0-beta.1 | Started the Custom Rich Presence development line. |
| v0.5.0-beta.2 | Integrated Stable v0.4.7 updater reliability, channel validation, Beta-to-Stable downgrade support, settings preservation and regression tests. |
| v0.5.0-beta.3 | Added Custom Presence UI foundations, image/profile placeholders, a live preview layout and scrollbar refinements. |
| v0.5.0-beta.4 | Made Custom Details and State functional, added Apply to Discord with live updates and 128-character validation. |
| v0.5.0-beta.5 | Added persistent Details and State, named presence profiles, complete Custom Presence and Patch Notes localisation, a dedicated Logs tab with expanded backend diagnostics, faster startup/release checks, a dropdown version selector and UI refinements. |

## Credits

**Created by Sam La Street**

Developed with the assistance of AI.

## Disclaimer

GTA RichP is an independent fan-made project. It is not affiliated with, endorsed by, or sponsored by Rockstar Games, Take-Two Interactive or Discord. Grand Theft Auto and related trademarks belong to their respective owners.
