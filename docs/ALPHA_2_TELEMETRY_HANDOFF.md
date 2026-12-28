# GTA RichP Alpha.2 — Telemetry Development Handoff

**Purpose:** This document is the handoff/source-of-truth for continuing the Alpha.2 telemetry work in another ChatGPT conversation. Read this before making changes. It records the current implementation, research, verified findings, limitations, and next tasks.

**Last updated:** 2026-12-28 (bundled ViceHook integration and CI test package)  
**Repository:** `MrNoway12/GTA-RichP`  
**Active branch:** `alpha`  
**Cargo version:** `0.5.5-alpha.2`  
**User-facing build name:** `Alpha.2`

---

## 1. Non-negotiable project rules

- Work only on the existing `alpha` branch for this task.
- Do not modify Stable `main` or Beta `develop`.
- This work is still **Alpha.2**. Do not bump the Cargo version, create an Alpha.3 tag, rename the build, or publish a new release unless the user explicitly changes that decision.
- Keep Git branch usage minimal. Do not create a new branch for ordinary work.
- Do not make unrelated UI, updater, Discord, or launcher changes.
- Preserve the existing Discord IPC worker, Custom Presence priority, default presence fallback, game detection, pause/resume, and settings behavior.
- User requires a one-app experience: launch GTA RichP; no separate companion app, manual plugin installation, manual loader setup, or Tequila UI steps.
- The user explicitly selected Option A for the Alpha.2 test: bundle the official ViceHook runtime and RichP's own telemetry plugin inside the RichP package, then let the RichP backend deploy those two managed files automatically to Tequila's mods folder.
- Do not modify Tequila's executable, configuration, Discord RPC settings, game files, or any unrelated mods. Never overwrite an existing unknown/newer ViceHook, re-enable disabled files, or replace a conflicting RichP plugin.
- This is a bundled in-process dependency, not a second user-facing application. Keep all acquisition, installation, status and cleanup management inside RichP.
- Do not claim telemetry is live or accurate until it has been demonstrated in the user's actual game.
- Do not invent player, vehicle, mission, or map values. Unknown values must remain unavailable.
- The user prefers concise, direct progress and real implementation rather than plans or repetitive status messages.

## 2. Target environment

User-confirmed environment:

| Item | Value |
|---|---|
| Game | GTA VI retail |
| Game version | 1.0.2.1 |
| Executable/build identifier | `b99f876b` |
| Game-side runtime | Tequila 0.7.2 |
| Tequila installation shown | `G:\GTA VI\tequila` |
| RichP target | Bundled ViceHook in-process plugin, managed by the Rust backend |

Files supplied in this conversation and used for static research:

- `game_scarlett_master.exe`
- `larp-image-b99f876b74d4a77f.dll`
- `tequila-0.7.2.zip`
- `tequila-win64.zip`
- `GTA-RichP-Tequila-telemetry-bridge.patch` (research/prototype only; do not apply)
- Tequila installation screenshot

The user reported that the PC was powered off during some of this research. Static binary analysis can continue offline. Live validation will require the user to start GTA VI and RichP when ready.

## 3. Desired telemetry and architecture

Initial desired fields:

1. Player availability
2. Map area
3. On-foot versus in-vehicle state
4. Mission status

Vehicle name/type and detailed mission data are not required until their sources are verified. No field should be fabricated when unavailable.

### Selected Alpha.2 test architecture — bundled ViceHook

```
GTA RichP portable package
  ├─ gta-rp-backend.exe
  └─ game-integration/
       ├─ ViceHook.dll                 (official, pinned release)
       ├─ GtaRichPTelemetry.asi        (RichP-owned plugin)
       ├─ LICENSE
       └─ NOTICE.md
                  |
                  | RichP detects tequila.exe and deploys managed files
                  v
Tequila 0.7.2 / mods/
  ├─ ViceHook.dll
  └─ GtaRichPTelemetry.asi
                  |
                  | ViceHook script fiber; read-only game natives
                  v
        127.0.0.1:39143/UDP
                  |
                  v
GTA RichP Rust backend -> activity composer -> existing Discord IPC worker
```

RichP owns the integration lifecycle. The user does not install ViceHook, copy an ASI, configure a loader, or launch another app. The backend watches for `tequila.exe`, locates its executable directory, and deploys only the two integration files to its sibling `mods` folder. Tequila's executable and other files are not changed.

The package pins ViceHook 0.36.0 and verifies the official release archive and `ViceHook.dll` SHA-256 during CI. At runtime, RichP installs its bundled `ViceHook.dll` only when none exists. If an existing DLL does not match the pinned official build, RichP leaves it untouched and skips its plugin to avoid replacing another mod's loader or using an unverified API. Disabled files remain disabled. Existing RichP plugin files are never overwritten.

### Alpha.2 telemetry bridge protocol

- Receiver: `127.0.0.1:39143` over UDP; separate from the Qt-to-backend TCP command listener at `127.0.0.1:39142`.
- One UTF-8 JSON snapshot per datagram; maximum accepted size 16 KiB.
- Protocol version: 1.
- Required fields: `protocol_version`, `game_build`, `sequence`, `timestamp_unix_ms`, `game_running`, `player_available`.
- Optional fields: `area`, `in_vehicle`, `vehicle`, `mission_active`, `mission`.
- The receiver accepts loopback sources only and rejects malformed/oversized messages, unsupported protocol versions, invalid build identifiers, zero sequence, stale snapshots, and timestamps more than five seconds in the future.
- Snapshot maximum age: 15 seconds.
- The plugin publishes once per second and calls natives only from ViceHook's game script fiber.
- The bridge is a real in-process native-call path, but its values still require live validation in the user's Tequila/game session. CI compilation is not proof of correct runtime values.

