# Alpha Telemetry Research — v0.5.5

**Status:** Preliminary research only. No game plugin or live telemetry is implemented in v0.5.5.

## Objective

Identify a maintainable way for a small game-side component to read a limited set of GTA VI Story Mode state and send it to the existing GTA RichP Windows companion app. The game-side component must remain separate from the companion app, be removable without affecting GTA RichP, and expose read-only telemetry only.

## Candidate SDKs and loaders

### 1. VODKA-compatible modsdk — strongest first proof-of-concept candidate

The published documentation for the community modsdk project explicitly lists VODKA as a supported host. Under VODKA, its loader and mods are installed in the mods folder beside vodka.exe; the docs describe a C ABI, C/C++ SDK, per-script-tick callbacks, native calls, unload callbacks and a versioned API. The documented host identity is vodka.

Useful characteristics:
- Directly matches the existing VODKA launch environment, avoiding a mandatory switch to another launcher.
- Exposes game natives and a C++ game layer for player, entity and vehicle-related operations.
- Native calls must run on the game's script thread. Tick callbacks run once per script tick and must remain short.
- The loader documents crash handling, mod logs and unload behaviour.
- The project warns that some native names and argument lists are still community-derived or uncertain. Each required native must be verified for the exact game build before use.

**Assessment:** Best initial candidate for a controlled local proof of concept because it explicitly supports VODKA. Before adoption, verify the exact installed VODKA/loader version, game build compatibility, and the specific read-only natives required for player position, heading, current vehicle and activity state.

Sources:
- Getting started and VODKA installation layout: https://git.gtahub.st/jack/Keywright/wiki/Getting-Started
- Loader lifecycle, API versioning and thread rules: https://git.gtahub.st/jack/Keywright/wiki/Loading-Unloading-and-Threads
- Native calls and script-thread requirements: https://git.gtahub.st/jack/Keywright/wiki/Natives-and-Scripts
- SDK overview and known limitations: https://git.gtahub.st/jack/Keywright/wiki/Home

### 2. Menyoo DX12 Plugin SDK — useful alternative, but host-dependent

Menyoo DX12 documents a native 64-bit Windows plugin SDK with an append-only C ABI and a safe Rust wrapper. Plugins are installed in menyooStuff/plugins/ and can be hot-reloaded. Its v5 API exposes trainer feature state and capability discovery; the documentation lists live toggles and numeric trainer values.

Limitations for GTA RichP:
- This is a plugin API for the Menyoo DX12 host, not a generic GTA VI telemetry API.
- The documented v5 state queries are primarily trainer features and numeric trainer settings; they do not establish that the exact player/vehicle/location telemetry needed by GTA RichP is exposed.
- Adopting it would make Menyoo DX12 a runtime dependency unless a separate adapter or host-neutral bridge were built.

**Assessment:** Keep as a secondary candidate if Menyoo DX12 is already part of the user's chosen game environment. Do not make it the permanent architecture foundation until the required read-only state can be demonstrated.

Sources:
- Menyoo DX12 Plugin SDK reference: https://github.com/joeplenty/menyoo-dx12/blob/main/docs/PLUGIN_SDK.md
- Menyoo DX12 repository and feature overview: https://github.com/joeplenty/menyoo-dx12

### 3. Standalone GTA VI Mod SDK — promising telemetry proof, but experimental

The public gta6-mod-sdk project documents a stable C ABI and an in-process runtime. Its README describes an experimental research status, a runtime loaded under the DexNom/VIctory host, and initial read-only in-game tests that read the player's handle, coordinates, heading and health. It also states that the bindings are tied to one specific executable build and that several write/gameplay features have not been tested in-game.

Limitations:
- The documented host is Darner/VIctory; VODKA compatibility is not established by the README.
- The SDK is explicitly experimental and build-specific.
- It is a useful reference for the telemetry surface, but should not be adopted until host compatibility and the current game build are confirmed.

**Assessment:** Track as a useful research reference and possible alternative host path, not the first implementation choice.

Source:
- GTA 6 Mod SDK README: https://github.com/KillianG/gta6-mod-sdk

## Recommended architecture

    GTA VI Story Mode
        |
        v
    VODKA-compatible game-side mod
        |  Read-only, build-validated state
        v
    Versioned local IPC contract
        |  Named pipe preferred; loopback TCP is an acceptable prototype
        v
    GTA RichP Rust backend
        |  Validate schema, freshness, ranges and process/session identity
        v
    Discord Rich Presence

The game-side mod should:
- Read only the small set of state required by RichP.
- Perform native calls only on the game's documented script thread.
- Copy values into a small snapshot and return quickly; never block a game tick on IPC or disk/network work.
- Send snapshots asynchronously to the companion app.
- Include protocol version, game build, sequence number, timestamp and telemetry availability.
- Stop sending when the player/session is unavailable and support clean unload.
- Avoid gameplay writes, trainer actions, memory patches outside the chosen SDK's supported read-only interface, or multiplayer interaction.

The Rust backend should:
- Treat all incoming telemetry as untrusted input.
- Reject unknown protocol versions, stale snapshots, invalid coordinates and impossible state transitions.
- Keep the existing default Discord presence when the mod is absent, disconnected, outdated or fails.
- Log connection state and actionable errors without flooding the Logs page.
- Keep telemetry optional and isolated from Stable until Alpha testing proves it reliable.

## Proof-of-concept acceptance criteria

Before choosing or integrating an SDK, test on the user's actual Windows PC and actual game build:

1. Confirm the loader is present and reports the expected host and game build.
2. Load and unload a minimal plugin without changing normal game behaviour.
3. Read player position and heading using verified, read-only calls.
4. Detect on-foot versus in-vehicle state; identify vehicle information only if its source is verified.
5. Handle menus, loading screens, death/respawn, pause, session exit and game shutdown without stale presence.
6. Demonstrate that a plugin crash or missing loader leaves GTA RichP and Discord's default presence usable.
7. Confirm no game files are bundled with GTA RichP and no multiplayer functionality is touched.

## Decision for v0.5.5

Do not select a permanent SDK dependency or implement live telemetry in this release. Use the VODKA-compatible modsdk as the first candidate for a minimal read-only proof of concept in the later Alpha work. Keep Menyoo DX12 as an optional host-specific alternative and the standalone GTA 6 Mod SDK as a research reference. The final choice depends on verification against the exact local game build and installed VODKA version.
