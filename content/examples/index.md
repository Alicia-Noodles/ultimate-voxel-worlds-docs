# Working examples

These examples use the real graph, block and feature assets. They do not require
manually placed meshes to imitate procedural terrain.

| Example | Map / guide | Result |
| --- | --- | --- |
| Complete voxel world | `/UltimateVoxelWorlds/Maps/M_Test` · [start](../guides/getting-started.md) | Surface biomes, caves, ores, water and editable chunks |
| Trees and terrain-adaptive village | `/UltimateVoxelWorlds/Samples/Settlements/L_TreesAndVillage` · [recipe](settlements.md) | Bounded procedural tree and village previews |
| Underground world | `/UltimateVoxelWorlds/Samples/Underground/L_UndergroundShowcase` · [recipe](underground.md) | Cave layers, palettes, deposits and formations |
| Fluid editing | [Water and lava](fluids.md) | Source placement, flow and configurable reactions |
| Multiplayer editing | [Owned component wiring](multiplayer.md) | Requests, authoritative decisions and reconciliation |
| Save / restore | [Sparse changes](saving.md) | Voxel/fluid overrides and actor tombstones |
| Surface minimap | `/UltimateVoxelWorlds/Samples/Minimap/WBP_VWVMinimap` · [guide](../guides/minimap.md) | Blueprint widget backed by shared terrain tiles |

After changing generation assets, compile/save the graph and regenerate the world.
Duplicate shipped assets into your project before experimenting. Existing player
overrides take precedence over regenerated procedural blocks.
