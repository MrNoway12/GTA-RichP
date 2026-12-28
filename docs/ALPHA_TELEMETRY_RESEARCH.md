# Alpha Telemetry Research — v0.5.5

**Status (2026-12-28):** This file is the historical SDK/native research record. The selected Alpha.2 implementation is now a bundled ViceHook 0.36.0 runtime plus a RichP-owned in-process telemetry plugin, automatically managed by the RichP backend. See `docs/ALPHA_2_TELEMETRY_HANDOFF.md`, Section 23, for the current architecture and live-test gates. Tequila compatibility still requires user-session validation.

## Objective

Research a maintainable, read-only way to obtain verified GTA VI Story Mode telemetry without requiring the user to install or operate a separate companion application. The selected approach bundles the game-side integration inside GTA RichP and manages its deployment automatically. The native/SDK investigations below remain useful historical evidence, but their earlier proposed external-reader and alternative-host recommendations are superseded by the ViceHook integration.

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

## SDK candidate update: Keywright

The VODKA-compatible `modsdk` candidate has since been renamed **Keywright** (the rename applies from Keywright 1.8; mods and CMake projects built against the earlier name are intended to remain compatible). The latest documented release found during this research is `v1.8.0-alpha.1` (loader API 1.8). Its current documentation lists VODKA as a supported layer and says its in-game tests run under VODKA. The loader itself has been exercised in-game, but many newer game-layer wrappers remain experimental or untested; each header's status must be checked before use. The documented target game build is GTA VI 1.0.2.1, executable build identifier `1794606036`. The loader uses a versioned C ABI with C++ helpers; native calls must remain on the game's script thread, and tick callbacks must be short. A mod must be built against the SDK and should pin its supported game build in `mod.toml`.

Tequila 0.7.2's `game_state.rs` explicitly documents its process-memory offsets for retail build 1.0.2.1 and validates the mapped image identity before reading. Its region matcher is a reusable idea (rectangles/polygons with optional altitude limits and smallest-enclosing-region selection), but its memory offsets are not a safe SDK contract and must not be copied into the Keywright plugin.

For the first game-side component, use Keywright's read-only game-layer accessors for player/vehicle/mission state rather than copying Tequila's process-memory offsets. Tequila 0.7.2 remains a reference for the desired snapshot shape and its configurable rectangle/polygon region matching, not an implementation to transplant. Before building or packaging the plugin, confirm the user's installed GTA VI build and VODKA/Keywright versions; do not silently assume that the documented build matches the local installation.

## Alpha.2 local telemetry protocol

The Alpha.2 Rust backend now opens a separate loopback-only TCP listener at `127.0.0.1:39143`. This is isolated from the existing Qt-to-backend command listener on port `39142`. The receiver accepts one UTF-8 JSON object terminated by a newline per connection, with a maximum message size of 16 KiB.

Protocol v1 payload:

```json
{
  "protocol_version": 1,
  "game_build": "verified-game-build-id",
  "sequence": 1,
  "timestamp_unix_ms": 1800000000000,
  "game_running": true,
  "player_available": true,
  "area": "Vice City",
  "in_vehicle": true,
  "vehicle": "Sports car",
  "mission_active": false,
  "mission": null
}
```

Required fields are `protocol_version`, `game_build`, `sequence`, `timestamp_unix_ms`, `game_running` and `player_available`. The remaining fields are optional and should be `null` when unavailable. The sender must increment `sequence` for every snapshot and refresh the timestamp for each message.

The receiver rejects unsupported protocol versions, missing/oversized build identifiers, zero sequence numbers, malformed JSON, incomplete/oversized messages and snapshots older than 15 seconds (with a five-second allowance for clock skew into the future). Only loopback connections are accepted. The receiver never makes native game calls and does not block the game's script thread; those responsibilities belong to the separate game-side component.

Automatic activity is opt-in and Custom Presence retains priority while enabled. When Custom Presence is disabled and fresh telemetry is available, the backend composes Discord State from the enabled Map Area, Vehicle Activity and Mission Status options. If the receiver has no fresh snapshot, the existing default GTA RichP activity is used instead. The original Discord IPC worker, game detection, pause/resume and Custom Presence settings remain separate.

**Current limitation:** Alpha.2 contains the companion-app UI, settings persistence, telemetry receiver and activity composition. It does not yet ship a VODKA/modsdk game plugin. The UI therefore reports that it is waiting for the game-side telemetry component until a compatible sender is installed and running. Do not describe this receiver foundation as completed live game integration.


## Tequila 0.7.2 investigation — user's confirmed runtime

The user's installed environment is Tequila 0.7.2, running GTA VI retail build 1.0.2.1 with executable build identifier `b99f876b`. This supersedes the earlier assumption that the user's runtime was VODKA. The earlier Keywright/VODKA recommendation is not the active implementation path for this setup.

### What the Tequila source actually provides

Inspection of the supplied Tequila 0.7.2 source confirms that Tequila has its own internal read-only game-state reader in `launcher/src-tauri/src/game_state.rs` and an internal Discord RPC worker in `launcher/src-tauri/src/discord_rpc.rs`.

