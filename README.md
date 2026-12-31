# GTA RichP

**A standalone Discord Rich Presence companion for Grand Theft Auto VI on Windows.**

GTA RichP detects GTA VI through native game-process and game-window detection, with compatibility for existing VODKA and Tequila installations (including Tequila 1.0.0), and displays the activity through Discord Rich Presence. It is an independent Windows application with a multilingual Qt interface and a Rust background service.

## Download

Download the Windows portable ZIP from the [latest GitHub release](https://github.com/MrNoway12/GTA-RichP/releases/latest).

1. Extract the ZIP into a folder where your Windows account can write files.
2. Keep the application files and the `config` folder together.
3. Launch `GTA-RichP.exe`.

No Rust, Cargo or Qt installation is required to run a packaged release. Keep the `config` folder: it contains your saved settings and profiles.

## Current Stable release

**v0.5.8 is the latest Stable release.**

v0.5.8 introduces the redesigned Home dashboard and the foundation for a broader multi-page interface refresh. It adds the Leonida banner, Game Status, Discord Rich Presence and Monitoring cards, System Overview items for GTA VI Integration, Telemetry, Map Services and Updater status, dedicated dashboard artwork, updated palm-tree branding and refined layout details. Monitoring, telemetry and map functionality are UI foundations for future work, not completed services.

The v0.5.9 development branch is focused on Settings and interface consistency. Its Settings workspace introduces the General preferences and foundations for Appearance, Telemetry and Map. The Updater section provides release-channel selection and manual update checks; version selection and downgrade controls remain planned.

See the [GitHub Releases](https://github.com/MrNoway12/GTA-RichP/releases) page for downloads and release-specific notes.

## Features

- Automatic GTA VI detection, including compatibility with VODKA and Tequila 1.0.0.
- Discord Rich Presence integration.
- Customise your Rich Presence Details and State, and save multiple named profiles.
- Add custom Discord images to your presence and preview changes live.
- Persistent settings and profiles, so your configuration is ready when you return.
- Interface available in seven languages: English, French, Spanish, German, Russian, Chinese and Japanese.
- Separate Stable, Beta and experimental Alpha release channels, with deliberate opt-in and channel-specific update protection.

**More to come...**

## Release channels

GTA RichP keeps its release channels separate:

| Channel | Branch / access | Purpose |
|---|---|---|
| **Stable** | `main` | Production releases for general use. |
| **Beta** | `develop` | Preview builds and development work. |
| **Alpha** | Explicit opt-in from Stable | Public experimental builds for community testing. |

Stable, Beta and Alpha use separate release discovery and validation. Beta builds must retain Beta branding; Stable builds must retain Stable branding. Alpha is a public experimental channel, kept separate from Stable and Beta. Once Alpha is installed, the updater stays within that channel rather than silently switching the installation to another release channel.

## Roadmap

The roadmap is a forward-looking summary. Scope may be refined as development and testing progress.

| Version | Focus | Planned work |
|---|---|---|
| **v0.5.6** | Updater improvements | Delivered: bottom-left updater panel, manual update checks, install confirmation and release-aware Beta availability. |
| **v0.5.7** | Repository and project cleanup | Delivered: refreshed README and documentation, reorganised release notes, cleaned up Windows portable packaging and updated GitHub Actions dependencies. |
| **v0.5.7-hf1** | Release workflow hotfix | Correct the false-positive Windows release branding check while retaining executable-level Stable, Beta and Alpha verification. |
| **v0.5.8** | Home dashboard and UI foundation | Delivered: redesigned Home dashboard, Leonida banner, live status cards, System Overview, custom artwork, updated application branding and layout refinements. Launcher and updater work remains ongoing. |
| **v0.5.9** | Settings and UI consistency | In development: Settings workspace inspired by the v1.0 concept, General preferences, disabled Appearance, Telemetry and Map foundations, and expanded Updater controls. |
| **v0.6.x** | Discord Rich Presence integration | Prepare the next phase of live GTA VI activity detection and Discord Rich Presence integration. The work will enter Beta for implementation testing and validation before Stable release. |
| **v0.7.x** | Feature expansion | Expand the companion app, including the planned in-app map. |
| **v0.8.x** | Game integration preparation | Prepare broader game integration based on validated and permitted data sources. |
| **v0.9.x** | Optimisation and architecture | Improve performance, simplify architecture, address remaining edge cases and complete regression testing. |
| **v1.0.0** | First major release | Deliver the mature, tested feature set and a polished, reliable companion-app experience. |

## Documentation

Project documentation is kept in the [docs folder](https://github.com/MrNoway12/GTA-RichP/tree/0.5.7/docs), including the [development roadmap](docs/ROADMAP.md), [release notes archive](docs/release-notes/) and technical research.

## Building on Windows

The application uses a Qt 6 frontend and a Rust backend/updater.

Build requirements:
- A supported 64-bit Windows development environment.
- A current stable Rust toolchain installed through [rustup](https://rustup.rs/). The Windows workflow uses the stable toolchain.
- CMake 3.21 or newer.
- Qt 6.8.2 for MSVC 2022 x64.
- Visual Studio 2022 C++ build tools and Windows SDK.
- The repository's documented frontend/build dependencies.

The Windows GitHub Actions workflow runs the Rust tests, builds the backend and updater, configures and builds the Qt frontend, bundles the Qt runtime and produces a portable ZIP artifact.

The GitHub Actions workflow is the authoritative reference for the Windows build and packaging steps. Packaged releases do not require these build tools on the user's PC.

## Release history

### Stable releases

| Version | Summary |
|---|---|
| v0.1 | Initial Discord Rich Presence implementation. |
| v0.1.1 | Added VODKA process detection. |
| v0.2 | Introduced the first graphical interface. |
| v0.2.1 | GUI improvements and fixes. |
| v0.3.0 | New branding, interface and automatic detection. |
| v0.3.1 | VODKA-inspired interface redesign. |
| v0.3.2 | Resizable window and navigation improvements. |
| v0.3.3 | Windows startup and system-tray improvements. |
| v0.3.4 | Added seven-language support. |
| v0.3.4-hotfix1 | Fixed GTA VI system-tray branding. |
| v0.3.5 | Redesigned Patch Notes with larger text and translations. |
| v0.3.5-hotfix1 | Improved Patch Notes scrolling and reduced flickering. |
| v0.4.0 | Introduced GitHub OTA update checks, verified portable downloads and safer in-place updates. |
| v0.4.1 | Improved Presence panel layout and spacing. |
| v0.4.2 | Qt 6 interface release with connected Rust backend, updated controls and full-package updater. |
| v0.4.3 | GUI polish, scrollable Patch Notes, improved status badges and Presence preview. |
| v0.4.3-hotfix1 | Fixed updater helper file-lock collisions and improved Windows startup error reporting. |
| v0.4.4 | Prevented redundant update prompts and improved startup registration. |
| v0.4.5 | Introduced separate Stable and Beta update channels and release discovery. |
| v0.4.6 | Improved icon persistence, package validation and regression tests. |
| v0.4.6-hotfix1 | Restored missing in-app release notes and synchronised version metadata. |
| v0.4.7 | Improved backend response handling, channel separation and downgrade support. |
| v0.4.8 | Introduced the green Stable identity and kept Beta branding exclusive to preview builds. |
| v0.4.8-hotfix1 / hotfix2 | Corrected Stable branding and restored the expected production presentation. |
| v0.5.0 | First Stable release of Custom Rich Presence, including custom text, profiles, images and localisation. |
| v0.5.1 | Improved log-session reliability and automatic live Logs updates. |
| v0.5.2 | Redesigned the Custom Presence workspace and improved actual Discord image previews. |
| v0.5.3 | Modernised dropdown selectors and improved in-app Patch Notes readability. |
| v0.5.3-hf1 | Improved GTA VI detection, updater diagnostics and updater-helper compatibility. |
| v0.5.4 | Refined the Game Session UI and introduced the isolated, deliberate Alpha opt-in foundation. |
| v0.5.5 | Improved installed-channel identity, downgrade metadata, rollback protection and regression coverage; documented preliminary telemetry SDK research. |
| v0.5.5-hf1 | Fixed the Stable-to-Alpha update handoff after explicit Alpha opt-in. |
| v0.5.6 | Added the bottom-left updater panel, manual update checks, install confirmation and release-aware Beta availability. |
| v0.5.7 | Reorganised project documentation and release notes, refreshed the README and roadmap, cleaned up Windows portable packaging and updated GitHub Actions dependencies to Node.js 24. |
| v0.5.7-hf1 | Fixed the Windows tagged-release workflow's false-positive branding check while preserving executable-level channel verification. |
| v0.5.8 | Introduced the redesigned Home dashboard, Leonida banner, status cards, System Overview, custom artwork, updated palm-tree branding and UI refinements. |

### Beta and Release Candidate history

Beta and Release Candidate builds are previews from the `develop` line and are not Stable releases.

| Version | Summary |
|---|---|
| v0.5.0-beta.1 | Started the Custom Rich Presence development line. |
| v0.5.0-beta.2 | Integrated updater reliability and channel-validation improvements. |
| v0.5.0-beta.3 | Added Custom Presence UI foundations and a live-preview layout. |
| v0.5.0-beta.4 | Made Custom Details and State functional with live updates and validation. |
| v0.5.0-beta.5 | Added persistent text, named profiles, localisation and Logs diagnostics. |
| v0.5.0-beta.6 | Added custom Discord images, asset selection and live image previews. |
| v0.5.0-beta.6hotfix1 | Fixed release discovery and compound prerelease version ordering. |
| v0.5.0-beta.7 | Added Reset to Defaults, input validation and pause/resume improvements. |
| v0.5.0-rc.1 | Rebranded the application to GTA RichP and consolidated release notes. |
| v0.5.0-rc.2 | Added the Custom Presence master toggle and completed executable-name changes. |

### Alpha history

Alpha is a separate public experimental channel. Its release notes are published with each Alpha release and are not part of the Stable release history.

## Credits

Created by [@MrNoway12](https://github.com/MrNoway12).

Developed with the assistance of AI.

## Disclaimer

GTA RichP is an independent fan-made project. It is not affiliated with, endorsed by, or sponsored by Rockstar Games, Take-Two Interactive or Discord. Grand Theft Auto and related trademarks belong to their respective owners.
