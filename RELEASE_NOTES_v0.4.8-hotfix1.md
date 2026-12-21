# GTA RP by Sam v0.4.8-hotfix1

## Stable branding correction
- Corrected the Windows release build configuration to ensure Stable builds do not inherit the Beta compile definition.
- Stable builds display the green STABLE sidebar badge and no longer show the [BETA] window-title suffix.
- The purple BETA badge and title suffix remain exclusive to Beta builds.

## In-app Patch Notes
- Added the missing v0.4.8 and v0.4.8-hotfix1 release entries to the application's Patch Notes page.
- Preserved the existing release history from earlier versions.

## Build safeguards
- The release workflow starts from a clean Qt build directory.
- CMake receives an explicit typed channel setting.
- The workflow verifies the CMake cache and generated Visual Studio project before compiling and packaging. It fails rather than publishing if Stable/Beta compile definitions do not match the tag.

## Installation
Download the Windows portable ZIP, extract it, and launch `gta-rp-by-sam.exe`.

**Channel:** Stable  
**Version:** 0.4.8-hotfix1  
**Type:** Stable hotfix