The reader:
- Identifies the running game process and checks for the mapped `larp-image-b99f876b*.dll` image before using build-specific offsets.
- Uses Windows process-query and read-only memory access; the source does not write to game memory.
- Derives screen state, pause/menu state, mission flag, travel mode and camera/world coordinates.
- Optionally maps coordinates to user-configured regions using `discord-regions.json`.

The RPC worker calls the reader internally and sends activity to Discord through Discord's local IPC named pipe. The inspected source and `docs/discord-rpc.md` do not define a telemetry export endpoint, named pipe, socket, file feed or public API for other applications. Tequila's Tauri status event is an internal launcher UI event, not an external telemetry contract. Therefore RichP cannot currently subscribe to Tequila's game-state snapshots through a supported external interface.

Tequila's `discord.enabled` configuration defaults to `true`. Its RPC worker independently publishes to Discord, so Tequila and RichP can compete to update the same user's Discord activity if both are enabled. Do not silently disable Tequila RPC or modify the user's Tequila installation. During a future live test, make the ownership choice explicit and reversible.

### Licensing and implementation boundary

The supplied Tequila source identifies itself as GPL-3.0-or-later. The RichP repository currently has no declared GitHub licence. Do not copy or adapt Tequila's `game_state.rs`, its implementation structure, or its code into RichP unless the licensing position has first been resolved.

The fact that Tequila documents build-specific offsets does not by itself establish that copying its code is permissible, nor does matching the user's build identifier prove that an independently written reader is correct. The offsets and their semantics need independent technical validation, and any implementation needs a deliberate licence review. No Tequila code has been copied into RichP.

### Decision and next gate

For this Tequila-based setup, the old Keywright/VODKA plugin recommendation is not a suitable default. The Alpha.2 loopback receiver remains the intended RichP-facing interface, but no live sender should be implemented from unverified assumptions.

Proceed only after one of these paths is established:
1. Tequila maintainers provide or approve a supported telemetry export interface; or
2. RichP's licence and an independently validated, read-only build-specific reader design are reviewed before implementation.

Until then, retain the Alpha.2 receiver as an inactive integration boundary, report telemetry as unavailable when no sender is connected, and preserve the existing default/Custom Presence behaviour. Do not claim live telemetry integration, ship a game-memory reader, or publish a new Alpha build on the basis of source inspection alone.

### Verification notes

- User-confirmed game build: GTA VI 1.0.2.1, executable identifier `b99f876b`.
- User-provided Tequila source archive: `tequila-0.7.2.zip`.
- User-provided Tequila distribution archive: `tequila-win64.zip`.
- Tequila source file inspected: `launcher/src-tauri/src/game_state.rs`.
- Tequila RPC source inspected: `launcher/src-tauri/src/discord_rpc.rs`.
- Tequila maintainer documentation inspected: `docs/discord-rpc.md`.


### Verified Tequila RPC ownership control

The supplied Tequila 0.7.2 source confirms that the Discord RPC switch is exposed in **Settings → Game & Paths → Discord Rich Presence → Enable Discord Rich Presence**. The backing configuration is `discord.enabled`; its default is `true`. When false, the RPC worker clears its own Discord activity, closes its Discord IPC client, and waits without sampling game state. This is a user-controlled, reversible setting. RichP must not change it automatically.

The Tequila settings UI and RPC worker are internal to the launcher. The source does not expose the sampled `GameSnapshot` through a documented external IPC or API. The only observed Discord IPC connection is Tequila's own client connection to Discord; that is not a telemetry channel that RichP can subscribe to.

### RichP licensing status

The GitHub repository metadata reports no declared licence, and the `alpha` tree contains no root `LICENSE` file. Until the project owner selects and publishes a licence, the permitted reuse terms for RichP itself are unclear. This is a project governance gap, not permission to incorporate GPL code. Do not copy or adapt Tequila implementation code. Before any distribution containing code derived from another project, document the applicable licence compatibility and attribution obligations.

### Engineering decision — no speculative memory reader

The available evidence establishes that a read-only process-memory reader is technically possible in principle on the user's exact build, because Tequila has implemented one. It does not independently validate the reader's offsets, data structures, or semantics for RichP. The Tequila source is GPL-3.0-or-later, and the RichP repository has no declared licence. Therefore, a new memory reader based on reverse-engineering the same implementation is not approved for implementation or release at this stage.

The next acceptable path is to obtain a documented telemetry interface from Tequila or an explicit reuse/licensing agreement, or to complete an independent technical and legal review before implementing a separately derived reader. Until one of those gates is met, keep the Alpha.2 receiver isolated and do not claim live telemetry support.


## Independent SDK survey — 2026-12-27

A fresh survey found two more public GTA VI telemetry/modding examples. Neither is currently a drop-in solution for the user's Tequila 0.7.2 installation.

### VISE telemetry HUD example

