# Chunk size and vertical bounds

Select the VWV World Actor in the level:

| Setting | Category | Meaning |
| --- | --- | --- |
| Chunk Dimensions | World > Chunks | Voxels per chunk in X/Y/Z. Defaults to 32/32/32; values above 64 and non-cubic dimensions are supported. |
| Minimum World Voxel Z | World > Terrain | Inclusive bottom of generated terrain and fluids, in voxel coordinates relative to the actor. Existing serialized property: `MinVoxelZ`, default -32. |
| Maximum World Voxel Z | World > Terrain | Inclusive terrain height and fluid cap. Existing serialized property: `MaxVoxelZ`, default 63. |
| Vertical Runtime Radius | World > Runtime Streaming | Number of chunk layers above and below the player's current chunk. Defaults to 1; the previous hard maximum of 4 has been removed. |
| Directional Chunk Priority | World > Runtime Streaming | Optional camera-facing preference for pending chunk generation and mesh queues. Off by default. |
| Directional Chunk Priority Strength | World > Runtime Streaming | 0-1 forward preference, default 0.75. Zero preserves distance-only scheduling; one gives the strongest forward preference while retaining a distance penalty. |
| Vertical Preview Radius | World > Chunks | Number of chunk layers above and below Preview Center Chunk. Defaults to 1; values above 8 can now be typed. |
| Max Chunks Per Regenerate | World > Chunks | Budget for editor preview chunks; it can truncate a large requested preview. |

World Z bounds and vertical radii serve different purposes: increasing a radius does not extend the world beyond its minimum/maximum voxel Z. To show taller mountains or deeper terrain, increase the world bounds and make sure the relevant chunks are inside the preview/runtime radius. Existing actors retain their saved bounds and dimensions.

There is no fixed upper per-axis chunk dimension. The padded voxel count `(X+2)*(Y+2)*(Z+2)` must fit the engine's int32 array indices; invalid dimensions or inverted world Z bounds stop generation with a logged error. Memory, meshing, and collision costs still grow with chunk volume. Regenerate after changing dimensions; stop and restart PIE when changing live world configuration.

Runtime streaming reads the first player pawn's location on the configured update interval, converts it to chunk coordinates, and queues a rectangular 3D region. It uses no overlap-trigger volumes. Generation and meshing use background tasks, with component creation on the game thread. Unloading retains one additional chunk layer around the requested region.

Directional priority uses the first player controller's current camera direction, including pitch. It updates on the streaming interval even when the player only turns in place. World rotation, scale and non-cubic chunk dimensions are accounted for when finding the physical forward direction. It changes request order, not the loaded region, generation content, concurrency budgets, or already-running jobs. Chunks still wait for required cached terrain/water data. Disable the toggle or set strength to zero to restore the original distance-based generation order.


---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
