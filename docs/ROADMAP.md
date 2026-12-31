# GTA RichP — Development Roadmap

This roadmap summarises the planned direction of GTA RichP. Release scope may be refined as development and testing progress.

## v0.5.x — Stabilisation and cleanup

- **v0.5.6:** Delivered updater improvements, including manual update checks, install confirmation and release-aware Beta availability.
- **v0.5.7:** Repository and project cleanup. Refresh documentation, organise repository files and improve release packaging. No unrelated feature work.

## v0.6.x — Telemetry foundation

Develop and validate the telemetry integration foundation. Research and test permitted, technically reliable game-data sources before committing to an implementation.

## v0.7.x — Feature expansion

Expand the companion app, including the planned in-app map and further useful game-session features.

## v0.8.x — Game integration preparation

Prepare broader game integration based on validated and permitted data sources. Improve configuration, diagnostics and compatibility.

## v0.9.x — Optimisation and architecture

- Improve performance and resource usage.
- Simplify the application architecture.
- Address remaining bugs and edge cases.
- Improve recovery, updater safety and compatibility.
- Complete regression testing and documentation.

## v1.0.0 — Major release

Deliver a polished, reliable companion-app experience with the agreed and tested feature set.

## Release channels

- **Stable:** `main` is the production release line.
- **Beta:** `develop` is the preview and development line.
- **Alpha:** a separate public experimental update channel, entered deliberately from Stable.

Keep release assets, branding and update discovery appropriate to each channel. Do not mix experimental work into Stable without validation and explicit approval.

## Product boundaries

GTA RichP is an independent Windows companion application. Existing process detection is not direct GTA VI telemetry. Live game-state integration depends on a reliable, permitted data source and must be validated before implementation.