Automatic activity remains opt-in and Custom Presence retains priority. When Custom Presence is disabled and fresh telemetry exists, the backend composes activity from the enabled Map Area, Vehicle Activity and Mission Status options. The first test plugin currently populates player availability and on-foot/in-vehicle state only; area and mission fields remain null. If telemetry is missing or stale, existing default GTA RichP presence is retained.

## 4. Current implementation state

### `game_reader.rs`

The module is integrated into the Rust backend and currently performs **process/module/build identity validation only**. It does not read gameplay structures or player state.

Current build identity constraints:

- Supported module family: `larp-image-b99f876b*.dll`
- PE machine: AMD64 (`0x8664`)
- PE format: PE32+ (`0x20B`)
- Verified PE COFF timestamp: `0x6AF783D4`
- Maximum accepted image size: 2 GiB
- Header read size: 4096 bytes

Safety checks implemented:

- Bounded process module enumeration.
- Read-only process access using `PROCESS_QUERY_INFORMATION | PROCESS_VM_READ`.
- PE DOS/NT signature, machine, optional-header, image-size and section-table validation.
- Section map validation, including overlap and bounds checks.
- Readable-section range checks; a future read must fit completely inside one readable mapped section.
- Checked image-relative range arithmetic and overflow handling.
- Windows loader module base and `SizeOfImage` cross-check.
- Re-read and compare headers to ensure they did not change during validation.
- PE debug-directory parsing and CodeView RSDS GUID/age extraction.
- Bounded `ReadProcessMemory` helper requiring exact byte count.

Relevant functions/types include:

- `BuildProbe`
- `is_supported_image_name`
- `parse_pe64_image_headers`
- `checked_image_range`
- `checked_readable_section_range`
- `checked_readable_image_range`
- `validate_image_section_map`
- `read_image_range` (Windows)
- `read_readable_image_range` (Windows)
- `inspect_process` (Windows)

The backend caches the process/build probe per PID and refreshes it periodically (15-second cache interval from the earlier throttling work). A successful probe means only that the expected image and PE metadata were validated. It does not mean telemetry is available.

The current status wording should remain honest: **“GTA VI build image and PE64 headers validated … gameplay fields are not implemented yet.”** If UI wording changes, it must not imply a live telemetry connection.

### Existing settings and behavior

- `automatic_activity_enabled` defaults to false.
- `show_map_area`, `show_vehicle_activity`, `show_mission_status` default to true.
- Custom Presence has priority over automatic activity.
- Default activity remains the fallback if telemetry is missing, invalid, or stale.
- Keep the existing Discord IPC worker unchanged.

## 5. Exact supplied binary comparison

The supplied `game_scarlett_master.exe` and `larp-image-b99f876b74d4a77f.dll` were compared by PE section.

Matching observations:

- Both are AMD64 / PE32+.
- Both have COFF timestamp `0x6AF783D4`.
- Both declare image size `0x0B06D000`.
- Complete `.text` sections match byte-for-byte (SHA-256 comparison).
- `.pdata` sections also match byte-for-byte.
- `.data` and `.rdata` differ.

Interpretation: the executable's code disassembly is a valid reference for the supplied DLL's matching code sections. Do not assume global values or data structures can be copied between the files because the data sections differ.

Known executable section map:

| Section | RVA | Virtual size | Raw offset | Raw size |
|---|---:|---:|---:|---:|
| `.text` | `0x1000` | `0x5F3F966` | `0x400` | `0x5F3FA00` |
| `.rdata` | `0x5F41000` | `0x8A0C0C` | `0x5F3FE00` | `0x8A0E00` |
| `.data` | `0x67E2000` | `0x43EC398` | `0x67E0C00` | `0x622E00` |
| `.pdata` | `0xABCF000` | `0x36CBAC` | `0x6E03A00` | `0x36CC00` |

Other sections include `.retplne`, `.tls`, `.voltbl`, `.xbld`, `.reloc`, and a second `.xbld`.

## 6. Reverse-engineering findings

**Important:** these are static disassembly findings, not proof of live runtime values. No gameplay data has been read by RichP yet.

### 6.1 Entity coordinates

Catalogued native:

- `ENTITY::GET_ENTITY_COORDS`
- Hash: `0x6C660BB25792A0F9`
- RVA: `0x03C09D00`
- VA: `0x143C09D00`

Traced behavior:

- Native wrapper obtains a script entity handle and calls the generic coordinate helper `0x140350100`.
- Helper resolves/validates the handle through `0x140350170`.
- Pedestrian-specific path checks entity type byte `[entity+0x30] == 3`.
- The entity packed handle is read at `+0x9C`.
- CPedECS component ID `0x47` is resolved through `0x144DD7540`.
- A flag at component `+0x10` is checked; a pointer is followed at `+0x898`.
- Transform data is read at `+0x70` and converted by `0x144DC3790`.

This is a coordinate path for an arbitrary valid pedestrian entity handle. It does not identify the local player or prove that a handle from another native has the same representation/lifetime contract.

### 6.2 Player ped

Catalogued native:

- `PLAYER::GET_PLAYER_PED`
- Hash: `0x2DFE46C8D8A0DAA1`
- RVA: `0x045013E0`
- VA: `0x1445013E0`

Latest traced wrapper/helper:

- Wrapper reads its player-index argument and calls `0x1404B02E0`.
- `0x1404B02E0` clears a 16-byte output.
- For player index `0xFF`, it loads global pointer `0x14AB56E38`.
- Otherwise it calls `0x1404B0330`; that helper returns the same global pointer only for index zero, null for other indices.
- If a record exists, helper tail-calls `0x1402A6520` with mode 2 and the output buffer.
- `0x1402A6520` builds a 16-byte handle-like result from a resolved object and a second 64-bit value. It still uses object/handle resolver `0x14512AEA0`.

