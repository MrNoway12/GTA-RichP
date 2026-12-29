# GTA RichP

**A standalone Discord Rich Presence companion for GTA VI on Windows.**

GTA RichP detects Grand Theft Auto VI through native game-process and game-window detection, with compatibility for existing VODKA installations, and displays the activity through Discord Rich Presence. It is an independent Windows application with a multilingual Qt interface and a Rust background service.

## Latest Stable version: v0.5.5-hf1

**v0.5.5-hf1 is the latest public Stable release.** The `alpha.3` branch is consolidating the next public experimental updater and system-tray reliability update on the v0.5.5 foundation. Stable `main` and Beta `develop` remain separate and are not changed by Alpha work.

### What's new in v0.5.5

The v0.5.5 work closes the remaining release-channel and updater edge cases before the application becomes the foundation for experimental Alpha development.

- **Correct installed-channel identity:** Stable, Beta and Alpha identity follows package metadata and release-version information rather than being inferred solely from a saved update preference.
- **Stable hotfix compatibility:** Older Stable hotfixes such as v0.5.3-hf1 remain Stable even if an old saved setting says Beta.
- **Downgrade preference alignment:** Installing or manually downgrading to a release updates the saved update-channel preference to match the installed package, while preserving language, profiles and other user settings.
- **Legacy package metadata:** The updater rewrites the installed channel/version markers from the target package, even when downgrading to older archives that did not contain those markers.
- **Rust service channel metadata:** The Windows build pipeline embeds the resolved release channel in the backend and updater, alongside the package channel marker.
- **Regression coverage:** Added tests for package channel precedence, legacy hotfix classification, settings preservation, metadata refresh, channel alignment and partial-install rollback.
- **Alpha foundation:** v0.5.5 remains a preparation and evaluation phase. Initial SDK research is recorded in [docs/ALPHA_TELEMETRY_RESEARCH.md](docs/ALPHA_TELEMETRY_RESEARCH.md); the VODKA-compatible modsdk is the first proof-of-concept candidate, subject to local game-build verification. No live GTA VI telemetry or permanent game plugin is included.


### Alpha.4 development snapshot

Current package version: `0.5.5-alpha.4` · User-facing version: **Alpha.4**

Alpha.4 focuses on the updater interface and channel discovery. The updater panel is anchored at the bottom-left of the sidebar, and its Manage menu now includes a manual update check with clear feedback for available updates, up-to-date installations and errors. The channel picker checks published GitHub releases and disables Beta when no supported Beta package is available. Stable-to-Alpha still requires deliberate opt-in, and installed Alpha builds remain restricted to newer Alpha releases. The previous Alpha.3 startup health check, rollback protection and backend protocol compatibility handling are retained. Minimize-to-tray work is explicitly deferred. This is an experimental development snapshot pending Windows CI and hands-on update testing.

### Alpha.2 development snapshot

Cargo version: `0.5.5-alpha.2` · User-facing version: **Alpha.2**

Alpha.2 adds a dedicated **New automatic activity controls** workspace, independent settings for Map Area, Vehicle Activity and Mission Status, and a versioned loopback telemetry receiver on `127.0.0.1:39143`. The Alpha test package now bundles the official ViceHook 0.36.0 runtime plus a RichP-owned `.asi` bridge. RichP detects `tequila.exe` and automatically deploys the managed files to Tequila's `mods` folder; users do not install a separate app or manually configure a loader. The first bridge reports player availability and on-foot/in-vehicle state. Map Area and Mission Status remain unavailable pending verified sources. Custom Presence retains priority, and missing or stale telemetry falls back to the original activity. The Alpha Patch Notes page displays Alpha entries only.

