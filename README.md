# GTA RP by Sam

**A standalone Discord Rich Presence companion for GTA VI on Windows.**

GTA RP by Sam detects the VODKA process and displays a GTA VI activity through Discord Rich Presence. It is an independent Windows application with a multilingual Qt interface and a Rust background service.

> **Important — one-time manual update required for older Beta builds:** If you are running any version older than `v0.5.0-beta.6hotfix1` (for example, Beta.5 or the original Beta.6), the updater may not detect newer Beta releases correctly. You must manually download and install `v0.5.0-beta.7` from the [GitHub Releases page](https://github.com/SamLaStreet/GTA-RP-by-Sam/releases). This takes you directly to the current Beta build, which includes the corrected update discovery and version-history ordering. After installing Beta.7, future Beta updates can be installed through the app as normal.
>
> **Do not downgrade to older Beta builds:** Stay on `v0.5.0-beta.7` or a newer Beta release. Older Beta releases may be removed from GitHub Releases to avoid users installing versions with the update-discovery issue. If you need to move to an older version for troubleshooting, contact the project maintainer first.

## Development version: v0.5.0-beta.7

Beta.7 completes the agreed Custom Presence reset and validation work and hardens the existing presence controls. It adds a one-click reset to application defaults, rejects empty required text, gives the pause control a clear red PAUSED state with a brief flash, and wakes the Discord worker promptly so pausing clears the activity without waiting for the full process polling interval. The existing default Rich Presence, timestamps, profile behaviour and updater are retained for regression testing. It also fixes release ordering so Stable and Beta histories and update checks select the newest version first, and excludes releases older than v0.4.5 because those builds do not contain the in-app updater.

## Beta release notes

### v0.5.0-beta.7 — Reset, validation and presence reliability

- **Reset to defaults:** Restore the application’s default Details, State and GTA VI image, and clear optional image selections and custom hover text in one action.
- **Input validation:** Require non-empty Details and State and consistently enforce the existing text and asset-key character limits in the UI and Rust backend.
- **Clear paused state:** The Home button briefly flashes red when pausing, then remains red and displays **PAUSED** until presence is resumed.
- **Prompt Discord clearing:** Pausing clears the Discord Rich Presence activity and closes the IPC session promptly rather than waiting for the full process polling interval.
- **Release history ordering:** Show Stable and Beta releases newest-first and select the newest eligible release for update checks.
- **Minimum supported release:** Hide and reject versions older than `v0.4.5` because those builds do not contain the in-app updater.
- **Regression focus:** Preserve default presence behaviour, session timestamps, profile compatibility and updater/channel behaviour.

### v0.5.0-beta.6hotfix1 — Update discovery and version history

- **Correct latest-release selection:** Sort published releases by semantic version instead of relying on GitHub's API ordering, so Beta.6 and later hotfixes are recognised as newer than Beta.5.
- **Correct version history order:** The older-version selector now receives releases in newest-first version order.
- **Hotfix version comparison:** Support hotfix suffixes on Beta, Alpha and RC versions, including `v0.5.0-beta.6hotfix1`.
- **Update discovery regression tests:** Added coverage for Beta.6 hotfix ordering and comparison.

### v0.5.0-beta.6 — Custom Rich Presence images

### v0.5.0-beta.6 — Custom Rich Presence images

- **Main and optional small images:** Select a main Discord image and an optional small image, or clear them to use the default / no small image.
- **Discord asset picker:** Refresh and choose uploaded assets from the Discord application instead of manually entering keys; manual entry remains available.
- **Custom image tooltips:** Set independent hover text for the main and small images, with sensible defaults and length validation.
- **Live preview:** Preview the actual uploaded Discord images alongside Details, State and image hover text.
- **Live updates:** Apply image settings to Discord without restarting the application, while retaining the existing custom Details and State workflow.
- **Profiles:** Save and load image keys and tooltip text alongside Details and State; older profiles remain compatible.
- **Seven-language localisation:** Added translations for the new image controls and status messages in English, French, Spanish, German, Russian, Chinese and Japanese.
- **Stability and CI:** Hardened Discord asset response parsing with regression tests and verified the Windows portable build in GitHub Actions.

### v0.5.0-beta.5 — Custom Presence, profiles and quality improvements

- **Persistent Custom Presence:** Custom Details and State are saved and restored across application restarts.
- **Presence profiles:** Create, save, load, edit/overwrite and delete named profiles to keep different custom Details and State configurations.
- **Seven-language localisation:** Completed translations for the Custom Presence interface and related controls, alongside the Patch Notes content, in English, French, Spanish, German, Russian, Chinese and Japanese.
- **Patch Notes presentation:** Patch Notes entries are collapsed by default and can be expanded or collapsed from their version heading.
- **Version history selector:** Reworked the older-version selector into an in-page dropdown, consistent with the other selection controls.
- **Startup responsiveness:** Reduced local frontend/backend connection waiting time to make first launch noticeably faster.
- **Release-check responsiveness:** Retained cached release data and bounded network connection/read timeouts to avoid unnecessarily long waits during GitHub release checks.
- **Logs tab:** Added a dedicated Logs page in the application so backend activity is visible in one place.
- **Expanded backend diagnostics:** Added detailed log events for service initialisation and startup, loaded settings, listener readiness and connection failures, Discord connection/disconnection and presence pause/resume/update events, game detection, GitHub release checks, update downloads and SHA-256 verification, updater extraction and launch, and errors. The Logs page surfaces these events to make troubleshooting easier.
- **UI refinements:** Centred the “Leonida is calling.” dashboard message and refined the scrollbar presentation.
- **Beta build identity:** Correctly labels the build as v0.5.0-beta.5 and uses the Beta update-channel configuration in the develop-targeted pull request build.

### v0.5.0-beta.4 — Functional Custom Details and State

- Enabled the Details and State fields on the Custom Presence page.
- Added an Apply to Discord action that sends custom text to the Rust background service.
- Updated Discord Rich Presence without restarting the application.
- Added 128-character limits and backend validation for both fields.
- At this stage, custom text was session-only; Beta.5 adds persistence and profile management.

### v0.5.0-beta.3 — Custom Presence UI foundations

- Added a dedicated Custom Presence page.
- Added visual placeholders for Details and State.
- Added Large Image and Small Image sections.
- Added a Profiles section and a Live Preview layout.
- Refreshed vertical and horizontal scrollbars.
- The Custom Presence controls were visual foundations at this stage; functional customisation followed in Beta.4 and Beta.5.

### v0.5.0-beta.2 — Stable v0.4.7 reliability integration

- Integrated reliable backend response handling, including fragmented TCP response handling and JSON validation.
- Corrected Stable/Beta release-history filtering and validation of manually selected releases against the active channel.
- Added support for switching from Beta back to the latest Stable release, including downgrades.
- Strengthened settings preservation during updates and downgrades, including safer handling when settings are missing.
- Improved updater package validation, including required application icon checks.
- Added regression tests for prerelease detection, channel membership and settings preservation.

### v0.5.0-beta.1 — Custom Rich Presence development line

- Started the v0.5.0 Beta development line for Custom Rich Presence.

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

Download the Windows portable ZIP from the [latest GitHub release](https://github.com/SamLaStreet/GTA-RP-by-Sam/releases/latest), extract it, and launch `gta-rp-by-sam.exe`. No Rust, Cargo or Qt installation is required.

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
- **Beta / v0.5.0:** active feature development continues on `develop`. Published tags such as `v0.5.0-beta.6` are GitHub prereleases and are offered only to users who select the Beta channel.
- Stable and Beta releases use separate version tags and update-channel discovery. A Beta build is never published as the latest Stable release.
- When v0.5.0 is promoted to the Stable `main` branch, the Beta.1 through Beta.6 notes will be consolidated into the official v0.5.0 release notes.

## Roadmap

| Version | Focus | Planned work |
|---|---|---|
| **v0.5.x** | Custom Rich Presence | Beta.1–Beta.6 deliver the Custom Presence foundations, functional Details and State, persistence, profiles, localisation, diagnostics, quality improvements and custom image selection with live preview. |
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

GTA RP by Sam is an independent fan-made project. It is not affiliated with, endorsed by, or sponsored by Rockstar Games, Take-Two Interactive or Discord. Grand Theft Auto and related trademarks belong to their respective owners.