Still unproven:

- Whether this 16-byte result is exactly the handle contract expected by `ENTITY::GET_ENTITY_COORDS`.
- Which player index is the local player in this runtime.
- The semantics/lifetime of the global record at `0x14AB56E38`.

**Correction to earlier research:** `0x1404B0330` is not a confirmed local-player getter. It is an index-zero global-record selector called by the player-ped helper. Do not treat it as a direct local-player pointer.

### 6.3 Player ID natives

Separate catalogued wrappers:

- `PLAYER::PLAYER_ID` at VA `0x1422D3120`, calls `0x1418343E0`.
- `PLAYER::_GET_CURRENT_PLAYER_ID` at VA `0x1444FEFD0`, calls `0x1420F4E60`.
- `PLAYER::GET_PLAYER_INDEX` at VA `0x144501320`, writes zero directly.

These are separate functions and must not be conflated. Next task is to trace `0x1418343E0` and `0x1420F4E60` and determine which value should feed `GET_PLAYER_PED`.

### 6.4 Vehicle occupancy

Catalogued native:

- `PED::IS_PED_IN_ANY_VEHICLE`
- Hash: `0xE2DA35F466854298`
- RVA: `0x04BF5E90`
- VA: `0x144BF5E90`

Traced behavior:

- Wrapper resolves the entity-handle argument through `0x14526E340`.
- Calls helper `0x140B435F0` with resolved entity and three boolean options.
- Helper chain checks entity/pedestrian type, reads packed handle at `+0x9C), then calls CPedECS lookup `0x144DD7510`.
- That path resolves component ID `0x47` through `0x144DD7540`, checks a component flag, and follows a pointer at `+0x898`.
- The remainder of the helper tests an entity/vehicle relationship; exact flag semantics and all conditions still require tracing.

This confirms a native-level vehicle occupancy query path for a valid ped handle. It does not approve direct reads of these internal component offsets in RichP.

### 6.5 Tequila-oriented data labels

Earlier static analysis found strings and field serializers:

- `PedPos` and `PlPos` are referenced in a field serializer/descriptor handler.
- In that handler, values are read from descriptor-object offsets `+0x80/+0x84/+0x88` for `PedPos`, and `+0x90/+0x94/+0x98` for `PlPos`.
- These are descriptor/serialized field offsets, **not proven player memory offsets**.
- Other labels found include `PedVehName`, `PedName`, `CurrStateName`, `MissionGiver`, and `GameArea`.
- `GameArea` string references at VA `0x143DAD580` and `0x143DAD5AF` have not yet been fully traced to a verified map-area source.
- A previously inspected function/table around VA `0x146203D60` was initially misinterpreted as a PedPos registration table. That interpretation was withdrawn; it is associated with a generic record/serialization path, not a proven player telemetry source.

Do not turn any of these descriptor offsets into runtime game offsets.

## 7. Tequila and licensing findings

- User's runtime is Tequila 0.7.2, not VODKA.
- Tequila's supplied source is GPL-3.0-or-later.
- Tequila has an internal read-only game-state reader in `launcher/src-tauri/src/game_state.rs` and Discord RPC worker in `launcher/src-tauri/src/discord_rpc.rs`.
- The reader validates the mapped `larp-image-b99f876b*.dll` image and samples game state internally.
- The inspected source/docs did not establish a supported telemetry export API, socket, pipe, file feed, or external interface for RichP.
- Tequila Discord RPC is independently enabled by default. Tequila and RichP could compete to update Discord presence if both publish. Do not toggle Tequila settings automatically. If a live test requires it, explain the reversible user-controlled setting and let the user decide.
- Do not copy/adapt Tequila GPL code or offsets into RichP. The RichP Alpha branch is MIT; this does not grant permission to reuse GPL implementation.
- No Tequila files/settings/installations have been changed.
- The uploaded Tequila bridge patch is not part of the target design and must not be applied or treated as a deliverable.

Public SDK research (VISE, Keywright, DexNom/VIctory) was exploratory only. These options require other hosts/loaders or have no demonstrated compatibility with the user's Tequila setup. They are not approved dependencies and conflict with the user's no-extra-component requirement.

## 8. Historical commits and CI

Relevant Alpha branch commits:

| Commit | Work |
|---|---|
| `7b3f06a` | Throttle GTA VI build identity probes (PID cache; 15-second refresh) |
| `6bb4432` | Read complete PE optional header in build probe |
| `492b7a2` | Correct PE signature and bounds check |
| `e9ad39f` | Add bounded in-process image reader primitives |
| `bdc086b` | Validate mapped GTA VI image section bounds |
| `1bf5f97` | Correct PE section boundary test |
| `166b992` | Fix PE signature literals in tests |
| `250b994` | Use bounded image reader during build validation |
| `5a68005` | Fix mapped module base pointer comparison |
| `6b41a18` | Validate GTA VI PE build timestamp (initial CI failure) |
| `3cfd4ba` | Import supported PE timestamp in tests |
| `e02299c` | Remove unverified timestamp assumption |
| `c504730` | Validate supplied image timestamp (fixture failures) |
| `468aec9` | Update PE fixtures for verified timestamp |
| `2d5877b` | Complete timestamp fixture setup |
| `8beee7f` | Add readable-section bounds |
| `8e8afed` | Extract validated PE section metadata (fixture offset failure) |
| `3929622` | Fix PE section characteristics test offset |
| `f049695` | Validate extracted section map (fixture failure) |
| `e2459b4` | Test section-map boundaries (fixture failure) |
| `be0f889` | Mark readable sections in test fixtures |
| `4bff742` | Connect section map to bounded reads (assertion failure) |
| `1caf802` | Correct readable-section gap test |
| `c874d45` | Discover PE debug metadata (tuple mismatch failure) |
| `b6797f4` | Read CodeView identity (tuple mismatch failure) |
| `8353a7d` | Fix PE debug metadata parser return handling |

Latest confirmed successful CI before the newest documentation commit:

- Workflow run #473
- Commit: `8353a7de17557fad93740e814f19b08a73d1eb1a`
- Result: success
- URL: https://github.com/MrNoway12/GTA-RichP/actions/runs/52185443999

Newest documentation commit:

- `50d138f8a2c6955e6cfa2c424f7484a94dd780d2`
- Message: `Document exact-build player and vehicle native traces`
- It updated `docs/ALPHA_TELEMETRY_RESEARCH.md`.
- At the time this handoff was written, no CI result for this commit had yet been observed. Check the latest Alpha workflow before claiming it passed.

## 9. Current exact next tasks

Continue in this order:

1. Trace `0x1418343E0` and `0x1420F4E60` to establish the correct player ID/index semantics.
2. Complete the `GET_PLAYER_PED` result representation analysis. Prove whether its 16-byte result is compatible with the entity-handle input expected by `GET_ENTITY_COORDS`.
3. Establish local-player identity, not merely player index zero by assumption.
4. Only after that, connect the player handle to the already traced coordinate path.
5. Continue tracing `IS_PED_IN_ANY_VEHICLE` helper flags and vehicle relationship. Prefer a verified native/validated handle route over hard-coded component reads.
6. Trace `GameArea` xrefs and find a reliable area/region source.
7. Design a bounded, read-only snapshot interface inside RichP. Preserve existing fallback behavior.
8. Add tests for every parser, boundary, stale-state, failure and unavailable-field path.
9. Build and test on Windows CI. Do not claim a local Windows build unless one was actually run.
10. When at least one field is implemented and independently validated in-game, prepare an Alpha.2 test release. Do not bump version or create Alpha.3.
11. For live testing, user must launch the actual GTA VI 1.0.2.1 + Tequila 0.7.2 setup and RichP Alpha.2. Coordinate a reversible Discord RPC ownership choice with the user if Tequila is also publishing.

## 10. Release readiness gate

Do **not** publish a test build just because the PE identity probe works.

Minimum gate for an Alpha.2 telemetry test release:

- Reader integrated in RichP itself; no external sender or additional install.
- At least one real telemetry field read from the exact target build using a validated path.
- Read-only behavior and safe failure handling.
- Correct “unavailable” behavior when the player/session/data cannot be resolved.
- No stale values after process exit, loading, pause/menu or player unavailability.
- Existing Custom Presence and default Discord activity still behave as before.
- Windows CI/build succeeds on the release commit.
- App status and release notes accurately describe what is implemented and what remains experimental.
- No new version number/tag; remain `0.5.5-alpha.2`.

---

## 11. Instructions for the next ChatGPT conversation

Start by reading this document and then inspect the current `alpha` branch. Treat the repository as the source of truth for code and commit state.

Do not ask the user to repeat the target game version, Tequila version, architecture requirements, branch rules, or Alpha.2 versioning. They are recorded above.

Continue from the exact next tasks in Section 9. Do not restart the research from scratch, do not claim the player-coordinate chain is already proven, and do not implement guessed offsets. First verify the current branch head and CI status, then continue the native trace with the actual supplied binary if it is available in the new conversation; if not, use the repository notes as research context but do not pretend to have the binary locally.

**Current bottom line:** Alpha.2 has a robust process/build identity probe and a prototype telemetry receiver, plus meaningful static research into player handles, coordinates and vehicle occupancy. It does not yet have a validated in-process gameplay telemetry reader or a demonstrated live field. The next engineering milestone is to prove local player identity and connect it safely to coordinates.


## 12. New native-trace update — 2026-12-28

After the initial handoff was created, further static disassembly was completed against the supplied executable (whose code sections match the supplied Tequila-loaded DLL).

### `PLAYER::_GET_CURRENT_PLAYER_ID`

- Wrapper at `0x1444FEFD0` calls `0x140BF0840`.
- It reads a 32-bit value at offset `+0x4` from the returned pointer, or returns zero if null.
- `0x140BF0840` loads global pointer `0x14AB56E38` and tail-calls `0x1451CCAF0`.
- `0x1451CCAF0` walks a player/slot-like table using manager offsets `+0x148` (count) and `+0x150` (table pointer), record stride `0x1710), sub-record stride `0x170`, and per-slot checks.
- It returns a pointer into a selected record or null.