The public `VISE-linux` repository includes a C++20 telemetry HUD example for GTA VI 1.0.2.1. It demonstrates player/entity/vehicle/world wrappers, heading conversion, player-character identification, and coordinate-to-region classification. Its plugin is explicitly built against the VISE SDK and its lifecycle callbacks; therefore it requires the VISE host/SDK and does not provide a host-neutral telemetry feed. It conflicts with the user's stated preference not to add a VISE dependency.

Reference: https://github.com/MiguVT/VISE-linux/tree/main/examples/cpp-telemetry-hud

### Standalone GTA VI Modding SDK

The public `gta6-modding-sdk` project documents a C ABI, generated native bindings and an in-process runtime. Its README reports read-only in-game tests under the DexNom/VIctory host, including reading player handle, coordinates, heading and health. It also explicitly says several features remain untested in-game and its runtime host path is DexNom/VIctory. The inspected runtime documentation describes a GTA VI 1.0.2.1 executable image and build-specific identity checks, but does not establish compatibility with Tequila's `larp-image-b99f876b` runtime or expose a Tequila plugin contract.

Reference: https://github.com/liam-mcelhaney122/gta6-modding-sdk

### Updated decision matrix

| Route | Tequila 0.7.2 compatible without extra host? | External telemetry to RichP? | Decision |
|---|---:|---:|---|
| Tequila internal reader | Yes, internal only | No documented export | Ask maintainers for an export/API |
| VISE SDK HUD/plugin | Not established; requires VISE | Only through a VISE plugin we would have to build | Reject as default because it adds VISE |
| DexNom/VIctory SDK runtime | Not established for Tequila | Plugin ABI exists under its own host | Research only; not a Tequila drop-in |
| RichP independent process reader | Potentially, subject to binary/build verification | Yes, via existing Alpha.2 loopback receiver | Blocked pending independent RE and licence decision |

### Build identity warning

The string `1.0.2.1` alone is not a sufficient compatibility key. The user's Tequila source checks for the mapped `larp-image-b99f876b` image. Other public SDK projects describe their own executable dumps, image identities, host-patched images and loader environments. Do not equate these builds or reuse their offsets/ABI assumptions merely because the marketing version matches.

### Immediate engineering gate

The research has not yet established a supported Tequila telemetry export or a host-independent, validated SDK. RichP's repo currently has no declared licence. The implementation therefore remains blocked from adding a game-memory reader or third-party SDK-derived code. The next concrete step is to resolve RichP's intended licence and request a supported telemetry-export path from Tequila; in parallel, preserve the current receiver and add tests around protocol validation independently of the game reader. No VISE, Keywright, injector, or extra game-side runtime should be made a requirement by default.


## Current engineering gate after licensing — 2026-12-27

The project licence is now MIT on the Alpha branch (root LICENSE file, Cargo package metadata and README). This resolves RichP's previously missing project-level licence declaration, but it does not grant permission to copy Tequila's GPL-3.0-or-later implementation. No Tequila code or offsets have been copied.

The immediate work is to harden and test the existing protocol boundary while the external sender path remains unresolved. Additional Rust tests now cover future-clock-skew rejection, blank and oversized build identifiers, zero sequence numbers, and unavailable game/player states. These tests validate the receiver's current generic protocol checks; they do not prove compatibility with the user's retail executable or authenticate a sender.

The active runtime remains Tequila 0.7.2 on GTA VI 1.0.2.1 (b99f876b). Keywright/VISE/DexNom research is historical comparison only and is not an approved dependency for this setup. The next integration step remains obtaining a documented Tequila telemetry export or maintainer-approved interface. If no such interface exists, a separately designed reader requires its own independent build-specific validation and legal review before code is written.

Do not ship a game-memory reader, bundle a loader, change Tequila settings, or claim live telemetry until the end-to-end sender has been demonstrated on the user's actual installation.

## Architecture decision — fully in-process RichP integration — 2026-12-27

The user has clarified that the integration must be built entirely into GTA RichP. No Tequila-side patch, Tequila modification, external plugin, separate executable, additional loader or manually installed component is part of the target design. Do not contact Tequila or its maintainers; the user is handling requests concerning Stable independently.

The previously discussed Tequila-side bridge was only a proposed approach. No working patch was created, compiled, or installed. Any earlier statement implying that a downloadable patch had been prepared was incorrect. The external bridge proposal is superseded and must not be treated as an implementation deliverable.

### Current implementation boundary

- Work remains on the GTA RichP `alpha` branch only.
- RichP must discover the supported GTA VI process itself and perform any future telemetry acquisition inside its own Rust backend.
- The existing loopback receiver on `127.0.0.1:39143` is only an Alpha.2 prototype boundary for an external sender. It is not the desired final architecture and must not be represented as live integration.
- The existing Discord IPC worker and Custom Presence priority/fallback behaviour must remain intact.
- No Tequila files, settings, installation, or Discord RPC configuration may be changed.
- No changes are authorised for Stable `main` or Beta `develop`.

### Build-specific validation gate

The user's confirmed target is GTA VI retail 1.0.2.1, executable image identifier `b99f876b`, running with Tequila 0.7.2. The build identifier is a compatibility constraint, not proof that any memory offsets or data structures are correct.

