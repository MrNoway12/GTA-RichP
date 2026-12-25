# GTA RichP v0.5.4

## Game Session interface refinement

- Refined the Game Session card hierarchy, status badge sizing and spacing.
- Moved “Leonida is calling.” and the VODKA launch instruction into a centred section directly beneath the Game Session card.
- Preserved the existing game detection and monitoring behaviour.

## Alpha updater foundation

- Added a deliberate **Join Alpha** action for users on Stable.
- Stable users remain on Stable unless they explicitly opt in.
- Alpha releases are discovered separately from Stable and Beta releases.
- Once an Alpha build is installed, the updater is locked to newer Alpha builds. The backend and updater helper reject Alpha-to-Stable/Beta transitions and Alpha downgrades.
- Beta remains a separate channel; Beta installations cannot opt into Alpha.
- Release packages now carry channel and version metadata so the updater can validate the installed channel and target package independently of the visible UI.

## Compatibility and safety

- Preserved the existing Stable/Beta channel selection and Beta-to-Stable path.
- Kept user settings outside the package replacement process.
- Retained SHA-256 verification, staged installation, backup and rollback behaviour.
- This release adds updater groundwork only. It does not include GTA VI telemetry or live game integration.

## Versioning

The user-facing Alpha sequence remains `Alpha.1`, `Alpha.2`, and so on. Cargo and GitHub tags use semantic versions such as `0.5.5-alpha.1` and `v0.5.5-alpha.1`; Alpha hotfixes use suffixes such as `Alpha.1hf1`.
