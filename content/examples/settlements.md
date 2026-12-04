# Trees and a terrain-adaptive village

![Generated village showcase](../assets/village.png)

## Open the example

1. Enable **Show Plugin Content**.
2. Open `/UltimateVoxelWorlds/Samples/Settlements/L_TreesAndVillage`.
3. Select **Procedural Village** and click **Regenerate World**.
4. Repeat for **Procedural Mixed Trees**. These are separate bounded generation areas.

The village shape is `/UltimateVoxelWorlds/Features/Settlements/S_RusticVillage`.
It spans 91 × 91 voxels with 12 candidate buildings, roads, gardens, stalls and a well.
The flat showcase generated all 12; an inspected actual M_Test site generated nine.
Optional terrain checks can reject plots, so the count is not guaranteed everywhere.

## Make your own settlement

1. Duplicate the shape and open its visual designer. Group each building into a part.
2. Use **Rigid To Surface** for level buildings and **Conform Columns** for roads.
3. Enable **Fill Ground Gaps** for foundations. Only the initial support geometry
   extends down, rather than filling beneath roofs or leaves.
4. Mark buildings **Count For Surface Minimum**, make unsuitable plots optional,
   and set **Minimum Accepted Surface Parts** to reject undersized remnants.
5. Add the shape to the intended biome's **Features** array. Start with the shipped
   village's 256-voxel placement cell, 48-voxel inset and four-voxel local relief limit.
6. Compile/save the controlling mask, regenerate, and inspect sloping and shoreline sites.

Road terrain replacement applies at or below the original terrain column, keeping
above-ground structures intact. Player overrides are resolved after procedural features.
Use actor entries for your own interactive furniture; the example's furniture is decorative.

## Trees

![Generated mixed trees](../assets/trees.png)

Oak, birch, pine and mangrove shapes each contain six complete tree variations.
Use the designer to paint voxels or box-fill regions instead of entering coordinates.
Keep a complete trunk/crown in one variation when their shapes must stay connected.
See [tree assets and placement](../guides/trees-and-villages.md) and
[feature-shape API](../reference/runtime/vwvfeatureshapeasset.md).

These images are bounded native-generation SceneCaptures. Preview boundaries can
crop terrain and do not represent a streaming FPS benchmark.
