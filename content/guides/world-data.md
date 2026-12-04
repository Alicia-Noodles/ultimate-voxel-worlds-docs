# Shared world data, water and map integration

The world actor owns a native generation snapshot containing the compiled terrain/biome instructions, seed, transition settings and liquid configuration. Its `FVWVWorldDataCache` supplies immutable **32x32 XY tiles** containing terrain height, dominant biome and biome scores. This cache is independent of rendered 3D chunks. Vertical chunks and nearby water searches reuse the same columns.

## Retention and scheduling

- **World Data Cache MB** on the actor defaults to 128 MB. Recently used terrain tiles remain after their voxel chunks unload. The least recently used unpinned completed entries are evicted individually under memory pressure. Active readers can temporarily keep additional memory alive.
- **World Data Prefetch Rings** defaults to two horizontal chunk rings outside the render radius. Prefetch creates data, not voxel arrays, Actors, collision or meshes. Each stream update requests at most 32 missing tiles.
- Concurrent requests share one producer/event per terrain tile. Terrain requests have two background workers and a queue limit of 256. Water has two active search steps and a queue limit of 128; unfinished searches rotate to the back of the queue. Each step expands at most eight component nodes.
- Water topology retains up to 4096 recent tiles. This is separate from the terrain memory budget. It stores component labels/portals and answers, not full voxel volumes. Completed caches are not cleared wholesale when full.
- Streaming waits for required terrain/water data before voxel generation or mesh snapshots. Query misses enqueue work instead of evaluating terrain or flood filling on the game thread. Normal component creation and mesh/collision submission still occur on the game thread.
- Regeneration creates a new snapshot and cancels queued work in the old caches. Existing stream epochs reject stale chunk/mesh callbacks. Runtime block/fluid edits remain separate overrides; they do not rerun the static water solver.

The actor's manual editor preview now uses the same background chunk pipeline with a fixed requested region. The profile's vertical section requests native data asynchronously, retains its previous image while data is pending, and retries with revision checks. The profile's 2D biome-region overlay remains a source-region map.

## Water boundaries

**Extend Liquid Biomes To Connected Terrain** replaces the old spread-distance control. Existing serialized spread distances are retained internally but no longer form a dry shoreline. Disable the new option for strict biome-only liquid placement.

Within each tile, the solver labels exact four-neighbor components of terrain below Sea Level and records portals where they cross tile boundaries. Background searches follow those portals until they reach a valid liquid-biome source or establish that a finite component is enclosed and has no source. Terrain at or above Sea Level blocks connectivity. There is no 64/128-voxel water cutoff. A diagonal corner cannot transmit water through two blocking terrain cells.

Source columns retain their own fluid identity. Other columns inherit a deterministically selected source from their connected tile-component graph. This is component-based fluid selection, not an exact per-voxel nearest-source distance field. Configurations with one fluid can share wet answers across all discovered connected nodes; proven dry components can always share their answer. Different fluid definitions remain independent IDs; there is no fluid mixing or simulation.

Unknown connectivity is **pending**, not dry. A search reaching the safety budget of 8192 visited component nodes reports unresolved and does not publish a fake dry edge. `GetUnresolvedWaterRegionCount` exposes this condition. Chunks depending on unresolved regions wait rather than rendering a distance-cutoff wall. Very large seedless lowlands may require a future regional bake or explicit world bounds; this implementation does not claim to solve an infinite source-free basin with finite work. The safety limit is a resource limit, not a generated shoreline.

Generated terrain/feature blocks exclude fluid cells. This static generation/cache stage fills above the heightfield surface and below Sea Level. The later optional [voxel flow queue](fluid-flow.md) handles loaded voxel openings and ocean-connected caves. Its changed cells are separate overrides; they do not modify the procedural map cache. Full pressure, finite-volume routing and aquifer simulation are not implemented.

## Minimap and full-map consumers

Use the existing world actor as the data provider:

1. `RequestWorldMapTile(TileCoordinate)` requests one 32x32 tile in the background, including liquid data when enabled. Tile coordinates use floor division, so voxel -1 belongs to tile -1.
2. `TryGetWorldMapSample(WorldVoxelXY, Sample)` returns false while data is missing or unresolved. Retry on a later UI update; do not busy-wait. A completed sample contains Terrain Height, Biome ID, Water Surface and Fluid ID.
3. A map draws pixels or tile textures from these values. It does not request voxel chunks, collision or terrain meshes. Revisiting a resident tile reuses the same data as world generation.
4. Track the actor's `GetWorldMapDataRevision()`. Discard stale base textures when it changes after regeneration/settings changes. Moving through the world or unloading voxel chunks does not change this revision. Persistent atlases still need the stable seed/settings/content key described below; this local runtime revision is not a disk-cache key.

These APIs currently describe **base graph terrain and liquid-biome water**. Player block/fluid edits and the legacy separate lake generator are not included in these map samples. A future map should overlay edits/discovery separately. Graph-selected inland liquid biomes use the same base data and need no separate lake map generator.

No minimap/full-map UI or disk atlas is implemented here. For the later map feature:

- Keep detailed nearby samples in this shared cache.
- Build and retain lightweight overview textures at several zoom levels, instead of requesting a full-resolution terrain tile for every distant screen pixel.
- Save explored-map summaries independently of loaded chunks. Key saved data by world seed, generation/settings version and compiled graph/content fingerprint; include a separate edit/discovery revision.
- Request map tiles in bounded pages at lower priority than nearby world generation. Display pending data progressively and cancel outdated view requests.
- Invalidate only affected summaries after edits. A changed seed or generation graph invalidates the base atlas; moving the player does not.

The current cache is in memory. Evicted or post-restart terrain must be recomputed deterministically. A persistent overview atlas is how the future full map can retain explored regions across long journeys and sessions without keeping all voxel data in RAM.



---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
