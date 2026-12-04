# Blocky volumetric clouds

`/UltimateVoxelWorlds/Materials/MI_BlockClouds` uses the native Unreal Volumetric Cloud renderer. The master `M_BlockClouds` quantizes a seeded field onto a square world-space grid, with a thin vertical layer and continuous wind drift. No cloud actors are spawned per block.

Assigned to the existing VolumetricCloud actor in `/Game/M_Test`.

Open the instance to adjust Coverage, Block Size, Cluster Size, Seed, Edge Softness, Cloud Colour, Density, and Wind. Distances in material parameters are centimetres. Wind is centimetres per second in world X/Y. Coverage zero removes clouds; higher values join clouds into larger patches. Edge Softness defaults to 800 cm and filters adjacent grid cells only near their boundaries to reduce temporal aliasing while retaining stepped rectangular patches.

Set height and thickness on the VolumetricCloud actor: Layer Bottom Altitude and Layer Height use kilometres. The material now follows the actor's normalized layer altitude directly, with a 5% density fade at the top and bottom. There is no separate material height to keep in sync. The shell follows planetary curvature; it is nearly flat over nearby patches.

Current quality uses View Sample Count Scale 4, shadow samples 0.5, and a 12 km tracing range. Hard volume edges still receive Unreal's temporal filtering and can soften or show sampling noise during motion. Very thin slabs need higher ray sampling. GPU performance and packaged runtime have not been benchmarked for this material.

To restore the original level clouds, assign `/Engine/EngineSky/VolumetricClouds/m_SimpleVolumetricCloud_Inst`, set Layer Bottom Altitude to 5 km, Layer Height to 10 km, Tracing Max Distance to 200 km, and View/Shadow Sample Count Scale to 1.

Authoring recipe: `Scripts/BuildBlockCloudMaterialTools.py` (ProgrammaticToolset script, expects the empty master plus Custom and VolumetricAdvancedMaterialOutput nodes).


---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
