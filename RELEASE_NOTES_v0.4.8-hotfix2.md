# GTA RP by Sam v0.4.8-hotfix2

## Stable branding fix — confirmed

- Ships the Stable branding correction: Stable builds display the green STABLE badge and the standard `GTA RP by Sam` window title, without the `[BETA]` suffix.
- The purple BETA badge and `[BETA]` title remain exclusive to Beta builds.
- The corrected portable Windows build was launched and visually tested successfully.

## Confirmed on GitHub

- The fix is merged into the `main` branch through PR #24.
- Merge commit: `4d4e7c3ef6fbe09fd0953ae5bcb388b15f36edf3`.
- The Windows build workflow now determines the channel explicitly from the GitHub event context.
- CI verifies the CMake channel setting and generated Visual Studio project before compiling and packaging. A channel mismatch fails the build.

## In-app Patch Notes

- Preserves the v0.4.8 and v0.4.8-hotfix1 history.
- Adds this v0.4.8-hotfix2 entry to record that the Stable branding correction is confirmed, tested, and present on GitHub.

## Installation

Download the Windows portable ZIP, extract it, and launch `gta-rp-by-sam.exe`.

**Channel:** Stable  
**Version:** 0.4.8-hotfix2  
**Type:** Stable hotfix
