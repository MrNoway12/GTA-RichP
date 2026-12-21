# GTA RP by Sam — Development Roadmap

This roadmap describes the intended direction of the project. Version scope and ordering may change as features are implemented, tested and reviewed. Stable and Beta remain separate release lines.

## Stable — v0.4.x

**Focus:** maintenance, updater reliability, compatibility and bug fixes.

- Maintain reliable update, rollback and downgrade behaviour.
- Preserve user settings during updates and channel changes.
- Keep Stable/Beta release discovery and validation separate.
- Fix regressions without introducing unfinished Beta features.
- Keep the Stable application free of Beta branding.

**Goal:** maintain a dependable official release line while new features are developed independently in Beta.

## Beta — v0.5.x: Custom Rich Presence

**Focus:** turn the Custom Presence interface into a working, configurable Discord Rich Presence editor.

### Delivered Beta milestones

- **v0.5.0-beta.1 — Foundations:** established the initial Custom Rich Presence development foundations and backend integration.
- **v0.5.0-beta.2 — Reliability integration:** brought the tested Stable v0.4.7 updater and channel reliability improvements into the Beta line, including downgrade handling and settings preservation.
- **v0.5.0-beta.3 — Interface foundations:** added the Custom Presence page, Details and State fields, image and profile placeholders, and the Live Preview layout.
- **v0.5.0-beta.4 — Functional text editing:** enabled custom Details and State, added Apply, connected Qt to the Rust backend, and applied changes to the running Discord Rich Presence without restarting the application.

### Remaining v0.5.x objectives

- Custom large and small Discord presence images, including image text where supported.
- Multiple saved Custom Presence profiles.
- Create, edit, save, load, switch between and delete profiles.
- Persistent configuration so custom text and profile settings survive application restarts.
- A live preview that reflects the currently selected custom presence.
- Clear reset/default options and validation for user-entered values.
- Review the Custom Presence architecture and keep the existing default presence, pause/resume, timestamps and updater behaviour reliable.

These features will be delivered incrementally in Beta builds. Individual Beta version numbers will be assigned as each scope is agreed and implemented; this list does not promise that every remaining item will fit into a single release.

## v0.6 — Feature Expansion

**Focus:** expand the application beyond the initial Custom Rich Presence feature set.

- Build on the completed v0.5.x customisation foundation.
- Introduce the next agreed user-facing features.
- Improve configuration, usability and quality-of-life workflows based on Beta testing.

Detailed scope will be defined after the v0.5.x feature line is complete.

## v0.7 — Further Functionality

**Focus:** continue expanding functionality and refine how the application works as a companion.

- Develop additional capabilities based on the results of v0.6.
- Improve integration between the application, presence configuration and supported game-related data sources.
- Continue usability and compatibility improvements.

Detailed scope will be defined closer to development.

## v0.8 — Real-Time Game Integration

**Focus:** investigate and implement real-time awareness of supported in-game activity.

- Explore reliable ways to detect relevant game state and player activity.
- Display supported activity context in Discord Rich Presence.
- Handle transitions between game states cleanly.
- Preserve graceful behaviour when game data is unavailable.

This stage depends on a reliable, technically feasible and permitted source of game data. It does not assume that GTA VI telemetry or internal game APIs are currently available.

## v0.9 — Optimisation and Reliability

**Focus:** prepare the application for its first major release.

- Optimise performance and resource usage.
- Review and simplify the application architecture.
- Fix remaining bugs and edge cases.
- Improve recovery, updater safety and compatibility.
- Complete regression testing across supported workflows.
- Finalise documentation and release processes.

## v1.0 — First Major Release

**Focus:** deliver the first major release after the planned feature work and reliability improvements.

- Ship a polished, stable user experience.
- Include the completed and tested feature set selected for v1.0.
- Provide reliable installation, updates and recovery.
- Publish complete user and project documentation.

## Product boundaries

GTA RP by Sam is an independent Windows companion application. Its existing process detection and Discord Rich Presence features must not be described as direct GTA VI telemetry. Any real-time game-state integration requires a reliable and permitted data source, and will be validated before implementation.

## Release-line rules

- **Stable:** `main` and the v0.4.x release line.
- **Beta:** `develop` and the v0.5.x prerelease line while Custom Rich Presence is developed.
- Beta work must not be merged into Stable until it has been tested and explicitly approved.
- Beta prereleases must remain clearly identified and must never be published as the latest Stable release.
