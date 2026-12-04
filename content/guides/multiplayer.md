# Multiplayer foundation: seeds and block editing

This pass adds server-owned seed synchronization, server-validated block requests, optional temporary client prediction, and bounded joining/live block synchronization. It reuses the voxel generator, sparse override records, chunk meshing and save queue. It does **not** make all existing fluid/boat/gameplay systems network-complete.

Build status, November 13, 2026: **UltimateVoxelWorldsRuntime and UltimateVoxelWorldsEditor compiled/linked successfully on UE 5.8**. Focused headless PIE validation subsequently passed with a dedicated server and two network clients, first with flat terrain and then with the existing `DA_GraphBiomeProfile` and `BP_voxelCharacter`. See the validation section below for exact scope. No full-project/package build or multiplayer fluid completeness is claimed.

## Blueprint setup

1. Use one **VWV World** actor for each world, with **Replicates** enabled (the new native default). A placed level actor can be used; do not independently spawn another copy on each client. The actor is always relevant and replicates the seed plus a generation GUID. Graph/profile assets, chunk dimensions, voxel size, bounds, transform and generation settings must already match in the game build/level. They are not transmitted as configuration.
2. In your replicated player **Pawn/Character or PlayerController** Blueprint, choose **Add Component > VWV Block Edits**. Add it in the Blueprint so both server and owning client have the component. It replicates by default. A component added only on a client cannot provide a server RPC endpoint. Use one editing component per player/world rather than adding it to the shared world actor.
3. Leave **Voxel World** unassigned to discover the first world, or assign it on the appropriate peers when several worlds exist. Auto-discovery retries at most once per second. Only the owning local player submits input.
4. Replace client calls to `World.SetVoxelBlockAt` / `ModifyBlockAtHit` with **Request Block Edit** or **Request Block Edit At Hit** on the component. The hit helper uses the existing world hit-to-voxel conversion: `Air` addresses the hit cell for removal; other block IDs address the adjacent placement cell. Explicit coordinates remain integer world voxels, not centimetres.
5. **Request Id=0** means no request was submitted locally. Read **Last Request Failure Reason** immediately afterward: examples include `NotLocallyControlled`, `Synchronizing`, `UnknownBlockId`, `VoxelNotLoaded`, `HitIsNotVoxelWorld` and `OwnerOrComponentNotNetworked`. It clears after admission. A positive ID is admission, not server acceptance. Bind **On Block Edit Result** for the authoritative result. Set **Enable Client Prediction** or the request's **Predict** pin as desired.
6. Wait for **On World Synchronized** / **World Synchronized** before enabling editing UI. This means the initial authoritative block history has caught up; it does not mean all terrain/collision has finished loading. Keep using terrain preload/readiness for spawning and movement. Server target/ray cells must also be loaded, otherwise requests return `ChunkNotReady` / `RayDataNotReady` rather than forcing generation.

The synchronization event is raised on both the owning client and the server component after its acknowledged baseline. A PlayerController-owned component can synchronize before its pawn is spawned; editing itself still requires a controlled player pawn. This lets game-owned spawn logic combine block synchronization with existing terrain preload.

Existing character Blueprint graphs were not automatically edited, components were not added to assets, and input/inventory code was not replaced. The old direct block/fluid mutation APIs now reject calls on network clients. They remain trusted server/standalone APIs. This prevents accidental client-local permanent edits bypassing the request component.

The inspected `BP_voxelCharacter` currently supplies `water` to its request node and retains direct legacy edit/fluid calls elsewhere. Block requests require a registered **block** ID; a fluid ID is not interchangeable with it. For block testing, select a registered solid block or `Air` for removal. Use the new Request Fluid Edit or Request Fluid Edit At Hit functions for fluid identifiers; see FluidNetworking.md. The validation invokes the character's component programmatically with a registered test block; it does not simulate these keyboard bindings.

## Server rules

Server requests travel on the player's owned replicated component, not on an unowned shared world RPC. The server derives the pawn from that component's owning Pawn/PlayerController; clients do not submit another player or a trusted hit location.

Configured on the component's **server** instance:

- **Max Edit Distance** defaults to 800 cm, measured from the authoritative pawn view to the target voxel bounds.
- **Require Line Of Sight** defaults true. A bounded native voxel DDA checks up to 256 cells using actual loaded server block data; unknown cells fail closed. A separate visibility trace checks other blocking actors. Asynchronous voxel mesh collision and client hit results are not used as proof that terrain is clear.
- Placement requires an empty cell, a registered block ID and, by default, at least one adjacent supporting solid voxel. Removal requires an existing non-air block. Bounds, readiness, world generation, owner and request ordering are checked.
- **Max Requests Per Second=20**, **Request Burst=8** form a server token bucket. Client settings cannot override the server component's limits.
- Override **Can Player Edit Block** on the world actor for inventory, protected terrain, claims, game mode permissions, etc. It defaults to allowing requests that pass the generic checks. Keep this hook a validation decision; consume items/apply rewards only after an authoritative commit. Target/world state is rechecked after the hook in case Blueprint logic changed it.

