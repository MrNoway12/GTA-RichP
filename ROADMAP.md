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

### v0.5.5 — Alpha groundwork

- Finish the remaining v0.5.x polish and reliability work.
- Prepare the architecture for an isolated experimental Alpha application path.
- Investigate the Windows telemetry/plugin SDK landscape and identify technically accessible game-state information.
- Research a lightweight communication bridge between a future game-side component and the Windows companion app.
- Define process boundaries, failure handling and compatibility constraints before implementing live telemetry.
- Keep this phase as groundwork: do not introduce actual GTA VI telemetry integration prematurely.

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
