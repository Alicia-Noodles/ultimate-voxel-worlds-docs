# Trees and villages

The active oak, birch, pine and mangrove shapes each contain six deterministic variations. The December 4 revision uses continuous compact voxel crowns, covered branch tips, tapered pine foliage and shorter grounded mangrove roots. Birch has a separate pale procedural bark block (`BirchLog`). Existing leaf materials and decoration presets are retained. Shape selection remains part of the normal cross-chunk voxel feature pass.

## Inspect and customize

- Oak: `/UltimateVoxelWorlds/Features/S_OakTree`.
- Birch: `/UltimateVoxelWorlds/Features/DA_BirchTreeShape`.
- Pine: `/UltimateVoxelWorlds/Features/S_Conifer`.
- Mangrove: `/UltimateVoxelWorlds/Features/S_MangroveTree`.
- Village: `/UltimateVoxelWorlds/Features/Settlements/S_RusticVillage`.

The corresponding Oak/Pine/Mangrove `DA_*TreeShape` authoring assets also contain the improved shapes. Double-click a shape to use the existing block designer. Each tree variation contains a complete connected trunk/branch/canopy layout so independently selected parts cannot leave a crown detached from its trunk.

The village spans 91 voxels and has 12 independently fitted building candidates: nine cottages, an inn, workshop and town hall. It also includes a road loop and connecting lanes, two gardens, two market stalls and a capped well. At least eight buildings must fit; unsuitable optional plots are skipped. Its voxel furniture is decorative. NPCs, door interaction, functional crops, beds and storage are not included in this example. Add your own actor entries through the existing shape-actor authoring system for gameplay objects; the voxel plugin has no survival-plugin dependency.

## Placement

`B_Plains` references the village through its existing Features array. Its placement graph selects broad settlement regions; the complementary plains decoration mask leaves those regions open. Terrain and biome-selection graphs are unchanged.

The village rule uses a 160-voxel cell, 48-voxel cell inset, density 1.0, maximum local building relief of six voxels and matching-biome support. Its updated region mask permits more candidate areas; the complementary plains vegetation mask retains a clearing buffer. The demo's minimum elevation is 22 voxels, above its sea level of 20; adjust this authored requirement if using a different sea level. Generation also checks cave support and the authored region mask, so density is not a guaranteed village count.

The well is optional. A cave opening beneath this decorative part previously rejected a complete village even when ten building plots passed. The eight-building minimum, per-building support and biome checks remain enabled; an unsupported well is skipped rather than placed over the opening. Roads remain required.

Surface feature settings:

- **Placement Cell Inset:** constrains the random anchor to the cell interior. An inset at least as large as the structure's XY radius keeps structures from adjacent cells apart.
- **Maximum Surface Relief:** rejects bases exceeding this height difference in voxels and anchors accepted structures above their highest supporting column. `-1` preserves the original anchor-height behavior; `0` requires a flat base.
- **Require Matching Surface Biome:** checks the dominant biome at each lowest-layer support column.
- **Minimum Surface Support Fraction:** controls how many lowest-layer supports must survive cave carving. Trees retain the default `1.0`. The village uses `0.75` so connected foundations can bridge small cave openings; wholly unsupported sites are rejected.

Terrain-adaptive parts use **Rigid To Surface** for buildings and **Conform Columns** for roads. A building stays level above its own support footprint; roads follow each local column and replace the procedural surface. Buildings/paths retain authored horizontal layout. Mark buildings as **Count For Surface Minimum**, enable **Optional Surface Part** to skip unsuitable plots, and use **Minimum Accepted Surface Parts** on the shape to prevent undersized remnants. **Surface Anchor** supplies the XY ground reference for actor-only parts. Ordinary tree parts retain **Authored** mode. Cave attachments keep authored offsets. Terrain-adaptive building supports use geometry at or below local Z=0; legacy authored parts retain their lowest-layer rule. **Fill Ground Gaps** extends those foundations toward the terrain, rather than filling beneath roofs or leaves. All checks use deterministic world fields across chunk boundaries. Player voxel edits are still applied after procedural generation.

Regenerate existing editor terrain after modifying the assets. Existing generated chunks do not automatically change because a shape asset was saved.

## Example

Open `/UltimateVoxelWorlds/Samples/Settlements/L_TreesAndVillage`. Select the **Procedural Village** and **Procedural Mixed Trees** actors and use **Regenerate World**. The map contains two bounded generation areas, not manually assembled buildings or tree actors. Chunk-preview edges can crop features that continue outside the inspected region.

For M_Test seed 43 with the December 4 assets, actual generated chunks contained ten village buildings near voxel anchor `(-108,-232,31)` across an 81-chunk inspection. The flat showcase generated all 12 buildings. The tree showcase now separates the four species across a 49-chunk preview so trees are not clipped by the earlier small inspection boundary. These are voxel coordinates, not Unreal centimeters; account for the world actor's transform and voxel size when teleporting.



---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