A built-in reader must not read arbitrary addresses or publish guessed values. Before live state can be enabled, the reader needs an independently validated build identity check, documented memory/module boundaries, safe read failure handling, and in-game validation for every exposed field. The desired initial data is limited to player availability, map area, on-foot/vehicle state and mission status. Unknown fields must remain unavailable rather than being fabricated.

The supplied Tequila source is GPL-3.0-or-later. RichP's Alpha branch is MIT. Do not copy or adapt Tequila implementation code into RichP. The source may inform high-level understanding of the desired state semantics, but it does not provide permission to reuse implementation code. Any independently developed reader must be reviewed for technical correctness and licensing provenance before distribution.

### Immediate engineering direction

Develop the in-process reader framework inside RichP, beginning with process discovery and strict build identity validation. Keep memory acquisition disabled until a separately validated method and field definitions are available. The UI must report an honest state such as “Game detected — telemetry reader not yet validated” rather than implying that telemetry is connected. Keep the existing default and Custom Presence paths working.

No live telemetry, vehicle identification, mission details, or location accuracy should be claimed until demonstrated against the user's actual game build. No new Alpha release or tag should be created before the integrated implementation is built and tested.



## Exact-build native trace — player-ped and vehicle query paths — 2026-12-28

The supplied `game_scarlett_master.exe` and `larp-image-b99f876b74d4a77f.dll` were compared by PE section. Their AMD64/PE32+ headers, COFF timestamp (`0x6AF783D4`), image size (`0x0B06D000`), complete `.text` section and `.pdata` section match. The `.data` and `.rdata` sections differ, so static global values must not be assumed interchangeable. The executable's code disassembly is therefore a valid code reference for the supplied DLL, but not a source of interchangeable runtime global state.

### Player-ped native: useful path, identity still incomplete

The catalogued `PLAYER::GET_PLAYER_PED` wrapper at VA `0x1445013E0` (RVA `0x045013E0`, native hash `0x2DFE46C8D8A0DAA1`) reads its player-index argument byte and calls `0x1404B02E0`, which writes a 16-byte result to the wrapper's output buffer.

The helper `0x1404B02E0`:
- clears the 16-byte output first;
- for player index `0xFF`, loads the global pointer at `0x14AB56E38`;
- otherwise calls `0x1404B0330`, which returns that same global pointer only for index zero and null for other indices;
- when a record is available, tail-calls `0x1402A6520` with mode `2` and the output buffer.

`0x1402A6520` builds a 16-byte handle-like result from a resolved object and a second 64-bit value. Mode 2 skips its mode-1 checks, but the object/handle resolver at `0x14512AEA0` is still involved. This establishes a concrete player-index-to-handle production path. It does **not yet establish** that the 16-byte result has the exact same representation and lifetime contract as the entity-handle argument consumed by `ENTITY::GET_ENTITY_COORDS`, nor does it prove which player index is the local player for this runtime. Do not read the global pointer directly or publish coordinates from this path yet.

The earlier interpretation of `0x1404B0330` as a confirmed local-player getter is withdrawn. It is only a small index-zero global-record selector called by the player-ped helper; its structure and local-player semantics remain unproven.

### Current-player identity natives

- `PLAYER::PLAYER_ID` wrapper at `0x1422D3120` calls `0x1418343E0` and writes the returned value.
- `PLAYER::_GET_CURRENT_PLAYER_ID` wrapper at `0x1444FEFD0` calls `0x1420F4E60`.
- `PLAYER::GET_PLAYER_INDEX` wrapper at `0x144501320` writes zero directly.

These are separate paths and must not be conflated. The next step is to trace `0x1418343E0` and `0x1420F4E60` to determine which value is the player index accepted by `GET_PLAYER_PED`, and to verify the handle representation before connecting it to the coordinate native.

### Vehicle occupancy native

The catalogued `PED::IS_PED_IN_ANY_VEHICLE` wrapper at `0x144BF5E90` (RVA `0x04BF5E90`, hash `0xE2DA35F466854298`) resolves its entity-handle argument through `0x14526E340`, then calls `0x140B435F0` with the resolved entity and three boolean options.

The helper chain checks the resolved entity and pedestrian type, reads the entity's packed handle at `+0x9C), and calls the CPedECS lookup at `0x144DD7510`. That lookup resolves component ID `0x47` through `0x144DD7540`, checks a component flag, and follows a component pointer at `+0x898`. The remaining helper path tests a further entity/vehicle relationship; the native's boolean result is written by the wrapper.

This corroborates that the game's own vehicle-occupancy query depends on a valid entity handle and CPedECS lookup. It does not yet expose a safe direct memory field for RichP, and the native's argument flags and remaining relationship checks still need exact interpretation. The preferred future route is to reproduce neither the game's internal component layout nor speculative offsets in RichP, but to validate a safe, supported read path for the entity state first.

### Current status and implementation gate