Trusted server calls to Set Voxel Block At still bypass player-specific reach/inventory rules, as needed for server tools/AI. Their persistent changes are published to registered clients. On Voxel Block Changed remains the server gameplay notification; initial replay and client corrections deliberately do not fire per-voxel gameplay/edit/save events. Client visual feedback can use the request result event. This is validation infrastructure, not a complete anti-cheat, inventory or protected-region implementation.

## Client prediction and reconciliation

Admitted client requests can change a **transient overlay** over a loaded voxel. Native queries/meshing see the predicted block, and normal placement preview/mesh budgets apply. The overlay does not enter BlockEdits, fluid overrides or the pending disk-save queue; it does not start fluid simulation. Existing underlying fluid data is retained when prediction hides it.

The server replies with acceptance/rejection and a current authoritative target state when loaded. Authoritative records carry a separate monotonic network revision; save acknowledgements are not reused. An update arriving during prediction advances its authoritative baseline while preserving the pending overlay. Acceptance reconciles to the latest server state; rejection removes the overlay and restores that latest baseline, rather than an obsolete local snapshot. Older replies cannot undo newer authoritative changes.

Limits: one outstanding request per coordinate per component, 32 pending requests by default (configurable to 64), and at most 64 predicted positions per world. Default prediction timeout is five seconds. Timeout, resynchronization, ownership teardown or a seed change removes temporary predictions. A timeout is **not** cancellation on the server: a late accepted change can still arrive authoritatively. Do not consume/refund authoritative gameplay items based solely on a client timeout.

Predicted placement can create provisional client collision; normal character movement corrections may occur after rejection. Removal/reconciliation updates native data immediately but visible chunk geometry still commits asynchronously within existing budgets. There is no zero-latency full-chunk GPU patch promise.

## Seed synchronization and switching

Clients wait for the replicated **Network World State** before starting generation. Its seed overrides the client's local/profile seed. **Generation Id** is protocol metadata, not another generation setting: it prevents old requests, replies and snapshot batches from affecting a new world incarnation. **On Network Seed Ready** reports the seed/GUID after initialization starts; ordinary preload handles terrain readiness.

At runtime use **Set Network World Seed** on the **server**. It regenerates the server and replicates the new seed/GUID so clients discard the old generation and restart. Do not directly change WorldSeed/profile seed from client gameplay. Existing jobs/results are invalidated through the current streaming epoch mechanism.

An active backend save blocks a seed switch. Existing block/fluid overrides or unsaved changes require explicit **Discard Current Edits=true**; save the old world first if it must be retained. That choice clears old runtime overrides/dirty queues, not disk files. The backend must keep save slots/world IDs/seeds separated. Calling the setter with the existing seed is a no-op, not a reset-to-pristine operation. Character freezing, relocation and respawning during a seed switch remain game-owned; gate them using generation/synchronization/preload events.

## Bounded block delivery and late joiners

Chunk-based delivery is now the default: see [Chunk network relevancy](network-relevancy.md). It sends current records for entering chunks and live revisions for retained nearby chunks. The global-journal algorithm described below remains available with Use Chunk Relevancy disabled.

The server maintains one latest sparse block record per modified coordinate and a ring of 8,192 recent revision/slot references. Neither contains terrain meshes or per-block Actors. Each player component has independent synchronization state, separate from the disk-save queue and from other clients.

On joining, a client requests an initial baseline for the matching generation. Reliable owned RPCs send at most 64 records per batch with one unacknowledged batch in flight. Snapshot batches reserve up to 32 records for baseline progress and use remaining capacity for live updates. Up to 256 journal entries are scanned per send. Changes to future baseline slots can be sampled later; changes to already delivered/new slots are sent while the baseline is still running. This avoids waiting for a large baseline to finish before retaining live edits.

Acknowledgements advance only that client's cursor/session/sequence. Duplicate or stale acknowledgements are ignored. Journal overrun or a ten-second batch timeout requests a fresh baseline rather than skipping missing history. Missing client block/fluid definitions report **On World Sync Failed** and stop normal editing; fix the asset setup and call **Restart World Synchronization**. Same cooked content/generator versions are required; no full content-hash handshake or cross-platform bitwise-determinism validation was added.

