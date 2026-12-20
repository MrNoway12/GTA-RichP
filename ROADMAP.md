# GTA RP by Sam — Development Roadmap

This document records the current planned direction for upcoming versions. It is a plan, not a promise that every item will ship in the exact version listed; scope may change as features are implemented and tested.

## v0.4.3 — GUI Polish

Focus: refine the existing Qt interface without introducing major new features.

- Clean up the dashboard and reduce visual clutter.
- Improve spacing, alignment and typography.
- Refine buttons, cards and navigation.
- Fix layout and text-fitting issues across all seven supported languages.
- Improve window resizing and responsive layouts.
- Resolve remaining GUI bugs and usability rough edges.

**Goal:** make the existing application feel consistent and finished.

## v0.4.4 — Maintenance Fixes

Focus: resolve reliability issues in the existing updater and Windows startup integration, and keep the in-app release history accurate.

- Do not offer an update when the installed version is already the latest stable release.
- Fix **Start with Windows** by managing the current-user startup registry entry directly, avoiding the background-service timeout.
- Restore the complete v0.4.3 GUI polish notes in the in-app Patch Notes, while retaining the v0.4.3-hotfix1 notes.

**Goal:** make the core v0.4.x application reliable before adding new functionality.

## v0.4.5 — Update Channel Selector

Focus: give users control over which releases the built-in updater follows.

Add a compact **Update Channel** selector at the bottom of the left sidebar, above the application version label.

Planned channels:

- **Stable** — latest official release; selected by default.
- **Beta** — opt-in preview builds, visibly labelled as testing versions.
- **Older versions** — browse previous releases, with version number and release date, and choose one to install.

Expected behaviour and safeguards:

- The selected channel determines which releases are offered by update checks.
- Beta builds must be clearly distinguished from stable releases.
- Changing versions should preserve user settings.
- Check compatibility before installing an older version.
- Never silently downgrade the application.
- Retain rollback protection and provide a safe recovery path if an installation fails.

## v0.5.0 — Custom Rich Presence

Focus: let users customise the Discord activity rather than only enabling or pausing the existing presence.

Planned features:

- Custom status text, details and state.
- Custom large and small presence images, where supported by Discord.
- Multiple saved presence profiles.
- Switch between profiles without manually editing settings.
- Live preview of the Rich Presence inside the application.
- Save, load and reset configuration.

## Product boundaries

The current application detects the VODKA process and reports its presence through Discord Rich Presence. It does not currently read GTA VI game telemetry, missions, player location or in-game activity. Any future game-state features require a reliable and permitted data source; the roadmap does not assume those capabilities exist.