This traces the data source but does not yet prove the dword at returned pointer `+0x4` is the local player index. Treat it as a candidate identifier only.

### `PLAYER::PLAYER_ID` correction

The wrapper at `0x1422D3120` calls `0x1418343E0`, which performs a complex lookup/object/metadata path. It is not supported to describe this as a simple numeric player-ID getter. Keep it separate from `_GET_CURRENT_PLAYER_ID`.

### Handle boundary comparison

- `GET_PLAYER_PED` copies 16 bytes from the result of `0x1404B02E0` into its output buffer.
- `GET_ENTITY_COORDS` copies 16 bytes from its entity argument into a local handle structure before calling `0x140350100`.

Both script/native boundaries use 16-byte handle-like structures. This is encouraging but does not prove equal semantics, encoding, generation checks or lifetime. Trace `0x1402A6520` output layout and compare it with the coordinate resolver's input path before connecting them.

### Updated next task

Trace the 16-byte output layout of `0x1402A6520` and the input validation/handle resolution in `0x140350100` / `0x140350170`. Separately prove the semantic meaning of the candidate current-player ID before using it as a player index. Do not implement speculative reads.

### Latest commits

- `50d138f` — exact-build player and vehicle native trace documentation.
- `11a2796` — comprehensive Alpha.2 telemetry handoff.
- `e8b304d` — current-player ID and native handle boundary trace documentation.

