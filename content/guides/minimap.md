# Surface minimap

The minimap reads the same immutable terrain tiles and connected liquid-biome data used by voxel generation. It does not load extra voxel chunks, create meshes, use a scene capture, or regenerate terrain. It displays the procedural surface: biome preview colors, fluid debug colors and optional height shading. Unknown water connectivity stays unknown.

## Add the shipped widget

After building and reopening Unreal:

1. Enable **Show Plugin Content** in Content Browser.
2. Open `/UltimateVoxelWorlds/Samples/Minimap/WBP_VWVMinimap`.
3. In your local Player Controller Blueprint, use **Begin Play → Is Local Controller → Create Widget** (class `WBP_VWVMinimap`, Owning Player = self) **→ Add to Viewport**.
4. Start your existing voxel world normally. The map waits for its generation snapshot; it never triggers world regeneration itself.

The widget is a Blueprint child of `CommonUserWidget`. The map is north-up: voxel +X at the top, +Y to the right. A gold player arrow rotates with the pawn. The sample is 256×256 at the top-right with 20-pixel margins. It does not capture mouse input. Its Designer and graphs are fully editable; no native widget subclass is used.

The widget creates/reuses one non-replicated `VWVMinimapComponent` on its owning local Player Controller. Nothing needs to be added to the world actor or character for this sample. For custom layouts, use the component's `Get Map Texture`, `World To Map`, `Get Player Marker Offset`, and `Get Player Heading` Blueprint helpers.

## Configure

Select the component on your controller during PIE, or add a `VWVMinimapComponent` to your own Blueprint and set defaults:

- **Voxel World**: explicit provider if your level has multiple voxel worlds; otherwise the first available world actor is used.
- **Follow Actor**: optional target. By default the owning controller's current pawn is followed, including after possession changes.
- **Follow Player**: disable for a fixed/panned view; set **Map Center World**.
- **Resolution**: texture pixels per side, default 256.
- **Voxels Per Pixel**: zoom; 1 shows 256×256 voxels at the default resolution. Increasing it zooms out.
- **Update Interval**: default 0.1 seconds. Player marker movement/heading are updated by Blueprint independently.
- **Height Shading**: elevation tint strength; zero uses flat biome colors.
- **Unknown Color**: missing/pending areas.
- **Tiles Per Update**: maximum newly processed 32×32 raster tiles per job, default 8.
- **New Requests Per Update**: maximum missing-data tile request groups, default 2.
- **Pause New Requests While Streaming**: enabled. Cached terrain can still be drawn, but new map-only terrain/water requests yield to chunk generation and mesh work.
- **Raster Cache MB**: default 16; recently used color tiles remain when voxel chunks unload.
- **Max Visible Tiles**: default 1024. Extreme zoom is bounded to the central tile window; outer pixels remain unknown. Higher-level coarse map tiles are future work.

After changing palette/shading settings, call **Refresh Map**. Seed/settings regeneration changes the world-map revision and automatically discards stale results and raster tiles. The cache is runtime memory, not a persistent saved atlas. Changing the visible window or zoom reuses existing raster tiles. A future full-screen map can use the same component/cache with a different center and zoom.

## Implementation and limits

Map raster/composition jobs run at low thread-pool priority and use only native snapshots. UObject and texture operations stay on the game thread. Texture storage is reused and updated with texture regions; unchanged frames are not uploaded. Stationary completed views do not keep rebuilding. Missing data is retried at bounded intervals and unresolved water is not rendered as invented dry land.

This initial map does not show player block edits, buildings, dynamic fluid changes, cave interiors, decorations, saved discovery/fog, multiplayer markers or a disk cache. Add these as independent overlays rather than forcing base terrain regeneration. Each client builds its own local map from its existing world configuration; pixel textures are not replicated.

If the example asset is missing, the editor helper `VWVMinimapExampleBuilder.CreateMinimapExample` creates it. It refuses to replace an existing sample asset. It can be called from an Editor Utility Blueprint; the Python equivalent is `unreal.VWVMinimapExampleBuilder.create_minimap_example()` when Python Editor Scripting is enabled.


---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
