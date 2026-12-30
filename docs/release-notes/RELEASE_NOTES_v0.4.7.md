# GTA RP by Sam v0.4.7 — Stable maintenance changes integrated into Beta

The following Stable v0.4.7 improvements are now included in the v0.5.0 Beta development branch.

## Update reliability and channel handling
- Fixed version-history responses being read incompletely when backend data arrives in multiple TCP fragments.
- Corrected Stable and Beta release-history filtering.
- Added validation so manually selected releases must belong to the currently selected update channel.
- Added support for switching from a Beta prerelease back to the latest Stable release, including the required downgrade path.

## Settings and updater protection
- Added regression coverage verifying that existing user settings are preserved byte-for-byte during a full update.
- Installation stops safely if the existing settings file is missing.
- Update packages must contain the application icon; incomplete packages are rejected before installation.

## Beta status
- The Beta version remains v0.5.0-beta.1.
- Beta branding and the Beta update-channel default are retained.
- These changes are integrated into the Beta branch but still require a fresh Windows build and end-to-end testing before a new Beta prerelease is published.
