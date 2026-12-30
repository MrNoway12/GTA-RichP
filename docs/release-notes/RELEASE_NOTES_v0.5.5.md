# GTA RichP v0.5.5

## Release-channel identity

- The installed release channel is now resolved from package metadata and build-time channel information before falling back to legacy version handling.
- Historical Stable hotfix versions such as `v0.5.3-hf1` remain Stable even when an older saved update preference contains `beta`.
- Legacy Beta and Release Candidate version suffixes continue to identify Beta builds; Alpha suffixes continue to identify Alpha builds.
- The Rust backend and updater now receive the resolved release channel from the Windows build workflows.

## Updater and downgrade reliability

- After an update or manual version installation, the saved update-channel preference is aligned with the channel of the package that was installed.
- The updater always refreshes release-channel and release-version markers from the target package, including when downgrading to older archives that predate those markers. This prevents newer package metadata from being left behind after a downgrade.
- Language, profiles and other user settings remain preserved.
- The saved settings and release metadata files are included in updater rollback protection so a failed update restores the previous settings and package identity together with the previous application files.
- The rollback manifest now tracks files as they are safely backed up, so a mid-install failure restores files already touched without deleting files that had not yet been processed.
- Added regression coverage for channel precedence, legacy Stable hotfix classification and settings preservation.

## Alpha foundation

- v0.5.5 is the final 0.5.x Stable foundation planned before the experimental Alpha programme.
- Added preliminary SDK research in docs/ALPHA_TELEMETRY_RESEARCH.md. The VODKA-compatible modsdk is the first proof-of-concept candidate, subject to verification against the local game build and VODKA version.
- This release contains preparation and channel-reliability work only. It does not include live GTA VI telemetry or a permanent game plugin.

## Compatibility

- Stable and Beta remain separate release lines.
- Stable-to-Alpha still requires deliberate opt-in.
- Installed Alpha builds remain restricted to newer Alpha builds; Alpha-to-Stable/Beta transitions and Alpha downgrades remain blocked.
- v0.5.x patch releases do not require a Release Candidate.