**Important limitation:** the bundled bridge is experimental and has not yet been validated in a live Tequila 0.7.2 / GTA VI 1.0.2.1 session. Tequila's executable and unrelated mods are left untouched; RichP only deploys its own managed `ViceHook.dll` and `GtaRichPTelemetry.asi` files into Tequila's documented mods folder, and refuses to replace an unknown existing ViceHook or conflicting plugin. The current bridge reports player availability and on-foot/in-vehicle state only; it does not yet provide map-area or mission data. ViceHook is a native in-process mod runtime, so use this Alpha test only in offline story mode. See [the Alpha telemetry research](docs/ALPHA_TELEMETRY_RESEARCH.md) and [the Alpha.2 handoff](docs/ALPHA_2_TELEMETRY_HANDOFF.md). Alpha is experimental and intended for public community testing; hotfixes may follow.

### Important: install v0.5.3 HF1 manually

The in-app updater may not work reliably when updating from an older release to v0.5.3 HF1. For this one-time upgrade, exit GTA RichP completely (including from the system tray), download the v0.5.3 HF1 portable ZIP from the GitHub release, and extract it over the existing installation. Keep your existing `config` folder and settings. Do not rely on the in-app updater for this upgrade.

The v0.5.3 HF1-to-v0.5.4 in-app update path has now been tested successfully. Future updates continue to use verified packages, channel metadata and the staged updater installation process.

**Minimum supported version:** v0.5.3 HF1. Older Stable and Beta releases are no longer offered in the in-app version selector. Older GitHub releases remain available for historical reference.

### What's new in v0.5.4

- **Game Session UI:** Refined the session card, status hierarchy, spacing and centred guidance beneath the card.
- **Alpha updater foundation:** Added deliberate Stable-to-Alpha opt-in. Alpha releases are discovered separately; once Alpha is installed, only newer Alpha builds are accepted. Alpha-to-Stable/Beta switches and Alpha downgrades are blocked by both the backend and updater helper.
- **Package channel metadata:** Release packages carry channel and version markers used to validate update transitions. Existing Stable and Beta update paths remain separate.
- **Scope boundary:** v0.5.4 adds updater groundwork only; it does not add GTA VI telemetry or live game integration.

### What's new in v0.5.3 HF1

- **Updater compatibility:** The updater helper is taken from the currently installed application, rather than the target package. This avoids launching an older helper with an incompatible command-line protocol during downgrades.
- **Updater diagnostics:** Updater lifecycle and failure details are written to `logs/updater.log` and included in the in-app Logs view.
- **GTA VI detection:** Supports direct game-process detection and the visible Americas game window. VODKA itself is not treated as proof that the game is running.
- **Hotfix version handling:** Recognises the `hfN` suffix when comparing update versions.

### What's new in v0.5.3

- **Clear dropdown affordances:** Added a visible down arrow to make selectors recognisably interactive.
- **Consistent modern styling:** Refined dropdown surfaces, spacing, borders, popup lists, hover and selected states.
- **Application-wide coverage:** Updated language, Stable/Beta channel, older-version, profile and Discord image asset selectors.
- **Preserved behaviour:** Existing selection logic, translations and Stable/Beta channel handling remain unchanged.
- **More readable in-app Patch Notes:** Reformatted every release entry with a clear summary, section heading and scannable bullet points. Existing expandable entries and text sizing are unchanged.

## Included in v0.5.2

**v0.5.2 was a Stable UI/UX refinement release** focused on a clearer Custom Presence workspace and a more accurate live preview.

### v0.5.2 highlights

- **Redesigned Custom Presence workspace:** Moved Live Preview to the top and separated Text Content, Image Customisation and Profiles into clear sections.
- **Actual Discord image previews:** The preview now loads and displays the selected Discord application images instead of showing only asset keys, and refreshes when the available assets are reloaded.
- **Cleaner preview typography:** Removed distracting outlines and refined spacing around the activity title, Details and State.
- **Seven-language interface:** The redesigned layout and its section labels are available in English, French, Spanish, German, Russian, Chinese and Japanese.

### Included in v0.5.1

**v0.5.1 improved log session reliability and the live Logs page.**

- **Fresh log sessions:** Each backend launch starts a new log file, preventing entries from previous application sessions from appearing in the current session.
- **Automatic live log updates:** The Logs page refreshes automatically while open; there is no manual refresh button.
- **Scroll position preservation:** New log content does not interrupt reading older entries. The view follows new entries only when it was already at the bottom.