Default component tick interval is 0.05 seconds, and throughput is acknowledgement/RTT limited. Latest block records and received client revision maps grow with edited positions. The default chunk-relevant path filters delivery by authoritative 3D interest; legacy mode sends global history. Very large worlds/high edit rates still need profiling, compression/backend work; no bandwidth or player-count performance guarantee is claimed.

## Multiple players and server terrain

Online authority streaming now uses a union of player-centered 3D regions, retaining existing radii, height bounds, unload padding and shared generation/commit budgets. It does not generate the giant bounding rectangle between distant players. Queue priority uses distance to the nearest center; directional view bias is used only with one center. Mesh/collision and cache-retention checks also cover the union.

**Max Server Streaming Players** defaults to 32 distinct streaming centers (a pinned startup center can also consume a slot). Beyond the configured cap, additional distinct regions are not serviced. Larger radii/player counts increase memory and collision cost. Clients continue to stream their local region. Dedicated-server worker meshing skips HISM decoration generation; collision terrain still uses the existing chunk mesh/collision path. Per-player spawn readiness and remote region preload policy belong to the game; initial synchronization alone does not guarantee a particular player's ground collider is ready.

## Saving, fluids and remaining scope

Update November 14: authoritative fluid requests and fluid-change delivery now extend this foundation. See [Fluid networking](fluid-networking.md) for setup and current limits. Earlier validation notes below describe the original block-only pass.

Only authority/standalone can request or restore world saves. Client corrections and predictions cannot dirty disk-save entries. Accepted server block edits use the existing save hooks. Restored server block overrides enter network history. Disk-save success never clears network history/cursors, and network delivery never clears the save queue.

Fluid edits, server flow-state writes, consumption and restored fluid changes now use the shared network history. Clients retain server-owned simulation and cannot use direct setters. Boat physics, reaction effects, swimming gameplay, seamless travel and reconnect persistence remain separate work. See FluidNetworking.md for bounded delivery and unverified scenarios.

## Build and manual validation

UE 5.8 runtime/editor module compilation and linking were performed. The initial compile-only pass found two API issues (const GetPawn return deduction and DOREPLIFETIME's expected OutLifetimeProps parameter name); both were corrected before the successful linked builds. The engine's existing include-order upgrade notice remains. See the release validation record for current build and test results.

Focused automation actually executed on November 13:

- `UltimateVoxelWorlds.Network.DistantClients`, headless PIE, dedicated server plus two clients in separate networked UWorlds within one process. Flat terrain passed: `Saved/MultiplayerValidation/ClientRoleReport/index.json` and `ClientRole.log`.
- The same test with `-VWVProbeRealProfile`, loading the existing graph biome profile and voxel character, passed: `Saved/MultiplayerValidation/RealProfileReadyReport/index.json` and `RealProfileReady.log`.
- The real-profile report is **Success with warnings**: five existing biome-transition pairs reference biome IDs absent from the enabled selection (Plains/ShowcaseForest, Plains/ShowcaseDesert, ShowcaseForest/ShowcaseDesert, ShowcaseSnowyForest/Mountains, ShowcaseMangroveWetland/ShowcaseBeach). Those rules were ignored; assets were not changed during network validation.
- Player regions were approximately (-1550, -1550) cm and (25650, 19250) cm, with bounded 16-cubed chunks and radius one. Both clients hit real procedural collision and received positive hit-edit request IDs. Server acceptance, delivery to the distant peer, immediate prediction without client save dirtiness, policy rejection/rollback, baseline restart and seed change to 9876 were verified.
- Early runs failed during fixture setup (an unsaved map and client relocation), then reproduced a real local admission bug: a networked client PlayerController can have its actor replication flag cleared locally. The check now uses client net mode, receiving authority role and component replication instead. A real-profile run also observed legitimate `ChunkNotReady` while server generation lagged behind the client; the final fixture waits for collision on server and clients before requesting edits.

The fixture is restricted to the isolated `VWVNetValidation` host prepared by `Saved/MultiplayerValidation/PrepareHost.ps1`. It saves only its generated fixture map there and does not edit the user's map, graphs, character or unrelated plugin. No computer-use input, screenshots or visual rendering checks were used. This is not a multi-process, listen-server, late-new-connection, network-loss, performance, packaged or actual-input-binding test. Baseline restart was tested; a fresh late client connection remains unverified.

Suggested single manual scenario after adding/wiring the component: run a two-player listen-server PIE session, wait for synchronization/preload, place/remove from the client and observe the server/other view. Force a server denial via Can Player Edit Block and confirm predicted rollback. Have both players target one position, then join another client after edits and inspect the history. Change seed on the server only after saving or explicitly discarding the old world's edits; check old predictions disappear. Negative/cross-chunk coordinates, server rate/reach rejection, separate far-apart streaming centers and shutdown should also be inspected before shipping. These are instructions, not reported test results.


---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
