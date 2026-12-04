# Pink Blossom Grove

Copyright 2026 ParallelBeamStudio. All Rights Reserved.

A graph-selected temperate woodland with rose-pink grass, pale pink blossom
canopies and ordinary dirt/stone below. All new assets and authoring scripts are
inside UltimateVoxelWorlds. It has no Ultimate Survival Core dependency.

## Assets

- Biome: `/UltimateVoxelWorlds/Biomes/B_PinkBlossomGrove`.
- Grass block, stable ID `PinkGrass`: `/UltimateVoxelWorlds/Blocks/PinkGrove/DA_PinkGrass`.
- Leaves, stable ID `PinkBlossomLeaves`: `/UltimateVoxelWorlds/Blocks/PinkGrove/DA_PinkBlossomLeaves`.
- Tree: `/UltimateVoxelWorlds/Features/PinkGrove/S_PinkBlossomTree`.
- Materials: `/UltimateVoxelWorlds/Materials/PinkGrove`.
- Mesh-decoration presets: `/UltimateVoxelWorlds/Decorations/PinkGrove`.
- World graph: `/UltimateVoxelWorlds/Demo/World/G_CompactBiomeWorld_PinkGrove`.

The tree contains six complete connected variations. It reuses the existing
feature designer, deterministic placement and cross-chunk voxel path. Dark wood
uses the original Wood block. Grass tufts and leaf-volume meshes reuse the shipped
meshes, placement settings and growth behavior with separate pink materials.
Original green materials, presets, biomes and the verified world graphs are retained.

## See it

Open `/UltimateVoxelWorlds/Maps/M_Test`, select its voxel world actor and choose
**Regenerate World**, or start a fresh PIE session. The included compact profile
now references the PinkGrove graph. The development M_Test profile's existing graph
reference was also updated; no new `/Game` content was created.

For seed 43, a graph sample near voxel XY `(16,0)` selects Pink Blossom Grove.
A bounded actual-world render around that location contained 3,938 pink surface
voxels and 1,913 sampled blossom-leaf voxels in 25 generated chunks. These coordinates
are voxels, not Unreal centimetres; apply the actor's voxel size and transform.

Existing chunks must regenerate to use changed generation assets. Player overrides
remain authoritative. Peers need the matching new assets/configuration for multiplayer.

## Placement and customization

The graph replaces selected **Forest** branches with Pink Blossom Grove. A seeded
Perlin field uses frequency `0.006`, seed offset `1741` and a threshold of `0.1`.
Lower the threshold for more groves; raise it for fewer. Increase frequency for
smaller regions. The categorical mask avoids splitting one forest weight into two
smaller weights that could accidentally promote ocean or another neighboring biome.
Existing profile transition widths still blend biome terrain and surface blocks.

The biome inherits Forest terrain and deep/subsurface palettes. It supplies its own
Pink Grass surface and tree rule: density `0.68`, placement cell size `16`, inset
`4`, complete cave-support requirement, and biome-preference mode. It does not
contain village or liquid generation rules. Edit the DA or duplicate it for variants.

Pink Grass top/side instances expose the source material's color parameters.
Pink leaf and decoration parent materials expose **PinkShadow** / **PinkHighlight**
while retaining source texture, opacity and movement logic. Bottom faces use the
existing dirt material.

## Checks and limits

The executed graph check sampled 4,225 signed XY positions, repeated seed 43 exactly,
observed different layouts with seed 44, and checked preservation of other biome
weights and the fallback height output. All six authored tree variants passed a
face-neighbor connectivity check. A dependency traversal found no `/Game` or
Survival-plugin dependencies in the new content. The original compact graph's
file hash was unchanged.

Actual terrain and trees were generated and captured through the normal runtime
path in an offscreen editor preview. This was not PIE owner acceptance, a packaged
build or a new FPS/multiplayer benchmark. No native classes were changed or rebuilt.
Existing navigation empty-bounds warnings appeared during preview generation.

Authoring/inspection tools live in `Scripts/CreatePinkGrove.py` and
`Scripts/PinkGrove`. Local reports and the preview image are under
`Intermediate/PinkGrove` inside the plugin; Intermediate is not distribution content.


---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