- Player-ped wrapper and its helper path are now traced to the 16-byte result producer.
- Coordinate getter remains independently traced for entity handles.
- The conversion between those two handle contracts and the local-player index is not yet proven.
- Vehicle occupancy's native/helper path is identified, but no direct vehicle field is approved.
- No map-area source has been established.
- No game-memory read or gameplay field has been added to RichP by this research step.

Continue static tracing on the exact supplied executable. Keep the Alpha.2 receiver and Discord presence fallback unchanged. A test release can be prepared from Alpha.2 once the internal reader has at least one independently validated live field and the Windows CI/build path passes; do not relabel this work Alpha.3.



## Follow-up native trace — current-player ID and handle ABI comparison — 2026-12-28

Further disassembly was performed against the supplied `game_scarlett_master.exe` after confirming its code sections match the supplied Tequila-loaded DLL.

### `PLAYER::_GET_CURRENT_PLAYER_ID` path

The catalogued wrapper at VA `0x1444FEFD0` calls `0x140BF0840`, then reads a 32-bit value at offset `+0x4` from the returned pointer (or returns zero if the pointer is null).

`0x140BF0840` loads the global pointer at `0x14AB56E38` and tail-calls `0x1451CCAF0`.

The latter function walks a global player/slot-like table:
- Reads a count at manager offset `+0x148` and a table pointer at `+0x150`.
- Uses a record stride of `0x1710` and sub-record stride `0x170`.
- Checks a per-slot byte/flag and a record field against `0x1FFFF`.
- Returns a pointer into the selected record, or null when no matching record is found.
- The wrapper then reads the dword at returned pointer `+0x4`.

This is a stronger trace of the current-player-ID wrapper's data source, but the semantic identity of the returned dword has not yet been established by runtime observation or complete caller/data-flow proof. Treat it as a candidate player identifier, not a confirmed local-player index. It must not be used to select a player ped yet.

### `PLAYER::PLAYER_ID` path

The wrapper at VA `0x1422D3120` calls `0x1418343E0` and writes the returned 64-bit value to its output.

The called routine is not a simple scalar getter: it invokes `0x1418344A0`, performs a lookup using a fixed 64-bit key, and runs object/metadata helpers before returning an object pointer-like value. Therefore the earlier shorthand that this wrapper simply returns a numeric player ID is not supported by this disassembly. Do not equate it with `_GET_CURRENT_PLAYER_ID`.

### `PLAYER::GET_PLAYER_PED` versus `ENTITY::GET_ENTITY_COORDS` argument ABI

The native wrappers provide a useful structural comparison:

- `GET_PLAYER_PED` copies exactly 16 bytes from the result buffer returned by `0x1404B02E0` into its native output buffer.
- `GET_ENTITY_COORDS` copies exactly 16 bytes from its entity argument into a local handle structure, then passes that structure to `0x140350100`.

Both therefore operate on 16-byte handle-like values at their script/native boundary. This is encouraging, but not proof that the values have identical semantics, encoding, generation checks, or lifetime. The coordinate resolver still validates the handle and may reject it. A safe next step is to trace `0x1402A6520`'s exact output layout and compare it with the coordinate resolver's input handling before implementing any read.

### Revised status

- `_GET_CURRENT_PLAYER_ID`'s wrapper and global manager lookup path are now traced.
- `PLAYER_ID` is confirmed to be a distinct, more complex object/metadata path; it is not a simple integer getter based on current evidence.
- Player-ped output and entity-coordinate input are both 16 bytes, but handle compatibility remains unproven.
- No local-player index has yet been confirmed.
- No gameplay memory reads have been added to RichP.


## Follow-up native trace — player-ped handle producer and coordinate resolver — 2026-12-28

The supplied executable was disassembled at the player-ped result producer and the entity-coordinate handle resolver. This narrows the ABI question but does not yet prove that the player-ped result resolves as a live player entity.

### `0x1402A6520` result layout

The helper is reached from `0x1404B02E0` with the global player-record pointer in `RCX`, a 16-byte output buffer in `RDX`, and mode `R8D = 2`.

- It allocates a zeroed 16-byte temporary result at stack offset `[rsp+0x20]`.
- It calls `0x14512AEA0` with the player-record pointer, temporary output buffer, and mode 2.
- On the mode-2 path, `0x14512AEA0` calls `0x14026ADF0` and then copies two consecutive 64-bit values from the resolved result into the temporary 16-byte output.
- `0x1402A6520` writes those two 64-bit values to the caller's output as four 32-bit stores at offsets `0x0`, `0x4`, `0x8` and `0xC`.

Therefore the player-ped result is structurally a pair of 64-bit words (16 bytes), not a single pointer. The resolver can produce a zeroed pair when its object lookup fails. The precise semantic meaning of each word is not established by this trace.

### `ENTITY::GET_ENTITY_COORDS` input path

The coordinate helper `0x140350100` reads two consecutive 64-bit words from its input pointer into a local 16-byte structure. It checks the first word for zero and, when nonzero, passes the complete structure to `0x140350170`.

