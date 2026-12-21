# GTA RP by Sam v0.5.0-beta.2

**Beta prerelease — integration of Stable v0.4.7 reliability improvements**

This Beta build brings the tested Stable v0.4.7 maintenance work into the separate Beta development line. Beta branding and Beta update-channel defaults are retained.

## What's included

- Fixed incomplete backend responses caused by fragmented TCP delivery, with bounded response handling and JSON validation.
- Corrected Stable and Beta release-history filtering.
- Added validation so manually selected releases must belong to the currently selected update channel.
- Added support for switching from a Beta prerelease back to the latest Stable release, including the downgrade path.
- Strengthened settings preservation during full updates and downgrades.
- Added safer handling when the existing settings file is missing.
- Improved updater package validation, including required application icon checks.
- Added regression tests covering prerelease detection, channel membership, and settings preservation.

## Beta channel

- Version: `0.5.0-beta.2`
- Git tag: `v0.5.0-beta.2`
- This is a GitHub prerelease and is intended for users who select the Beta update channel.
- Stable v0.4.7 remains unchanged on the Stable channel.

## Testing

The integration was built on Windows and manually tested successfully before being merged into `develop`. This version bump will receive its own clean Windows CI build before publication.
