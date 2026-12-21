# GTA RP by Sam

**A standalone Discord Rich Presence companion for GTA VI on Windows.**

GTA RP by Sam detects the VODKA process and displays a GTA VI activity through Discord Rich Presence. It is an independent Windows application with a multilingual Qt interface and a Rust background service.

## Current version: v0.4.6-hotfix1

**v0.4.6-hotfix1 restores the missing in-app release history and displays the correct application version.**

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

## Development roadmap

The roadmap below describes planned work. Items are targets, not promises of delivery; scope and sequencing may change as implementation and compatibility testing progress.

### Stable — v0.4.7 (maintenance and updater reliability)

The 0.4.x line remains focused on improving the existing launcher and its reliability while v0.5.0 is in development.

Planned work:

- Fix general version downgrade handling.
- Fix switching from the Beta channel back to an official Stable release.
- Review version comparison and Stable/Beta release selection.
- Add or improve in-app version history so users can choose an available older release.
- Clearly distinguish upgrades, downgrades and channel changes.
- Preserve user settings and preferences during updates, downgrades and channel switches.
- Strengthen installation validation and rollback behaviour.
- Verify that the application version, selected channel and branding are correct after restart.
- Regression-check existing launcher features, including startup, system tray, icon persistence and Discord Rich Presence.

### Beta — v0.5.0 (Custom Rich Presence)

The 0.5.0 Beta line continues development of Custom Rich Presence while also receiving the complete maintenance improvements delivered in Stable 0.4.7.

**v0.5.0-beta.1 — Initial integration**

- Establish the initial Custom Rich Presence integration and supporting architecture.
- Keep the existing default Rich Presence working while the new functionality is developed.

**v0.5.0-beta.2 — Stable maintenance integration**

- Integrate the complete v0.4.7 maintenance changeset into the Beta branch, not just selected individual fixes.
- Carry forward the updater, downgrade, version-history, channel-switching, settings-preservation, rollback and related reliability improvements delivered in v0.4.7.
- Adapt and verify the changes against the Beta branch without overwriting Beta-specific development.

**v0.5.0-beta.3 — Custom Rich Presence UI foundations**

- Introduce the Custom Rich Presence interface structure.
- Add clearly labelled placeholders for Details and State text, image selection, profile management and the live preview.
- Prepare the UI for later backend integration.
- Clearly identify unfinished controls; placeholders will not be presented as working Discord features.

**Following Beta milestones — progressive functionality**

- Implement custom Presence text.
- Add supported image selection and configuration.
- Develop multiple Presence profiles and profile management.
- Add configuration saving and loading.
- Implement a live Presence preview.
- Improve integration, error handling, usability and reliability.
- Complete a dedicated stabilisation and cleanup phase before the Stable 0.5.0 release.

### Shared maintenance policy

Stable and Beta remain separate development and release channels. When a Stable maintenance release is completed, its full maintenance changeset should be reviewed and integrated into the active Beta branch through the normal Git workflow. Integration must preserve Beta-specific work and be verified on the Beta branch.

## Development status

- **Stable 0.4.x:** Maintenance and reliability work.
- **Beta 0.5.0:** Active Custom Rich Presence development, with Stable maintenance improvements carried forward.