### Included in v0.5.0

**v0.5.0 was the first Stable release of the Custom Rich Presence feature line.** It consolidated the complete Beta and Release Candidate development cycle into one production release.

### What's new in v0.5.0

- **Custom Presence editor:** Added a dedicated workspace for configuring the Details and State shown in Discord Rich Presence, with live updates and a preview.
- **Persistent settings and profiles:** Custom text and image settings are saved locally. Create, load, overwrite and delete named Custom Presence profiles.
- **Custom Discord images:** Select a main image and optional small image from available Discord application assets or enter asset keys manually. Configure independent hover text and preview the actual images.
- **Master customisation toggle:** Disable all Custom Presence customisation to restore the original default Discord activity without losing saved custom settings.
- **Reset and validation:** Restore the application defaults and validate required text, character limits and image asset values.
- **Seven-language support:** Custom Presence controls, status messages and Patch Notes are localised in English, French, Spanish, German, Russian, Chinese and Japanese.
- **Logs and usability:** Added a dedicated Logs page with backend diagnostics, collapsed Patch Notes, a clearer version-history selector, faster startup and release checks, and interface refinements.
- **Pause and resume:** Added a clear PAUSED state and prompt worker response. Pausing clears Discord Rich Presence and closes the IPC session.
- **Updater reliability:** Improved Stable/Beta channel handling, semantic version ordering, supported-release filtering, verified downloads with SHA-256, settings preservation and safer installation/rollback.
- **Rebrand:** The Windows application is now named GTA RichP and uses GTA-RichP.exe.

> **One-time manual migration for v0.4.x Stable and RC.1 or earlier Beta installations:** Their older updater cannot install the renamed GTA-RichP.exe package. Download the v0.5.2 portable ZIP, extract it into a new folder, copy your existing config folder into that new folder, and launch GTA-RichP.exe. Do not remove the old installation until you have confirmed the new app starts and your settings are present. RC.2 and later installations can update in-app normally.

## Included from previous releases

- Complete interface redesign using Qt 6.
- Live VODKA process detection and Discord Rich Presence status.
- Working pause and resume controls.
- Seven languages with saved preference.
- Windows startup integration and system tray behaviour.
- Full-package OTA installer with SHA-256 verification, settings preservation and rollback protection.
- Windows GUI application mode, so the app does not open an unwanted console window.