CI run #474 succeeded for `50d138f`. CI run #475 was in progress for `11a2796` when last checked; check current Actions status. The latest commit `e8b304d` has not yet been checked for CI.


## 13. Follow-up trace — player-ped handle producer versus coordinate resolver (2026-12-28)

Static disassembly of the supplied executable now confirms that `0x1402A6520` writes a 16-byte output as two consecutive 64-bit words. Its mode-2 path calls `0x14512AEA0`, which resolves an object through `0x14026ADF0` and copies two qwords into the output. A failed resolution can leave a zeroed pair.

The coordinate helper `0x140350100` independently reads two qwords from its 16-byte entity argument and passes the complete pair to `0x140350170`. That resolver calls `0x1404372D0`, which performs runtime slot/handle resolution using `0x1455AA800` and `0x14555B390`, then validates the resulting object through its vtable method at `+0x8` using constant `0xB1389614`.

**Interpretation:** the player-ped output and coordinate input have matching size and two-qword shape. The coordinate side definitely treats its pair as a validated handle-like structure. This does **not** yet prove that the player-ped pair uses the same encoding, generation semantics or entity domain; the two resolution paths have not yet been connected field-by-field. The index-zero record selection also remains unproven as the local player.

Do not implement gameplay reads yet. Next static task: trace the two qwords produced through `0x14026ADF0` and compare their packed slot/generation semantics with the coordinate resolver. Also prove the selected player record's identity. If static evidence cannot establish the contract, defer to a supported API instead of guessing.

This update does not add a gameplay reader, does not claim live telemetry, and does not change Alpha.2 versioning.


## 14. README and CI status update — 2026-12-28

The root README now includes a concise Alpha.2 telemetry status section linking to this handoff and the research log. It explicitly states that no in-process gameplay field is implemented or verified in-game yet, and that the telemetry test-release gate remains closed.

The handle ABI trace is documented in Section 13 and in `docs/ALPHA_TELEMETRY_RESEARCH.md`. It remains a structural match only: two qwords on each side, without proven common encoding or local-player identity. At the time of this historical static-analysis note, no gameplay reader had been added; the current Alpha.2 implementation is documented in Section 23.

CI status at the time of this update:
- Run #478, commit `a73b2bb0`: in progress.
- Run #479, commit `155928ab`: in progress.

Check the Alpha branch Actions page before treating either documentation commit as CI-verified. Version remains `0.5.5-alpha.2`; no release or version bump was made.


## 15. Deeper player-ped handle trace (2026-12-28)

Further disassembly of `0x14026ADF0` shows that the mode-2 player-ped path selects a candidate object through `0x144E8F430`. That routine checks a bitset and walks candidate objects, matching an identifier returned by each candidate's vtable method at `+0x8`. If a candidate is found, `0x14026ADF0` chooses either the qword stored at candidate `+0x8` or the address of that field; if the field is not populated, it calls `0x142222EA0` as a fallback/initialization path. `0x14512AEA0` copies 16 bytes from the selected address, or zeroes the output if no candidate exists.

The coordinate resolver's two-qword lookup (`0x1455AA800` / `0x14555B390`) applies a nontrivial transform to both qwords before indexing a global slot table. The player-ped producer and coordinate resolver therefore have the same 16-byte shape, but no matching key encoding has been demonstrated. Do not assume the qwords are pointers or slot/generation values.

Next task: trace the candidate object's `+0x8` field and the fallback output from `0x142222EA0`, then compare the resulting values with the coordinate-side key transform. No code read is approved until the contracts match and local-player identity is proven.


## 16. Shared player-ped and entity handle registry confirmed (2026-12-28)

The deeper trace resolves the earlier ABI uncertainty. Both `GET_PLAYER_PED` and `GET_ENTITY_COORDS` use the same 16-byte, two-qword entity-handle registry contract.

- `0x1455AA800` hashes/looks up both qwords and returns `0xFFFFFFFF` when no registry entry exists.
- `0x14555B390` applies the matching two-word hash and produces the registry bucket/slot descriptor.
- The player-ped producer selects the candidate object's 16-byte field beginning at `candidate + 0x8`; `0x14512AEA0` copies those two qwords to the native output.
- If that field has not yet been registered, `0x142222EA0` uses the same lookup and descriptor routines to register the candidate object pointer in the global handle table.
- The coordinate resolver `0x1404372D0` uses those exact same functions to resolve the supplied handle back to the registered object, then validates the object before continuing.

This is stronger than matching structure size: the two paths share the same hash/registry functions and table contract. The handle is an opaque registry key, not a raw pointer.

Remaining gap: prove that the index-zero record selection corresponds to the active local player in the target runtime, and trace the global record/candidate lifetime well enough to build a bounded external read path. No gameplay read has been implemented or live-tested yet. Next priority is to use this confirmed handle contract to trace a safe route to the player's transform/coordinates, with explicit stale-handle and process-state checks. Alpha.2 versioning remains unchanged.


## 17. Current-player slot selector trace (2026-12-28)

Rechecked `PLAYER::_GET_CURRENT_PLAYER_ID` in the supplied GTA VI 1.0.2.1 executable:

- Wrapper `0x1444FEFD0` calls `0x140BF0840` and reads a 32-bit value at `returned_pointer + 4` (zero if the helper returns null).
- `0x140BF0840` passes global `0x14AB56E38` to `0x1451CCAF0`.
- `0x1451CCAF0` walks the manager at `0x14A94B7A8` (count `+0x148`, records `+0x150`). It validates each candidate's packed 32-bit slot field at record `+0x8` against the global slot/generation table and returns the address of that field only when its resolved object pointer matches the supplied global object pointer.
- Therefore the wrapper's `+4` read is the upper 32-bit half of a validated packed 64-bit field. It is not safe to label it a local-player index based on this trace alone.

This current-player selector is distinct from the index-zero `GET_PLAYER_PED` path. The remaining static blocker is to identify the producer/owner and runtime semantics of `0x14AB56E38` and the manager at `0x14A94B7A8`. Both are mutable game-owned structures; any future external read needs concurrency/lifetime checks. At the time of this historical static-analysis note, no gameplay field was implemented or live-tested. The current Alpha.2 implementation and test gates are documented in Section 23.


## 18. Player-state consumer and slot-manager lifecycle trace (2026-12-28)

Static cross-references add context to the two global structures:

- `0x140BA2230` loads `0x14AB56E38` as a player-like object, reads its packed entity field at `+0x9C`, and routes that handle through game entity/component lookup helpers. It also consumes fields at `+0xA0`, `+0xA4` and `+0x30` in player-state logic.
- The manager at `0x14A94B7A8` has count `+0x148` and table pointer `+0x150`. Its 16-slot group stride is `0x1710` and per-slot stride is `0x170`.
- `0x1428511C0` searches/updates manager records via `0x142851410`; manager record validation uses the global slot/generation descriptor at `0x14ABB6918`. `0x142851000` is a cleanup path that releases per-record metadata and resets manager count/table fields.

Interpretation: `0x14AB56E38` is demonstrably consumed as a structured player-like object, and its `+0x9C` field is used as an entity handle in player-state queries. This is a stronger candidate than the index-zero `GET_PLAYER_PED` branch. The slot manager is mutable and actively updated/cleaned, so its records are not safe to sample without a consistency strategy.

Next blocker: identify the producer/initializer and lifetime of `0x14AB56E38`, then determine whether the player object's `+0x9C` handle can be read with a bounded consistency/retry protocol. No telemetry field is implemented or live-tested yet; Alpha.2 versioning remains unchanged.



## 19. Supplied executable re-analysis — global player object cross-references (2026-12-28)

The user re-uploaded `game_scarlett_master.exe` for continued analysis. The file was read locally and its identity checked before disassembly.

### Exact binary identity

- File size: 120,181,760 bytes.
- SHA-256: `e95020b2fa4a721db3df59fdecf75621730ac559d8835252f6c3b658d5a08993`.
- PE machine: AMD64 (`0x8664`).
- PE format: PE32+ (`0x20B`).
- Image base: `0x140000000`.
- COFF timestamp: `0x6AF783D4`, matching the supported 1.0.2.1 build timestamp already used by the reader.
- SizeOfImage: `0x0B06D000`.
- PDB path embedded in CodeView: `.../Gaming.Xbox.Scarlett.x64/Build/master/game_scarlett_master.pdb`.

This confirms the uploaded executable is from the expected build family and is suitable for the static address work recorded here. It does not by itself prove the currently running game process uses this exact image.

### New cross-references to global `0x14AB56E38`

Several direct code references were inspected, adding context to the player-like global object:

1. **`0x14003D350` — spatial comparison candidate.**
   - Loads the global pointer from `0x14AB56E38`.
   - Reads a 16-byte SIMD value at global-object offset `+0x70`.
   - Reads another 16-byte value at candidate-object offset `+0x70`.
   - Subtracts the vectors, squares the components and horizontally accumulates them before passing the result into a further test.
   - This proves that both objects expose a vector-like field at `+0x70) used in a spatial-distance calculation.
   - It does **not** prove that the field is world coordinates, nor does it establish axis order, units, transform space, or a safe external sampling protocol.

2. **`0x14004A890` — player-handle/component relationship check.**
   - Loads the global pointer and reads its packed 32-bit field at `+0x9C`.
   - Resolves that field through `0x144DD7540`.
   - Independently reads the candidate object's `+0x9C) field and resolves it through `0x144DB7B80`.
   - Compares the candidate object pointer with a pointer at component offset `+0x898) and checks component flags.
   - This is consistent with the earlier CPedECS/component-47 path, but the complete semantic meaning of this helper and its flags remains unproven.

3. **`0x14004DC20` — global pointer copied into a slot.**
   - For the relevant selector value (3), it loads `0x14AB56E38` and stores that pointer into a caller-owned slot at an indexed offset.
   - This is a consumer/copy path, not evidence that this function initializes or owns the global pointer.

4. **`0x140BA2230` — previously traced player-state consumer.**
   - Continues to show the global pointer used as a structured player-like object and its `+0x9C) field passed into entity/component lookup logic.

### Interpretation and safety boundary

The combined evidence strengthens the conclusion that `0x14AB56E38` points to a player-like game object with:
- a packed entity/slot field at `+0x9C), already used in game entity/component lookup paths; and
- a 16-byte vector-like field at `+0x70), used in a spatial-distance calculation.

This is a promising route toward coordinates, but it is not yet a safe external reader contract. The analysis has not identified the global pointer's producer/initializer, ownership, lifetime, update synchronization, or teardown behavior. The `+0x70) vector's exact semantics also remain unproven. Do not add a direct `ReadProcessMemory` read of this field yet.

### Next static tasks

1. Trace the initializer/producer and lifecycle of `0x14AB56E38`; distinguish writes/initialization from the many consumer xrefs.
2. Trace the spatial comparison caller and the producers of both `+0x70) vector fields to establish their semantic type and coordinate space.
3. Trace the component-47 helper calls around `0x14004A890) and relate them to the already documented coordinate resolver.
4. Only then design a bounded external read with process-state, pointer-range, section, stale-handle and consistency checks.
5. Keep all findings static until a live in-game test confirms actual values and transitions.