`0x140350170` calls `0x1404372D0` with a pointer to that structure. The resolver:
- Rejects an input whose first 64-bit word is zero.
- Performs runtime handle/slot resolution, including a lookup through `0x1455AA800` and `0x14555B390`.
- Uses a packed value from the resolved descriptor to select a table entry and returns the resolved object pointer, or null on failure.

After resolution, `0x140350170` validates the resolved object through its vtable method at `[vtable+0x8]` with constant `0xB1389614` before allowing the coordinate path to continue.

### What this proves — and what it does not

- Both sides use a 16-byte structure containing two 64-bit words.
- The coordinate resolver consumes both words as a handle-like structure and performs validation before returning an entity object.
- The player-ped producer emits the same *size and word shape*.
- This is a stronger ABI match than the earlier boundary-only observation, but it is not proof that the two structures share the same encoding or entity domain. The producer's object resolution path (`0x14512AEA0` / `0x14026ADF0`) and the coordinate resolver's slot resolution path (`0x1404372D0`) have not yet been shown to encode/decode the same handle contract.
- The source player record is still selected through the index-zero branch in `0x1404B0330`; local-player semantics remain unproven.

**Decision:** do not wire this into `ReadProcessMemory` or implement coordinate sampling yet. The next static step is to resolve the two output words from `0x14026ADF0` back to the coordinate resolver's packed slot/generation fields and prove the same entity domain. In parallel, establish the semantic identity of the selected player record. If static evidence cannot establish this safely, defer the first field to an explicitly supported game API rather than guessing.

No gameplay read, code change to the reader, or live telemetry claim is made by this trace.


## Follow-up native trace — internal player-ped handle construction — 2026-12-28

The mode-2 player-ped path was traced one level deeper. This identifies how the 16-byte result is selected, but it still does not establish that it is accepted by the coordinate resolver.

### `0x14026ADF0` path called by `0x14512AEA0`

For the `GET_PLAYER_PED` mode-2 call, `0x14512AEA0` passes the player-record pointer to `0x14026ADF0` with `EDX = 1`. The helper:

1. Calls `0x144E3BFA0`, which simply returns the input object pointer plus `0x10`.
2. Passes that address to `0x144E8F430` with a build-global selector value. The latter checks a bitset and walks a linked list of candidate objects, calling each candidate's vtable method at `+0x8` until its returned identifier matches the selector. It returns the matching candidate object or null.
3. If a candidate exists, examines its qword at `+0x8`. Depending on whether that field is populated, the helper returns either the pointer stored there or the address of that field. If the field is absent, it invokes `0x142222EA0` to attempt the fallback/initialization path before choosing the return address.
4. If no candidate object is found, it returns null.

The caller `0x14512AEA0` copies 16 bytes from the returned address into its output buffer. A null result produces a zeroed 16-byte output. `0x1402A6520` then copies the two qwords to the native output.

### Coordinate-side handle lookup comparison

The coordinate resolver `0x1404372D0` passes the supplied two-qword structure to `0x1455AA800` and `0x14555B390`. Both routines apply a nontrivial transform to the two qwords before indexing a global slot table. The resolver then reads a descriptor from that table and validates the resulting object.

This confirms the coordinate side interprets both qwords as an opaque lookup key rather than as a raw process pointer. It does **not** show that the player-ped producer's two qwords are the same key: the producer selects/copies a 16-byte record from a candidate object, while the coordinate side hashes/transforms the pair to resolve a slot. No matching encode/decode transform has yet been identified between those paths.

**Current conclusion:** the 16-byte shape match is not sufficient. The next task is to determine the semantic contents of the candidate object's `+0x8` field / fallback output and compare those exact values with the coordinate resolver's key-generation path. Do not treat either qword as a pointer, player index, slot or generation value without proof. No gameplay reader change is justified yet.


## Follow-up native trace — shared entity-handle registry contract — 2026-12-28

A key part of the player-ped/coordinate handle comparison is now established: both paths use the same global entity-handle registry and the same two-qword key hashing/lookup functions.

### Shared lookup and registration functions

The 16-byte key lookup function `0x1455AA800` reads both qwords from its input (`[rcx]` and `[rcx+8]`) and mixes them to select a registry bucket. It returns `0xFFFFFFFF` when the registry has no matching entry; otherwise it returns a registry lookup result.

The companion function `0x14555B390` accepts the same 16-byte pair, applies the corresponding two-word hash, and produces the bucket/slot descriptor used by the registry table. The coordinate resolver subsequently uses that descriptor to find the stored object pointer.

### Player-ped path

When `0x14026ADF0` finds the candidate object associated with the player record, it selects the candidate's 16-byte field beginning at `candidate + 0x8` (or its stored value, depending on whether the field has already been populated). The result is copied as two qwords by `0x14512AEA0` into the `GET_PLAYER_PED` output.

If the field has not yet been registered, the fallback `0x142222EA0` calls the same `0x1455AA800` lookup on the candidate field. When the registry reports no entry, it calls `0x14555B390` to obtain the registry descriptor and registers the candidate object pointer in the same global table. This is the game's handle-registration path, not an arbitrary pair of values.

### Coordinate path

