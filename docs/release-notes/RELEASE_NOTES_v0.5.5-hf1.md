# GTA RichP v0.5.5-hf1

## Stable-to-Alpha update handoff

- Fixed the Stable-to-Alpha installation handoff. After a Stable user explicitly opts into Alpha and the app discovers an Alpha release, the installation step now honours the saved Alpha opt-in instead of falling back to Stable.
- This resolves the case where the updater found an Alpha build but then incorrectly reported that the installed Stable version was already up to date.
- Stable-to-Alpha still requires deliberate user opt-in. Once Alpha is installed, the updater remains restricted to newer Alpha builds.

## Maintenance scope

- Minimal updater reliability hotfix.
- No new application features.
- No changes to the Beta channel or Alpha release contents.

## Compatibility

- v0.5.5-hf1 is the minimum supported Stable version for the corrected in-app Stable-to-Alpha opt-in path.
- Users on Stable v0.5.5 should update to v0.5.5-hf1 before joining Alpha.
- Alpha.1hf1 remains a separate experimental pre-release and is installed through the explicit Alpha opt-in flow.
