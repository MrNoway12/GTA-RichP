# GTA RP by Sam

**A lightweight Discord Rich Presence companion for GTA VI on Windows.**

GTA RP by Sam is an independent companion application that displays your GTA VI gaming activity through Discord Rich Presence. It detects the VODKA process and provides a clean, multilingual interface.

## Current Version: v0.4.1

v0.4.1 improves the Presence page layout and keeps the v0.4.0 in-app updater that checks the latest published stable GitHub release, offers the update, verifies the downloaded portable package using its SHA-256 digest, and installs it in the existing application folder. Settings and language preferences are preserved. The updater includes rollback protection if installation or restart fails.

Updates are checked automatically at startup. You can also check manually from Settings. The updater only installs published stable releases; prereleases and drafts are ignored.

**v0.4.1 is now the main development and release line.** The v0.3.5-hotfix1 release is superseded.

## Features

- Discord Rich Presence integration.
- Automatic VODKA process detection.
- Seven supported languages: English, French, Spanish, German, Russian, Chinese and Japanese.
- Instant language switching with saved preferences.
- Custom GTA VI application and system tray icons.
- Minimize to system tray; left-click to reopen and right-click for Exit.
- Windows startup option.
- Resizable dark-themed interface.
- Readable, scrollable Patch Notes.
- v0.4.0: GitHub-based update checks, verified portable downloads, in-place installation and rollback handling.
- v0.4.1: Improved Presence panel spacing so the Leonida state and presence status badge fit inside the card.

## Building on Windows

Requirements:
- Windows 10 or Windows 11.
- Rust toolchain installed.

Run `build-release.bat`. The script builds both application binaries and assembles a portable folder and ZIP under the release output directory. The portable package contains the main application, updater helper, icon and settings configuration.

The GitHub Actions Windows workflow runs the Rust test suite, builds both binaries and uploads a portable ZIP artifact.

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

## Credits

**Created by Sam La Street**

Developed with the assistance of AI.

## Disclaimer

GTA RP by Sam is an independent fan-made project. It is not affiliated with, endorsed by, or sponsored by Rockstar Games, Take-Two Interactive or Discord. Grand Theft Auto and related trademarks belong to their respective owners.