The entity resolver `0x1404372D0` calls `0x1455AA800` on the supplied 16-byte entity handle. If the registry reports no entry, resolution fails. Otherwise it calls `0x14555B390` with the same pair, uses the returned descriptor to select the corresponding table entry, and retrieves the registered object pointer. It then validates the object's type through the vtable method already documented above.

### Conclusion

This establishes that the player-ped result and coordinate input share the same 16-byte key format and global registry contract: both are registered/looked up using the same two-qword hash and slot-descriptor routines. The previous uncertainty about whether they merely had the same size is resolved at the static-code level.

It still does not establish that the index-zero player record selected by `0x1404B0330` is the correct local player for every runtime mode, nor does it provide a safe external-memory traversal from the module global to a live player handle. The next task is to trace the global player-record selection and candidate-object lifetime/ownership, then establish a bounded read path for one field (preferably coordinates) without invoking game code or trusting stale handles. Do not treat the handle as a raw pointer.

No gameplay read has yet been implemented in RichP and no live telemetry has been demonstrated.


## Follow-up trace — current-player slot selector and record validation — 2026-12-28

The current-player-ID helper chain was rechecked directly in the supplied 1.0.2.1 executable. This clarifies what the table walk validates and what it returns.

### Wrapper and selector

- `PLAYER::_GET_CURRENT_PLAYER_ID` wrapper at `0x1444FEFD0` calls `0x140BF0840`, then reads a 32-bit value at `returned_pointer + 4`; if the helper returns null, the wrapper returns zero.
- `0x140BF0840` loads global `0x14AB56E38` and tail-calls `0x1451CCAF0` with that pointer as its argument.
- `0x1451CCAF0` separately loads manager global `0x14A94B7A8`, reads a record count at `manager + 0x148` and a table pointer at `manager + 0x150`. It walks the table using 16-slot groups (`0x1710` group stride and `0x170` sub-record stride).

### Validation before returning a record field

For each candidate, the routine reads a 32-bit value at `candidate_record + 0x8`. The sentinel `0x1FFFF` is rejected. Otherwise it masks the lower 17 bits and consults a global slot/generation table; it checks the upper packed bits against the table's generation/descriptor bits and verifies that the resolved object pointer equals the original argument passed to `0x1451CCAF0`. Only when these checks pass does it return the address of `candidate_record + 0x8`.

This means the `+4` value read by the native wrapper is not a direct array index extracted from the manager. It is the second 32-bit half of a validated packed 64-bit record field. The selector routine finds a record whose resolved slot object matches the supplied global object pointer, then exposes that record field to the wrapper.

### Interpretation and remaining uncertainty

This is evidence of a live slot/handle validation mechanism and explains why the returned field is read at `+4`. It does **not** by itself prove the semantic name of that field (e.g. local player index), nor prove that `0x14AB56E38` always denotes the local player's record in every game mode. The table manager and packed slot field are still game-owned mutable structures; an external reader would need a stable snapshot strategy and validation against concurrent mutation before using them.

The index-zero `GET_PLAYER_PED` branch and this current-player selector are distinct paths. They must not be conflated. The next static target is the producer/owner of global `0x14AB56E38` and the manager at `0x14A94B7A8`, plus cross-references that establish their lifecycle and local-player semantics. Until that is established, no coordinate read should be wired into RichP.

No gameplay field is implemented or live-tested as a result of this trace.


## Follow-up trace — player-state consumer and slot-manager lifecycle — 2026-12-28

The new cross-reference pass located a useful player-state consumer and a set of manager maintenance routines. This gives stronger semantic context for the globals without overclaiming their exact runtime identity.

### Global player object consumer at `0x140BA2230`

The function beginning at `0x140BA2230` loads global `0x14AB56E38` into `RSI` and exits its main path if the pointer is null. It then:

- Reads a 32-bit field at `player_object + 0x9C` and passes it through the game's entity/component lookup helpers.
- Uses the resolved object and component data to build a compact state bitfield, including whether the component lookup succeeded.
- Reads additional fields at `+0xA0` and `+0xA4` and passes them through further state helpers.
- Reads a byte at `+0x30` and the same packed entity handle at `+0x9C` for a later validation/query path.

This is direct evidence that the global at `0x14AB56E38` is consumed as a structured player-like object by a game-state routine, and that its `+0x9C` field participates in pedestrian/entity state queries. It is not yet proof that this is the local player in all modes, nor does it validate a stable external read of that mutable object.

### Slot-manager maintenance routines

The manager global `0x14A94B7A8` is read by multiple routines in the `0x142851xxx` region as a structure with:

- count at `+0x148`;
- table pointer at `+0x150`;
- a record table arranged in groups of 16, with group stride `0x1710` and per-slot stride `0x170`.

The routine at `0x1428511C0` searches this table for a slot matching its input key, calls `0x142851410` to update/insert a record, and performs the packed-slot validation against the global slot/generation descriptor at `0x14ABB6918`. The helper at `0x142851410` searches the selected group, compares the record key, updates the record's linked metadata, and handles slot availability/compaction. The cleanup path at `0x142851000` iterates the 16-slot groups, releases per-record linked objects, clears each record's key and pointer, and resets manager count/table fields.

