# Graph-driven biome selection

Biome selection now belongs to the existing **Voxel World Graph**. It has a separate **Biomes Output** alongside **Terrain Height Output**. The runtime compiler and editor are shared with terrain, mask, block-weight and water graphs.

## Authoring

1. Open or create a Voxel World Graph. Keep its height network if needed.
2. Add **Biome** nodes and assign enabled Biome Data Assets with unique Biome IDs.
3. Add **Blend Biomes**: A and B accept biome branches; Alpha accepts a scalar mask. Alpha 0 selects A; 1 selects B. Nest blends for more complex layouts.
4. Connect the final branch to one **Biomes Output**. Assign the output's **Biome** property as the explicit fallback when all masks are zero.
5. Compile and save. Assign the graph to the generation profile's **World Graph** property (`BaseTerrainGraph` in C++/Python), then **Regenerate World** on the actor.

For the requested ocean/land example, feed World Position into noise, remap its signed -1..1 values to 0..1, then use Noise Threshold at 0.5. Connect Land to Blend A, Ocean to Blend B, and the threshold to Alpha. Upper values select Ocean. A liquid biome still needs Is Liquid Biome, its Liquid Fluid and floor block, terrain below Sea Level, and Generate Liquid Biomes enabled on the profile.

**Combine Biomes** adds masked branches, merging repeated references to the same DA. Each **Biome** node has an optional scalar Mask, default 1. Output weights are normalized. The highest weight selects the column's biome; exact ties use the stable Biome ID. Profile array order does not control graph selection. Nested blend order is explicit graph logic and does affect the result.

## Textures and masks

**Texture Mask** bakes the selected imported texture channel into cooked CPU samples on Compile. Set world origin and size in voxel XY, and select clamp or tile. A connected vector input can come from Domain Warp. Sampling is bilinear and supports negative coordinates. Masks used as numeric data should normally have sRGB disabled on the source texture. Recompile after modifying a source image.

Each baked mask is bounded to 1024 samples per axis, with at most 16 unique texture/channel resources per graph. Higher-resolution sources are downsampled. Runtime jobs share immutable pixels; they do not read texture UObjects, render targets or GPU resources. Imported source pixels are required.

## Terrain, blocks, features and liquids

Biome DAs still provide terrain graphs, height modifiers/multipliers/offsets, block distributions, features, colors and liquid definitions. The profile's existing default and per-pair terrain transition widths remain in control of terrain borders. Surface block blending uses its independent pair width and patch size. Hard 0/1 graph masks still receive terrain and block transition bands. Interiors retain their own biome terrain.

Graph borders are found through a bounded local eight-direction search, refined to voxel precision; no world flood fill or neighbor-chunk dependency is introduced. Distance is approximate, especially around tiny islands, very intricate masks, and multi-biome junctions. Search reach is capped at 2048 voxels. Avoid biome regions narrower than the intended transition width. Repeated column samples are cached within chunk generation tasks.

Automatic temperature, moisture, continentalness, region-scale, neighbor-affinity, selection-weight and profile boundary-warp preferences no longer affect biome selection. Their serialized fields remain for asset compatibility and are hidden from authoring. Existing climate source nodes and explicit feature environmental requirements remain available; they affect generation only when used explicitly. Coast-distance feature filters now use the bounded liquid-biome shoreline model described in [shoreline and underwater block authoring](shorelines.md).

References are collected automatically from the compiled graph. There is no second editable profile biome list to maintain. A profile graph takes precedence over the actor graph. Old profiles without a compiled Biomes Output use the first enabled entry of their serialized legacy list everywhere until migrated; the old climate-scoring layout is deliberately not reproduced.

## Visualizers

Open **Biome Visualizer** from the World Graph toolbar or Window menu. Set a seed and scale, then Regenerate. Wheel zooms, dragging pans, and the legend uses DA colors. Soft graph weights mix the map colors; runtime biome identity uses the dominant weight. Map generation runs on a worker with cancellation and stale-result rejection.

The graph's **3D Terrain Preview** shows biome terrain and DA colors, using the default eight-voxel transition width. It does not have a profile context, so use the profile's **Vertical Block Cross Section** and actual generated world to inspect custom pair widths and liquids. Both profile previews now use graph selection too. The existing 3D terrain preview remains bounded and synchronous.

## Bundled example

The portable demonstration uses:

- `/UltimateVoxelWorlds/Demo/World/G_CompactBiomeWorld`
- `/UltimateVoxelWorlds/Demo/World/DA_CompactBiomeProfile`
- `/UltimateVoxelWorlds/Maps/M_Test`

Duplicate the graph and profile into your project before changing their biome layout. The graph references the included biome Data Assets and uses nested noise masks to combine land, mountains, coast and ocean. The map generates real voxel terrain and water.

`UVWVWorldGraphFactory::AddBiomeBranches` can also add these starter branches to an existing editable graph without replacing its height network. It refuses graphs that already have a Biomes Output. Invalid or disabled DAs, duplicate IDs, cycles, incompatible pins, multiple final outputs, and final-terrain/water dependencies in biome selection are rejected by the compiler. Unconnected work that does not feed an output is ignored.



---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
