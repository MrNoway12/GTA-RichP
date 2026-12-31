# GTA RP by Sam v0.5.0-beta.3

**Beta prerelease — Custom Presence interface foundations**

Beta.3 introduces the first visible foundations for Custom Rich Presence while retaining the reliability improvements integrated from Stable v0.4.7 in Beta.2.

## What's new

- Added a dedicated Custom Presence page to the application navigation.
- Added visual placeholders for custom Details and State text.
- Added placeholder sections for Large Image and Small Image configuration.
- Added a Profiles section and a Create Profile placeholder.
- Added a Live Preview section to establish the future editing workflow.
- Refreshed vertical and horizontal scrollbars with slimmer styling and hover/active states.

## Important: preview UI only

The Custom Presence controls in Beta.3 are visual placeholders and are not yet connected to Discord Rich Presence configuration. Editing text, managing images, creating or switching profiles, saving/loading configurations and live preview updates remain planned for subsequent Beta work, beginning with Beta.4.

## Included from Beta.2

- Stable v0.4.7 backend response handling and JSON validation improvements.
- Correct Stable/Beta release-history filtering and manual release channel validation.
- Beta-to-Stable downgrade support.
- Stronger settings preservation during updates and downgrades.
- Updater package icon validation and regression coverage.

## Beta channel

- Version: `0.5.0-beta.3`
- Git tag: `v0.5.0-beta.3`
- Intended for users who select the Beta update channel.
- Stable v0.4.7 remains unchanged on the Stable channel.

## Testing

The Beta.3 UI foundation changes passed Windows CI before being merged into `develop`. The versioned Beta.3 release-preparation changes require their own clean Windows CI build before publication.