No gameplay field has been implemented or live-tested. No code, settings, game files or Tequila installation were modified. Cargo version remains `0.5.5-alpha.2`; no release was created.



## 20. Global player-object setter and lifecycle traced (2026-12-28)

The latest xref pass found the setter path for global `0x14AB56E38`, resolving the previous "unknown producer" blocker substantially.

### Setter path

- `0x1456FAD00` receives a candidate object pointer in `RCX).
- It takes the address of global `0x14AB56E38`, passes the global address and candidate pointer to `0x145302DC0`, then performs follow-up registration/cleanup using the candidate object's `+0x9C) field.
- `0x145302DC0` first compares the currently stored pointer with the requested pointer. If they differ, it enters a lock/synchronization path using the object at `0x14ABBF350), updates the pointer, and maintains associated registry/slot metadata. The update path contains locked compare-exchange and locked counter/bitset operations; it is not a plain unsynchronized assignment.
- `0x1456FACA0` is one caller. It is gated by bits 1 and 2 of its `DL` flags byte. When that gate passes, it compares the old global pointer with the candidate object; if replacing a different non-null object, it first calls `0x140CA4970` on the old object, then calls `0x1410D5B60` on the new object, then routes through the setter.
- The only direct caller found for `0x1456FACA0` in the executable is `0x141EBAB20`, which passes an object pointer and a byte read from the caller's object state.
- Other callers of `0x1456FAD00` include `0x14104BFE2` (sets the pointer after checking whether the existing global is null or already equals the candidate) and `0x1424A5BD8` (passes null when the object being removed matches the current global pointer).

### Initialization and teardown evidence

- The initialization routine spanning `0x145C21CF0–0x145C24064` clears global `0x14AB56E38` to null at `0x145C222F5`. The register used for that store was initialized to zero; this is a reset, not the non-null producer.
- Teardown helper `0x1427FA0E0` checks the global, calls `0x1450CB0E0` with its address when non-null, and then clears it.
- Together with the setter path, this establishes that the global is managed through explicit replacement/clear operations and associated synchronization/registry bookkeeping. It is not a constant pointer and must not be sampled as if its lifetime were stable.

### What this proves — and what it does not

The earlier interpretation of `0x14AB56E38` as a player-like object is now supported by:
- its use by `GET_PLAYER_PED`'s index-zero path;
- its `+0x9C) packed entity field being used by player-state/component lookup routines;
- its `+0x70) vector-like field participating in a spatial-distance calculation;
- explicit lifecycle management that replaces and clears the pointer, with synchronization/registry bookkeeping.

This is strong evidence that the global tracks a particular active player-related object. It still does **not** prove that every value selected through index zero is the local human player's live ped in every game state, nor does it provide an external-reader lock protocol. RichP cannot safely reproduce the game's internal lock merely by copying the pointer and reading its fields.

### Revised next steps

1. Trace the caller and state transitions around `0x141EBAB20`, `0x14104BFE2), and `0x1424A5BD8` to establish when the global represents the active local player versus loading, teardown, or other player-object transitions.
2. Trace the object/component path behind `+0x70) to prove whether it is world-space position or another spatial vector.
3. Identify whether a stable game-owned snapshot/sequence mechanism exists around this object. If not, use bounded double-read consistency checks and reject changing pointers/handles; do not assume these checks are equivalent to the game's lock.
4. Only after these points are established, implement a minimal read-only player-availability/position probe and validate it live in-game.

At the time of this historical static-analysis note, no gameplay reader had been implemented or live-tested. The later bundled ViceHook implementation is documented in Section 23. Cargo version remains `0.5.5-alpha.2`.


## 21. Player-ped handle to entity-coordinate input traced (2026-12-28)

A further pass compared the output contract of the player-ped helper with the input contract of the entity-coordinate helper.

### 16-byte handle construction

- `0x1404B02E0` clears a 16-byte output buffer, selects the global player-related object for the special `0xFF` argument or via `0x1404B0330` for index zero, then calls `0x1402A6520` with mode 2.
- `0x1402A6520` clears a local 16-byte temporary, invokes `0x14512AEA0` with mode 2, and copies two 64-bit values into the caller's 16-byte output: the first qword comes from the resolved handle/object result; the second qword comes from the helper's accompanying output value. It does not simply return the raw global object pointer.
- `0x140350100`, the entity-coordinate helper's entry point, reads both qwords from its 16-byte input and copies them into a local handle structure before calling `0x140350170`.
- `0x140350170` rejects a null first qword, passes the complete 16-byte structure to the object/service resolver at `0x1404372D0`, and that resolver checks an interface method using query/hash `0xB1389614`. The resolved object is then passed to the coordinate path.
- The coordinate path (`0x1403501B0` onward) clears the output vector, resolves the entity, reads its `+0x70` vector, and converts it through `0x144DC3790`. A pedestrian-specific branch checks entity type byte `[entity+0x30] == 3` and may resolve the packed handle at `+0x9C` through `0x144DD7510` before the coordinate conversion.

### What this establishes

The player-ped path and entity-coordinate path now have a concrete, matching 16-byte boundary: the former constructs the pair and the latter consumes both qwords as a handle structure. This is substantially stronger than merely observing that both APIs use 16-byte buffers. It establishes a static native-to-native route for obtaining coordinates from the player-ped result.

It still does **not** make a raw external pointer read safe, nor does it prove that the selected player slot is always the local human player. The handle includes a second qword whose validation/lifetime semantics must be respected; RichP should not synthesize or omit it. The game-owned resolver and interface validation are part of the native path.

### Active-object transition caller

The caller around `0x141EBA830` compares two player-like objects, resolves their packed `+0x9C` fields, obtains associated component/transform objects, and compares their `+0x70` vectors after conversion. The same routine later calls `0x1456FACA0` with one candidate object and a state byte at `+0x2B` from the other object. This connects the previously traced setter to an object-comparison/transition routine, but the exact semantic names of its inputs and state byte remain unknown. Do not label the byte as a specific player/session flag without further evidence.

### CI confirmation

GitHub Actions Windows build run **#491** for commit `0106ec6e7b5d6867f043a5483086194c81fe0345` completed successfully. This was a documentation-only commit; it does not validate gameplay telemetry or a Windows build of new reader code.

### Next step

Historical research direction only: this static chain did not justify direct external memory reads. The later decision was to use the bundled ViceHook in-process native bridge described in Section 23. Keep the handle and GameArea findings as evidence for future field research; do not treat these old next steps as the current implementation plan.


## 22. Entity-key registry and GameArea investigation decision (2026-12-28)

The latest pass completed the three requested investigations and tightened the release decision.

- The player-ped output and coordinate input share the same opaque 128-bit registry key. `0x1455AA800` hashes both qwords and compares the full 16-byte key; `0x14555B390` computes the matching registry descriptor. The fallback path at `0x142222EA0` registers the candidate object in this registry. The second qword is required. Registry entries are mutable and game-owned; RichP has no demonstrated way to acquire the registry lock or pin an entry. A double-read can detect some transitions but cannot prevent free/reuse immediately afterward. Do not implement an external coordinate read on this evidence alone.
- `0x14AB56E38` is selected by the `GET_PLAYER_PED` path for index zero and the special `0xFF` selector, and it is lifecycle-managed as a player-related object. However, the separate current-player-ID path returns a validated packed-record subfield whose semantic meaning is not proven. The object-transition routine compares two player-like objects and invokes the setter gate, but does not establish local-human-player identity in every mode. Keep local-player semantics marked unverified.
- `GameArea` resolves to a generic field/record formatter path (`0x143DAD580` / `0x143DAD5AF` into `0x1404E39D0`). Nearby string-pool entries include `InvArea` and `hitArea`; the referenced value is a record field, not a proven world region. Do not use it as map-area telemetry.

**Historical implementation decision (superseded by Section 23):** no coordinate or map-area offset was safe to add for an external memory reader. The selected solution is now the bundled ViceHook in-process native bridge. Keep this finding as the reason RichP does not read the mutable entity registry directly.


## 23. Option A selected — bundled ViceHook bridge implementation (2026-12-28)

The user explicitly chose Option A, conditional on producing an Alpha.2 test build tonight. This supersedes the earlier Section 22 recommendation to continue searching for an external-reader-free API surface. The product requirement remains that users interact with RichP only.

### Why Tequila is a viable first target

- Tequila's own mod-loading documentation states that native `.dll` mods and `.asi` plugins are loaded from the `mods` folder beside `tequila.exe`, after the title image and Tequila hooks are in place.
- ViceHook's C++ SDK registers a script fiber with `scriptRegister`; its `scriptMain` runs on the game's script update thread, and natives must be called from that fiber. The plugin follows this model and yields each frame with `WAIT(0)`.
- Tequila is not explicitly named in ViceHook's published launcher test table. The combination is technically compatible with Tequila's documented native DLL/ASI loading model, but it is not considered proven until the user's live test.

### Implemented on Alpha branch

- Added `telemetry-plugin/CMakeLists.txt` and `telemetry-plugin/src/plugin.cpp`.
- The plugin calls `PLAYER::PLAYER_PED_ID`, `ENTITY::DOES_ENTITY_EXIST`, and `PED::IS_PED_IN_ANY_VEHICLE` from the ViceHook script fiber. It publishes protocol-v1 snapshots to loopback UDP port 39143 once per second.
- Current fields: player availability and on-foot/in-vehicle state. Vehicle detail is currently generic `Vehicle`; map area and mission status remain null. Do not claim those fields are implemented.
- Backend receiver changed from the earlier TCP line protocol to loopback-only UDP datagrams.
- Added a Tequila watcher. It locates the running `tequila.exe`, derives its sibling `mods` directory, and installs RichP's bundled integration without user steps.
- The installer refuses to overwrite an existing non-matching ViceHook DLL, does not re-enable `.off`/`.disabled` files, and does not overwrite an existing telemetry plugin.
- Windows CI downloads the pinned ViceHook 0.36.0 archive, verifies its SHA-256, verifies the extracted official `ViceHook.dll` hash, builds the plugin against the release SDK, and packages the integration under `game-integration/`.
- Cargo version remains `0.5.5-alpha.2`. No Alpha.3 tag or public release is authorized by this change.

### Test gates still outstanding

1. Windows CI must pass Rust tests, compile the plugin, verify the pinned binary hashes, and produce the portable artifact.
2. On the user's machine, start RichP before starting the game through Tequila. Confirm the RichP log says it installed the bundled integration.
3. Start the game and confirm `ViceHook.log` reports both ViceHook and `GtaRichPTelemetry.asi` loaded.
4. Confirm RichP telemetry status changes to connected and that on-foot/in-vehicle transitions match actual gameplay.
5. Verify the Discord activity only after disabling Custom Presence and enabling Automatic Activity, if those settings are not already active. Preserve the existing settings behavior; do not silently override user preferences.

ViceHook is a native in-process mod runtime. Tequila warns that native mods execute with the user's account permissions; ViceHook itself documents offline story mode only. Test only in offline story mode. This integration is experimental and must remain clearly labeled Alpha.2 until live validation is complete.
