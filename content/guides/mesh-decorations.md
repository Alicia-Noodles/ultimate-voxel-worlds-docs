# HISM mesh decorations

Grass tufts, leaf litter, pebbles and similar visual details use ordinary static meshes rendered by Unreal HISM components. Nanite, Landscape, PCG, and Actor Foliage are not required. Decorations do not occupy voxel cells and have no collision, navigation contribution or individual ticks. Existing voxel structure features still work as before.

## Authoring

1. Create a Data Asset of class **VWV Mesh Decoration Preset**. Assign a stable Decoration ID and add weighted mesh variants. Author meshes in cm with their attachment pivot at the base, growing along local +Z. An optional material override replaces slot zero only.
2. Open the supporting **Block Definition**, expand **Features > Mesh Decorations > Decorations**, and add the preset. Separate presets can layer grass, fallen leaves and small stones on the same block. Assignment follows the block ID, including blocks chosen by distribution graphs and placed by players.
3. Configure Density (chance per candidate), Candidates Per Face, allowed top/side/bottom faces, random scale, rotation and inset. Scale With Voxel Size treats the mesh as authored for a 100 cm voxel. By default underwater faces are excluded. Side and ceiling attachments align local +Z with the outward face normal when Align To Face is enabled.
4. A surface biome's **Features > Mesh Decorations > Block Decoration Overrides** can replace a block's preset list. An empty list suppresses decoration on that block in that biome. These overrides use the surface biome of the XY column, including at underground elevations; underground selection-specific overrides are not implemented. Use underground block palettes for cave-specific decorations.
5. Select the world actor and click **Regenerate World**. The regular actor editor preview and PIE generate the same placements. The graph/profile lightweight 3D height previews do not render mesh decorations.

For block-based behavior the preset list is beside the block's material settings; arbitrary GPU material graphs are not sampled for placement. Mesh materials can use normal Unreal wind/WPO, PerInstanceRandom and PerInstanceFadeAmount. HISM wind does not require updating instance transforms. Set appropriate WPO bounds in production materials/meshes to avoid wind culling artifacts.

Enable **Placement > Once Per Block (Centered)** for a single centered decoration
instead of scattered face candidates. It makes one Density attempt per eligible
block and attaches the mesh at the exact center of its top face, plus
Surface Offset. Density 1 gives one instance per eligible block, subject to the
existing chunk instance budget. Candidates Per Face, top/side/bottom selection and
Edge Inset are ignored and disabled in the preset UI while this option is enabled.
Mesh variants, random scale/rotation and underwater restrictions still apply.
Face exposure is not required: lower canopy blocks and fully enclosed matching
voxels also receive an attempt. Placement runs once per voxel, outside the face
loop, so multiple visible faces never duplicate a centered instance. The existing
top-center anchor and offset remain unchanged. There is no extra exposure option.
The default is off, preserving existing per-face presets. Regenerate after changing the option. The one-instance limit
is per preset; different presets can still decorate the same block together.

The supplied grass material includes anchored grow-in. **GrowthDuration** defaults to 0.35 seconds; **GrowthEnabled** is 1 (set to 0 for immediate full height). Per-instance custom data slot **0** is reserved for its birth time, written once when a HISM instance is added. The material smoothly raises mesh-local Z from 2% to full height and scales wind with growth; roots stay fixed. Existing instances retain their timestamp through edits and swap removals, so they do not regrow with neighboring additions. Animation runs in the shader, with no per-tuft ticking. It starts when the instance is committed, after any generation/mesh queue delay. Ordinary mesh previews or materials without this data render fully grown. In Play it follows game time/pause; realtime editor viewports use app time. Non-realtime clock mismatches show fully grown grass.

## Budgets and streaming

World Actor > **World > Mesh Decorations** exposes Enable Mesh Decorations, Max Decoration Instances Per Chunk (default 2048), and Decoration Builds Per Tick (default 1). Placement shares existing background mesh jobs, immutable snapshots, generation epochs and stale-edit rejection. Face-based presets sample eligible exposed real faces; centered presets sample matching voxels independently of exposure. A cutaway does not create face decorations on artificial faces. The source voxel's chunk owns the instances, including at negative coordinates and vertical boundaries. Centered placement can include more voxels than before, so the existing per-chunk cap may need adjustment for dense leaf volumes.

Each chunk batches matching mesh/material/cull/shadow settings into a HISM component. Instance transforms are relative to the chunk and follow actor transforms. HISM trees are built asynchronously after batched additions. No arbitrary shader readback, per-plant traces, Actors, or ticking are used. No preset references means no decoration sampling jobs or components. The terrain mesh radius also limits decoration components. Preset End Cull Distance controls instance visibility in world cm; Start Cull Distance is useful only with material PerInstanceFadeAmount fading.

Mining, placing solids, or editing static water immediately removes only instances attached to the edited block or its affected exposed faces, including across chunk boundaries. Unrelated instances and their HISM components stay visible. Completed mesh jobs reconcile stable instance keys, removing obsolete tufts and adding newly eligible ones to the existing components. Newly exposed grass can appear after the asynchronous rebuild; the rest of the chunk does not disappear. Terrain collision and persistent edits remain independent. Chunk unloading, regeneration, and Clear Generated World release all corresponding components and pending batches. The per-chunk cap is a safety budget, not a distribution feature: reaching it truncates deterministic voxel traversal, so lower density/candidates if partial coverage appears.

## Original example assets

Open the bundled `/UltimateVoxelWorlds/Samples/MeshDecorations/L_MeshDecorationShowcase` map. Its existing grass, leaf-litter and pebble assets can be inspected and reused directly; assign their presets to your own block definitions or biome overrides. The original content-authoring script is a development utility and is not required to use these assets.

Enable **Show Plugin Content** to find the samples. Open the showcase map, select **HISM Meadow - select and Regenerate World**, and click Regenerate World. PIE also generates it through the regular world actor. The sample map is a procedural meadow, not manually placed grass. To use the supplied meshes in an existing world, add `DA_GrassTufts`, `DA_LeafLitter`, and/or `DA_SmallStones` from its Presets folder to the desired block DA, then regenerate. The utility does not modify your existing world or block assets.

The example assets are supplied in this checkout. Grass clumps have 15 triangles each, leaf litter 4, and pebbles 12. They were saved, reloaded and inspected; Nanite is disabled on the grass example. Grass material compilation and its mesh thumbnail were verified in the interactive editor. Actual world appearance and GPU frame-time still require visual profiling after loading the new module.

No Nanite meshes, textures, external art packs, or advanced grass interaction are needed. Dense grass still needs appropriate cull distances, material/triangle costs and shadow settings; shadow casting defaults off. Keep meshes small enough for their supporting faces: placement verifies the neighboring voxel is empty, not the entire bounding volume of a large or tall mesh. Use the existing voxel structure placement rules for larger formations.



---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
