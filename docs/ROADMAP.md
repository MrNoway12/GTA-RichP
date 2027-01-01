# GTA RichP — Development Roadmap

This roadmap summarises the planned direction of GTA RichP. Release scope may be refined as development and testing progress.

## v0.5.x — Stabilisation and interface consistency

- **v0.5.6:** Delivered updater improvements, including manual update checks, install confirmation and release-aware Beta availability.
- **v0.5.7:** Delivered repository and project cleanup, documentation refresh and improved Windows portable packaging.
- **v0.5.8:** Delivered the redesigned Home dashboard, Leonida banner, status cards, System Overview, custom artwork and updated application branding.
- **v0.5.9:** Delivered the Settings workspace and General preferences; introduced the Beta Appearance page with persistent Light Mode; retained Telemetry and Map as disabled foundations; improved theme consistency, input-field readability, Patch Notes contrast, Settings navigation and dashboard icon presentation. The system-tray minimise control remains a placeholder.

## v0.6.x — Beta telemetry and live Rich Presence integration

The v0.6.x development phase will take place on the Beta channel (`develop`). It will bring the live GTA VI telemetry / Rich Presence work currently being explored in the separate Alpha channel into Beta for integration, testing and validation. Alpha remains a separate public experimental channel; work is not automatically promoted from Alpha to Beta or from Beta to Stable. Stable promotion requires successful validation and explicit approval.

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
