# GTA RP by Sam v0.4.7

## Update reliability and channel fixes

- Fixed version-history responses being read incompletely when backend data arrives in multiple TCP fragments.
- Corrected Stable and Beta release-history filtering.
- Added backend validation so manually selected releases must belong to the currently selected update channel.
- Added support for switching from a Beta prerelease back to the latest Stable release, including the required downgrade path.
- Added regression tests verifying that existing user settings are preserved byte-for-byte during a full update and that installation is safely stopped if the existing settings file is missing.

## Notes

- Stable remains the default update channel.
- The Beta-to-Stable path is implemented and build-verified; a full end-to-end test against a newly prepared Beta build remains part of the subsequent Beta validation work.
