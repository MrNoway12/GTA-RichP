# GTA RichP — Development Roadmap

This roadmap describes the intended direction of the project. Stable, Beta and Alpha are separate release paths with distinct purposes. Scope may be refined as development and testing progress.

## v0.5.x — Stabilisation, reliability and UI polish

**Focus:** improve the existing application and prepare a safe foundation for experimental Alpha work without introducing live game integration prematurely.

### Delivered and current Stable milestones

- **v0.5.0:** first public Stable release of the Custom Rich Presence feature set.
- **v0.5.1:** Logs improvements and backend session reliability.
- **v0.5.2:** Custom Presence workspace redesign and Live Preview improvements.
- **v0.5.3:** modern dropdown styling and Patch Notes readability.
- **v0.5.3-hf1:** updater reliability, updater diagnostics and GTA VI detection improvements.
- **v0.5.4:** Game Session UI refinement and the initial Alpha updater foundation. Stable users can deliberately opt into Alpha; installed Alpha builds are restricted to newer Alpha releases.

### v0.5.5 — Final 0.5.x Stable update and Alpha foundation

**Focus:** finish the 0.5.x reliability work, close the updater/channel edge cases and establish a clean v0.5.5 baseline for the separate Alpha programme.

#### Updater and channel reliability
- Ensure the installed channel is derived from package metadata and release identity, not merely from the user's saved update preference.
- Keep historical Stable releases and hotfixes (including v0.5.3-hf1) classified as Stable even when old settings contain a Beta preference.
- When a package is installed or manually downgraded, align the saved update channel with the package channel while preserving all unrelated user settings.
- Always refresh release-channel and release-version markers from the target package, including downgrades to legacy archives that predate those markers.
- Embed the resolved Stable/Beta/Alpha channel in the Rust backend and updater at build time, and retain package metadata as the primary runtime source.
- Verify Stable-to-Stable upgrades/downgrades, Beta-to-Stable transitions, Alpha opt-in and Alpha-only update enforcement.

#### Bug fixes, regression coverage and polish
- Address confirmed regressions found during v0.5.4 usage; do not add speculative or unrelated changes.
- Expand regression tests around channel identity, package metadata, settings preservation, legacy downgrade metadata refresh and partial-install rollback.
- Recheck Logs, startup/shutdown, Game Session and Custom Presence for regressions.
- Apply only small UI refinements where a concrete inconsistency is found; no broad redesign.

#### Alpha preparation
- Freeze v0.5.5 as the intended Alpha foundation.
- Initial SDK research and comparison is documented in [docs/ALPHA_TELEMETRY_RESEARCH.md](docs/ALPHA_TELEMETRY_RESEARCH.md). The VODKA-compatible modsdk is the first proof-of-concept candidate; Menyoo DX12 and the standalone GTA 6 Mod SDK remain alternatives/references.
- Verify the candidate against the user's actual game build and installed VODKA version before committing to a dependency.
- Define and validate the future lightweight communication bridge between a game-side component and the Windows companion app.
- Document failure handling, compatibility and isolation requirements before implementing a game-side component.
- Keep the work at research and architecture level: no live GTA VI telemetry or permanent game plugin is introduced in v0.5.5.

#### Release completion
- Update README, roadmap, release notes and all seven in-app Patch Notes languages.
- Complete Windows CI, Rust regression tests and manual Stable/Beta/Alpha transition checks.
- Publish v0.5.5 as the final 0.5.x Stable update after the maintainer has tested the build.

#### Explicit exclusions
- No live GTA VI telemetry implementation.
- No permanent game plugin or SDK integration.
- No major new application features or unrelated architectural rewrite.
- No RC for this v0.5.x patch release.

## Alpha.2 — Automatic activity companion foundation

**Current public Alpha development target.** Deliver the first substantial companion-app implementation as one community-facing experimental release.

- Add a dedicated **New automatic activity controls** sidebar tab, with independent master, Map Area, Vehicle Activity and Mission Status controls.
- Persist the automatic activity settings independently from Custom Presence.
- Allow the complete Custom Presence editor to be disabled and visibly greyed out without deleting saved text, images or profiles.
- Add a versioned loopback telemetry receiver and validated snapshot-to-Discord activity composition.
- Reject unsupported, malformed, oversized or stale telemetry and fall back to the existing default GTA RichP activity when no fresh snapshot is available.
- Keep the existing Discord IPC, process/window detection, pause/resume, updater, logs and language support intact.
- Show Alpha release notes only in Alpha builds.
- A compatible VODKA/modsdk game-side sender is still required for live telemetry; the receiver foundation alone does not provide game data.
- Publish Alpha.2 for external/community testing when the companion implementation and Windows CI are ready. Follow up with `Alpha.2hf1`, `Alpha.2hf2`, etc. as needed.

## v0.6 — Experimental live game integration

**Focus:** begin the first controlled implementation of live game-state integration in the separate Alpha development path.

- Prototype a permitted and technically reliable game-data source.
- Establish a lightweight game-side component and communication bridge.
- Validate accessible state data and safe failure behaviour.
- Keep the integration isolated from the Stable release line.

## v0.7 — Telemetry-driven Discord Presence

**Focus:** use validated telemetry to drive dynamic Discord Rich Presence.

- Map supported game states and activities to Discord Details and State.
- Handle transitions, unavailable data and reconnects cleanly.
- Preserve user customisation and sensible default presence behaviour.

## v0.8 — Integration Expansion

**Focus:** expand validated game integration and improve the companion workflow.

- Extend supported game-state coverage where technically feasible.
- Improve configuration, diagnostics and compatibility.
- Incorporate external Alpha testing feedback.

## v0.9 — Optimisation and architectural cleanup

**Focus:** prepare the application for its first major release.

- Optimise performance and resource usage.
- Review and simplify the application architecture.
- Fix remaining bugs and edge cases.
- Improve recovery, updater safety and compatibility.
- Complete regression testing and documentation.

## v1.0.0 — Major release

**Focus:** deliver a polished and reliable release with the agreed, tested feature set.

## Release-line and versioning rules

- **Stable:** `main` is the production release line. Stable users remain on Stable unless they deliberately opt into Alpha.
- **Beta:** `develop` is the separate preview/development line. Broader v0.6+ feature work belongs here.
- **Alpha:** a separate experimental update channel. Stable-to-Alpha requires deliberate opt-in. Once installed, Alpha can update only to newer Alpha builds; Alpha-to-Stable/Beta and Alpha downgrades are prohibited by the updater.
- Alpha user-facing versions are `Alpha.1`, `Alpha.2`, `Alpha.3`, etc. Cargo versions use SemVer, for example `0.5.5-alpha.1`, with GitHub tags `v0.5.5-alpha.1`. Alpha hotfixes use suffixes such as `Alpha.1hf1` / `0.5.5-alpha.1hotfix1`.
- Alpha builds are experimental pre-releases intended for external/community testing. Do not hold a build back solely because it may contain bugs; label known issues and communicate the risks clearly.
- v0.5.x patch updates do not require Release Candidates. RCs are reserved for major `0.*` updates when explicitly planned.
- Keep Stable, Beta and Alpha release assets, branding and update discovery separate. Do not mix Beta or experimental integration features into Stable without validation and explicit approval.

## Product boundaries

GTA RichP is an independent Windows companion application. Existing process detection is not direct GTA VI telemetry. Live game-state integration depends on a reliable, permitted data source and must be validated before implementation.