Download the Windows portable ZIP from the [latest GitHub release](https://github.com/MrNoway12/GTA-RichP/releases/latest), extract it, and launch GTA-RichP.exe. No Rust, Cargo or Qt installation is required.

## Features

- Discord Rich Presence integration.
- Direct GTA VI process and game-window detection, with VODKA compatibility for existing installations.
- Seven supported languages with saved preferences.
- Custom GTA VI application and system tray icon.
- Close to tray; left-click the tray icon to reopen and use the tray menu to exit.
- Optional launch with Windows.
- Dark, resizable Qt interface.
- Custom Details and State with persistent settings.
- Named Custom Presence profiles and custom Discord images.
- Live Rich Presence preview.
- Master toggle to restore the original default activity.
- Alpha-only **New automatic activity controls** workspace with independent Map Area, Vehicle Activity and Mission Status options.
- Alpha in-process telemetry bridge, automatically deployed by RichP through the bundled ViceHook runtime; current fields are player availability and on-foot/in-vehicle state.
- Patch Notes and release history.
- Stable and Beta update channels, with Stable selected by default.
- Deliberate opt-in to the experimental Alpha update channel, with Alpha-only updates after installation.
- GitHub update checks, verified portable downloads, in-place installation and rollback handling.
- Browse previous releases and manually install older versions.
- Dedicated Logs tab with backend diagnostics.

## Release strategy

- **Stable:** main is the production release line. v0.5.5-hf1 is the latest published Stable release; v0.5.5 remains the Alpha foundation.
- **Beta:** develop remains the separate preview/development line. Broader feature work for v0.6 and later stays on Beta.
- **Alpha:** an experimental channel entered only through the explicit opt-in in a Stable installation. Current development is Cargo version `0.5.5-alpha.2.1` and user-facing build name `Alpha.2.1`. Alpha hotfixes retain the same sequence and use SemVer suffixes such as `0.5.5-alpha.2hotfix1` (displayed as `Alpha.2hf1`). Once installed, Alpha can update only to newer Alpha builds or deliberately return to Stable through the factory-reset path. Direct Alpha-to-Beta switching remains blocked. The Alpha app displays Alpha Patch Notes only.
- Stable, Beta and Alpha release discovery and validation are separate. Alpha is never treated as Beta or as the latest Stable release.
- Patch updates in the v0.5.x line do not require Release Candidates. RCs are reserved for major `0.*` updates when explicitly planned.

## Roadmap

This section describes the planned future direction of GTA RichP. It is intentionally focused on upcoming work rather than recapping released updates.

| Version | Focus | Planned work |
|---|---|---|
| **v0.5.4** | Game Session UI and Alpha updater foundation | Delivered: refined Game Session hierarchy, deliberate Stable-to-Alpha opt-in, separate release discovery, and backend/updater-enforced Alpha-only updates. |
| **v0.5.5** | Final 0.5.x Stable update and Alpha preparation | Delivered: corrected installed-channel identity, Stable hotfix classification, saved-channel alignment after update/downgrade, legacy package metadata refresh, safer rollback, regression coverage, and preliminary telemetry SDK research. No live telemetry or permanent game plugin is included. |
| **v0.6** | Experimental live integration | Build the first controlled end-to-end telemetry flow and establish which supported game-state information can be read and communicated reliably. |
| **v0.7** | Telemetry-driven Discord Presence | Explore translating verified in-game activity into dynamic Discord Rich Presence, with clear handling for unavailable or uncertain telemetry. |
| **v0.8** | Integration expansion | Expand supported telemetry and presence scenarios while improving compatibility, resilience and user-facing controls. |
| **v0.9** | Optimisation and reliability | Refine the integration architecture, performance, recovery behaviour and compatibility, followed by broad regression testing. |
| **v1.0** | First major release | Deliver the first major release with a mature, tested integration and a polished, reliable companion-app experience. |

## Building on Windows

The application uses a Qt 6 frontend and a Rust backend/updater. The release channel is stamped into each new package and validated independently of the visible update-channel selector.

Requirements:
- Windows 10 or Windows 11.
- Rust stable toolchain.
- CMake 3.21 or newer.
- Qt 6.8.2 for MSVC 2022 x64.
- Visual Studio 2022 C++ build tools.

The GitHub Actions Windows workflow runs the Rust tests, builds the backend and updater, configures and builds the Qt frontend, bundles the Qt runtime, and uploads a portable ZIP artifact.

## Release History

Release history is separated by channel so Stable production releases, Beta/Release Candidate development builds and experimental Alpha releases are easy to distinguish.

### Stable releases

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
| v0.4.3 | GUI polish: cleaner styling, scrollable Patch Notes, improved game-status badges and simplified Presence preview. |
| v0.4.3-hotfix1 | Fixed OTA updater helper file-lock collisions and improved Windows startup error reporting and checkbox rollback. |
| v0.4.4 | Prevented redundant update prompts, replaced shell-based startup registration with direct registry access, and restored v0.4.3 in-app Patch Notes. |
| v0.4.5 | First integration of Stable and Beta update channels, independent release discovery, version history, SHA-256 update verification and Beta-only development branding. |
| v0.4.6 | Fixed Windows application icon persistence, strengthened package validation and added regression tests. |
| v0.4.6-hotfix1 | Added missing in-app v0.4.5/v0.4.6 notes and synchronised the displayed version with Cargo metadata. |
| v0.4.7 | Improved backend response handling, channel separation, Beta-to-Stable downgrade support and settings preservation. |
| v0.4.8 | Introduced the green Stable identity while keeping Beta branding exclusive to preview builds. |
| v0.4.8-hotfix1 | Corrected Stable build branding and restored recent Patch Notes. |
| v0.4.8-hotfix2 | Confirmed the green STABLE badge and standard production window title in the tested Stable build. |
| **v0.5.0** | **First Stable release:** consolidates the complete Custom Presence feature set and reliability work from the Beta and RC cycle. |
| **v0.5.1** | **Stable maintenance release:** starts a fresh backend log session on each launch and automatically refreshes the Logs page while preserving scroll position. |
| **v0.5.2** | **Stable UI/UX refinement release:** redesigns the Custom Presence workspace, displays actual Discord application images in Live Preview, and cleans up preview typography. |
| **v0.5.3** | **Stable UI/UX refinement release:** modernises dropdown selectors throughout the application, adds visible arrows and improves in-app Patch Notes readability. |
| **v0.5.3 HF1** | **Stable maintenance hotfix:** improves GTA VI detection and updater diagnostics, stages the updater helper from the current installation to preserve protocol compatibility, and establishes the minimum supported version. |
| **v0.5.4** | **Stable UI and updater-foundation release:** refines the Game Session interface and adds a deliberately opted-in, isolated Alpha update channel with backend and updater-helper enforcement. |
| **v0.5.5** | **Final v0.5.x Stable maintenance release:** corrects installed-channel identity and Stable hotfix detection, aligns update-channel settings after downgrades, refreshes legacy package metadata, strengthens rollback protection, and adds regression tests plus preliminary Alpha telemetry SDK research. |

### Beta and Release Candidate builds

These are preview and development builds from the `develop` branch. They are listed separately from production Stable releases.

| Version | Description |
|---|---|
| v0.5.0-beta.1 | Started the Custom Rich Presence development line. |
| v0.5.0-beta.2 | Integrated Stable v0.4.7 updater reliability, channel validation, Beta-to-Stable downgrade support, settings preservation and regression tests. |
| v0.5.0-beta.3 | Added Custom Presence UI foundations, image/profile placeholders, a live preview layout and scrollbar refinements. |
| v0.5.0-beta.4 | Made Custom Details and State functional, with Apply-to-Discord live updates and 128-character validation. |
| v0.5.0-beta.5 | Added persistent Details and State, named profiles, localisation, Logs diagnostics, faster startup/release checks, a dropdown version selector and UI refinements. |
| v0.5.0-beta.6 | Added custom main and optional small Discord images, hover text, asset selection, live image preview and profile integration. |
| v0.5.0-beta.6hotfix1 | Fixed release discovery and semantic version ordering for compound prerelease hotfix versions. |
| v0.5.0-beta.7 | Added Reset to Defaults, input validation, and reliable pause/resume behaviour that clears Discord activity while paused. |
| v0.5.0-rc.1 | Rebranded the application to GTA RichP, consolidated v0.5.0 Patch Notes, and hardened updater/version handling. |
| v0.5.0-rc.2 | Added the Custom Presence master toggle, fixed Restore Defaults image handling, validated image combinations and completed the executable rename. |

### Alpha releases

Alpha is a separate experimental channel entered deliberately from a Stable installation. Alpha.2 is the first public gameplay telemetry test release. It is experimental and intended for community testing.

| Version | Description |
|---|---|
| **Alpha.1** | Established the experimental Alpha channel, deliberate Stable opt-in, Alpha-only update safeguards and the initial telemetry/SDK research foundation. |
| **Alpha.2** | First public gameplay telemetry experiment. Bundles ViceHook 0.36.0 and the RichP in-process plugin; RichP automatically manages deployment through Tequila. Reports player availability and on-foot/in-vehicle state. Includes protocol/build/freshness validation, safe installation guards, pinned dependency hashes and automated Windows packaging. Map Area, mission details and specific vehicle names remain unavailable pending verified sources. |
| **Alpha.2.1** | Modern updater and release browsing, automatic update checks only at startup and exit, a Minimize to system tray preference, and a transactional Alpha-to-Stable factory reset that installs Stable defaults and rolls back safely if restart fails. |

- User-facing sequence: `Alpha.1`, `Alpha.2`, `Alpha.3`, and so on.
- Cargo versions and GitHub tags use SemVer, for example `0.5.5-alpha.1` and `v0.5.5-alpha.1`.
- Alpha hotfixes use labels such as `Alpha.1hf1` and version suffixes such as `0.5.5-alpha.1hotfix1`.
- Alpha builds are pre-releases for external/community testing. Once installed, the updater accepts only newer Alpha builds and blocks channel changes and downgrades.

### Alpha.2.1 — updater and tray changes\n\n- Replaced the previous update-check interaction with automatic checks at application startup and exit; no periodic update polling is used.\n- Added Stable return from Alpha through a staged factory reset. Stable package defaults replace Alpha settings, and rollback retains the original Alpha settings and files until the new app restarts successfully.\n- Added a persisted Minimize to system tray preference; the tray Exit action still exits the application.\n- Added support for the `Alpha.2.1` SemVer revision format while preserving Alpha sequence and hotfix ordering.\n\n### Alpha.2 — public experimental testing notes

**New gameplay telemetry integration**
- Bundles the official ViceHook 0.36.0 runtime and a GTA RichP-owned in-process telemetry plugin in the portable package.
- RichP detects Tequila and automatically deploys its managed integration files. Users do not install a separate app, manually copy an ASI, or configure a loader.
- The plugin runs read-only native calls on the game script thread and reports player availability and on-foot/in-vehicle state through a loopback-only UDP bridge.
- Custom Presence retains priority. When telemetry is missing or stale, RichP falls back to its original default activity.
- The backend validates telemetry protocol version, game build identity, sequence and snapshot freshness.

**Safety and reliability**
- RichP does not overwrite unknown or newer ViceHook installations, conflicting plugin files, or disabled mod files.
- Deployment respects Tequila's all-mods-off setting and avoids reparse-point paths and the GTA VI game directory.
- Windows CI pins and verifies the ViceHook release archive and DLL SHA-256, compiles the telemetry plugin against the matching SDK, and includes the runtime and plugin in the portable package.
- Research identified mutable game-owned player/entity handle registries. Direct external memory reads were deliberately rejected rather than relying on unsafe pointers.

**Experimental limitations**
- Currently exposed telemetry: player availability and on-foot/in-vehicle state.
- Map Area, mission details and specific vehicle names remain unavailable until their data sources are verified.
- Developer live test passed on GTA VI 1.0.2.1 Story Mode with Tequila 0.7.2. Public testing is requested to validate other configurations.
- ViceHook is an in-process native mod runtime. Use this experimental build in offline Story Mode only.


- User-facing sequence: `Alpha.1`, `Alpha.2`, `Alpha.3`, and so on.
- Cargo versions and GitHub tags use SemVer, for example `0.5.5-alpha.1` and `v0.5.5-alpha.1`.
- Alpha hotfixes use labels such as `Alpha.1hf1` and version suffixes such as `0.5.5-alpha.1hotfix1`.
- Alpha builds are pre-releases for external/community testing. Once installed, the updater accepts only newer Alpha builds and blocks channel changes and downgrades.


The detailed engineering record is maintained in [the Alpha.2 telemetry handoff](docs/ALPHA_2_TELEMETRY_HANDOFF.md) and [the telemetry research log](docs/ALPHA_TELEMETRY_RESEARCH.md).

## Credits

**Created by [@MrNoway12](https://github.com/MrNoway12)**

Developed with the assistance of AI.

## Licence

GTA RichP is licensed under the [MIT License](LICENSE). You may use, copy, modify, merge, publish, distribute, sublicense and/or sell copies of the software, subject to the licence conditions.

Third-party dependencies and any separately identified assets remain subject to their own licences and notices. The MIT licence for GTA RichP does not relicense third-party software or grant rights to use code from other projects.

## Disclaimer

GTA RichP is an independent fan-made project. It is not affiliated with, endorsed by, or sponsored by Rockstar Games, Take-Two Interactive or Discord. Grand Theft Auto and related trademarks belong to their respective owners.