The manager therefore behaves like a mutable keyed slot registry with explicit record insertion/update and cleanup. This matches the table shape used by `0x1451CCAF0`; it is not a read-only player array. The cleanup and update routines mean records can be moved, invalidated, or reused while an external process samples them.

### Revised conclusion

We now have two useful pieces of evidence:

1. `0x14AB56E38` is consumed as a structured player-like object, including a packed entity handle at `+0x9C`.
2. `0x14A94B7A8` is a mutable slot-manager used by the current-player selector, with update and cleanup routines in the same executable.

This makes `player_object + 0x9C` a stronger candidate route to the player's ped handle than the earlier index-zero native wrapper. However, the global pointer's producer/owner and the runtime semantics of the player-like object still need confirmation. Do not read the field yet: a single unsynchronized `ReadProcessMemory` call could race with handle replacement or object teardown. The next step is to trace the writer/initializer of the global player pointer and find whether the game exposes a stable snapshot/version field around the `+0x9C` handle. Only then should RichP implement a retry-bounded read and resolve coordinates using validated entity transform data.

No gameplay read has been added; no live telemetry is claimed.


## Follow-up trace — entity handle registry validation and GameArea label (2026-12-28)

### Opaque 128-bit entity key and registry behavior

A direct disassembly comparison of `0x1455AA800` and `0x14555B390` confirms that the two qwords are both material to the entity key:

- `0x1455AA800` loads both qwords from the supplied 16-byte key, mixes them to choose a registry bucket, then compares the complete 16-byte key against candidate entries. A successful match returns a packed bucket/slot result; no match returns `0xFFFFFFFF`.
- `0x14555B390` loads both qwords and applies the matching hash/descriptor calculation used by the registry insertion and lookup paths.
- `0x142222EA0`, the fallback registration path used by `0x14026ADF0`, checks whether the candidate's key is already registered. If not, it computes the descriptor and stores the candidate object pointer in the same registry table. It also participates in the registry's shared synchronization/counter protocol.

This confirms the player-ped producer and entity-coordinate resolver use the same opaque 128-bit key registry. The second qword is not padding and cannot be dropped or replaced. The key is not a raw pointer. Registry entries are mutable and can be registered/removed/reused; the external process has no demonstrated way to acquire the game's registry lock or hold an entry alive while sampling. Double-reading the global pointer or key can detect some transitions but cannot prevent an object from being freed/reused after the second read. Therefore this is not yet a safe external coordinate-read contract.

### Active player selection remains partly unresolved

The `GET_PLAYER_PED` helper at `0x1404B02E0` clears its 16-byte output and selects the global `0x14AB56E38` for its special `0xFF` selector, or calls `0x1404B0330` for an ordinary player index. `0x1404B0330` returns the global only for index zero and null for nonzero indices. The separate current-player-ID wrapper walks a mutable manager table and validates a packed record key before returning a 32-bit subfield; the semantic name of that subfield remains unproven.

The global's setter/clear lifecycle and its use by player-state routines strongly establish that it is an active player-related object. The `0x141EBA830` object-comparison routine compares two such objects' packed entity handles and converted spatial vectors, then performs further state/transition work. Its caller `0x141EBAB20` passes a state byte from another object into the setter gate. This is consistent with active-object transition handling, but it does not identify which candidate is the local human player in every mode. `GET_PLAYER_PED` index zero and `_GET_CURRENT_PLAYER_ID` must not be conflated. Local-player semantics remain unproven for a standalone external reader.

### GameArea label is not a verified map-area source

The `GameArea` string's actual VA in the supplied executable is `0x146786034`. Its two code references are in the generic field/record handling routine around `0x143DAD580` and `0x143DAD5AF`. That routine passes the label and a 32-bit value sourced from a record field (`[rbx+0x30]`) into the generic field formatter at `0x1404E39D0`; another nearby branch passes a related key beginning at `0x146784E2C` to `0x145373EE0`, which forwards it to a generic formatting/record helper.

The string pool also contains `InvArea`, `hitArea`, and many unrelated UI/engine property names adjacent to `GameArea`. These references show a named field/property being formatted or serialized; they do not establish that the associated integer is the player's current world region or map area. The `GameArea` label must therefore be treated as a descriptor/property name, not a telemetry source. Do not wire `[record+0x30]` into `show_map_area`.

### Engineering decision

The three requested investigations are now complete enough to make a clear implementation decision:

1. The native handle is a two-qword opaque registry key, and both qwords are required; external sampling still lacks a safe lifetime/lock contract.
2. The global selects the index-zero player-ped record in one native path and is lifecycle-managed as a player-related object, but local-human-player semantics across modes are not proven.
3. The `GameArea` string path is generic field formatting, not a verified map-area source.

No guessed coordinate or map-area read should be added. Next research should target a supported native/API bridge that RichP can call without executing code inside the game, or identify a truly stable, game-owned snapshot protocol. Until then, preserve the current build-identity-only reader and existing telemetry fallback behavior.
