# Caves, underground biomes and ores

1. Open `/UltimateVoxelWorlds/Samples/Underground/L_UndergroundShowcase`.
2. Select **Procedural Underground World** and regenerate. The render-only cutaway
   exposes generated terrain without deleting voxels or save data.
3. Duplicate `DA_UndergroundWorld` and its graphs into your project for changes.

## Shape the network

Create a **Voxel Cave Graph**. Connect **World Position 3D** into **Tunnel Network**
and **Large Chamber**, combine with **Smooth Union**, and connect **Cave Output**.
Assign it to an enabled cave layer on the generation profile.

The continuous field convention is **≤ 0 carves air; > 0 retains rock**. Add shafts,
ravines, depth masks and 3D domain warp before the final output. Surface protection
and minimum depth control whether entrances can reach daylight. Neighboring regional
connections are deterministic; globally connected infinite caves are not guaranteed.

## Select underground biomes

Use a World Graph with **Underground Biomes** domain. Connect biome references and
independent 3D/depth masks to **Biomes Output**, including its fallback. The surface
biome remains independent. A lush surface indicator should share a region mask;
it should not require underground chunks to be loaded.

## Add mineable deposits

On a Block Distribution Graph, add **Ore Replacement** rules. Choose a registered
ore block, eligible host blocks and elevation/depth bounds. Tune the regional
**Vein** or **Cluster**, or supply an **Ore**-domain field graph.

The first eligible rule wins. Ore replaces resolved solid hosts and does not fill
cave air. Use feature shapes for crystals/geodes that intentionally extend into air.
See [full underground authoring](../guides/underground.md) for cave attachments,
water rules, limits and exact generation precedence.
