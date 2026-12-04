# Integrating Ultimate Voxel Worlds

Copyright 2026 ParallelBeamStudio. All Rights Reserved.

## Plugin boundary

`UltimateVoxelWorldsRuntime` owns generation, blocks, fluids, streaming, native queries, editing, networking and save contracts. `UltimateVoxelWorldsEditor` owns visual editors and asset-authoring utilities. Packaged runtime generation reads compiled graph data and must not depend on editor graph classes.

Use Blueprint actors/input/UI around these components, or depend on `UltimateVoxelWorldsRuntime` from a separate C++ game module. No dependency on a survival/inventory product is required. Block-to-item mapping belongs in your game's adapter, not either core plugin.

## Editing and coordinates

Block/fluid definition names are stable identities; runtime palette indices are not save IDs. Use the coordinate helpers rather than rounding a line-trace position, especially at negative coordinates or when the voxel actor is transformed.

`Trace Loaded Voxel Ray` picks loaded solids or fluids without requiring fluid collision. `Set Voxel Block At` and `Set Voxel Fluid At` are authority-side operations. A fluid occupies a separate compact cell and is not a solid block.

Placing a solid displaces fluid according to the existing edit policy. Fluid flow and reactions are bounded. Actor-overlap placement validation is configurable and repeated by authoritative edit requests. Unknown/unloaded data is not treated as a guaranteed empty destination.

## Multiplayer

Add **VWV Block Edits** (`UVWVBlockEditComponent`) to a replicated player-owned Pawn or PlayerController Blueprint. Use its request functions for client input, handle its completion/rejection events, and wait for edited-world synchronization where required. Local block predictions are reconciled against server results; clients do not own authoritative world edits.

The server replicates generation seed/identity and edited voxel/fluid data. It does not distribute every generation Data Asset. Peers need matching plugin versions, graph/profile assets, stable block/fluid IDs and game-side configuration. Chunk-based relevancy bounds edited-world delivery around each player's interests.

Use [Multiplayer foundation](multiplayer.md), [Fluid networking](fluid-networking.md) and [Chunk network relevancy](network-relevancy.md) for detailed wiring and limits. A gameplay actor spawned by a voxel feature still owns replication of its own inventory, health or other state. Buoyancy does not automatically provide networked boat physics.

## Saving

The voxel save contract records changed positions rather than whole generated chunks. Your game controls file/database storage.

For a small standalone/server save, the optional synchronous **Save World Changes To Slot** and **Load World Changes From Slot** helpers persist current voxel overrides together with feature actor records. For a custom asynchronous backend, use the incremental contract below.

1. Keep Save World Id and generation configuration stable for a saved world.
2. Bind **On World Save Requested** and call **Request World Changes Save** at your chosen save/checkpoint time.
3. Upsert the batch into the existing saved world; do not replace the whole world with only the latest changed-position batch.
4. Acknowledge a completed write with the corresponding request identity. Failed/unacknowledged work remains available under the save contract.
5. Restore batches through **Apply Saved World Changes** with matching world/seed/version metadata, then regenerate/preload as documented.

Feature actor destruction has a separate stable placement/tombstone contract. Save that state too: streaming out is not destruction, and ending a world does not automatically write a save file. See [Voxel saving](world-saving.md) and [Feature actors](feature-actors.md).

## Fluid gameplay

Fluid query, interaction and buoyancy components expose data for your own character/boat logic. Swimming, damage, inventory, crafting and environmental effects remain game-side responsibilities. Surface queries distinguish unknown data from known dry air, and a bounded depth search can return only a lower bound.

## Moving from the development host

The release demo is `/UltimateVoxelWorlds/Maps/M_Test`. Its content is plugin-local; opening it must not require `/Game/UltimateSurvivalVoxel`, old `/Game/VoxelWorlds` assets, USC modules, or a development MCP server. Authoring tools, logs and publisher preparation scripts are not runtime dependencies.


---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
