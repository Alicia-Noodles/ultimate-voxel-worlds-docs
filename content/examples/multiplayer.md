# Server-authoritative editing

1. Give each player a replicated Pawn or PlayerController Blueprint.
2. Add **VWV Block Edits** (`UVWVBlockEditComponent`) to that owned actor on both peers.
3. Assign **Voxel World** explicitly when the level contains more than one world.
4. Route player input through `RequestBlockEditAtHit` / `RequestFluidEditAtHit`, or
   their integer-coordinate request variants.
5. Handle **On Block Edit Result**, **On World Synchronized** and **On World Sync Failed**.

Request ID **0** means the request was not admitted locally: inspect
`LastRequestFailureReason`. A positive ID is not server acceptance; wait for the
result event. Block prediction can preview locally and reconcile rejection.
Fluid simulation is authoritative and is not speculatively predicted.

The server checks distance, support, line of sight, rate limits, placement occupancy
and your permission hooks. Override `CanPlayerEditBlock` / `CanPlayerEditFluid` for
game-specific rules. Never implement permission solely by hiding client input.

Peers need matching graph/profile assets, stable IDs and configuration. Seed
replication does not transmit authored assets. Chunk-based relevancy controls edited
cell delivery around different players; generated world geometry is reconstructed locally.

The shipped flying-pawn input is a standalone example, not a ready-made multiplayer
lobby. See [network foundation](../guides/multiplayer.md),
[fluid networking](../guides/fluid-networking.md) and
[component API](../reference/runtime/vwvblockeditcomponent.md).
