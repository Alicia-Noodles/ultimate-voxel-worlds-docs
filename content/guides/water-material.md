# Voxel water material

Open `/UltimateVoxelWorlds/Materials/MI_VoxelWater_Ocean` to tune the ocean. Its current parent is `/UltimateVoxelWorlds/Materials/M_VoxelWater_Stylized`, which uses Single Layer Water and world-space normals. The older `M_VoxelWater` and `MI_VoxelWater_Ocean_PreStylized` remain available.

The stylized material retains its existing water colours, depth-based scattering/absorption, shoreline foam, seabed caustics and filtered analytic calm-wave normals. The flow extension preserves those branches and material-instance overrides. It adds no vertex displacement, extra texture assets, dynamic material instances per cell, or per-frame CPU parameter updates.

## Directional motion

The fluid mesher now emits flow metadata on UV channel 1. Flowing cells with a stored cardinal direction animate their ripple shading and pattern/foam noise along that direction. Visible sides of falling cells animate downward. Stationary sources and ocean-reservoir cells keep the previous calm-wave animation.

Directions transform from chunk/object local space into world space. Animation phases use world positions so each chunk does not restart its own pattern. Phase coordinates use the raw direction rather than interpolated slope normals, avoiding position-dependent stretching on sloped tops. The analytic ripples retain screen-footprint/distance filtering. No sampled normal-map blending or WPO is introduced by this pass.

The instance exposes **07 Fluid Flow**:

- **Flow Animation Enabled**: 1 enables direction-aware shading; 0 uses the original calm branches.
- **Flow Animation Speed**: default 150, in world centimetres per second. Controls visual movement, independently of simulation update speed. Zero freezes the directional pattern.
- **Flow Pattern Scale**: default 400 cm. Controls directional ripple and moving pattern size.
- **Flow Ripple Strength**: default 1. Multiplies the existing Wave Normal Strength for flowing ripple normals; pattern movement can remain visible at strength zero.

Existing Wave Scale/Speed/Normal Strength/Fade Distance continue controlling the calm branch. Wave Normal Strength and Fade Distance also bound the directional normal detail. Existing source/ocean appearance is preserved when UV1 contains no valid flow metadata.

## Visible side faces

The material now has a separate **08 Water Sides** group. Previously vertical faces inherited the same low surface opacity as the top (the current ocean instance overrides it to about 0.064), while the original foam was mostly restricted to upward-facing surfaces. The new side coat adds visible colour and detail to thin water walls and falling faces.

- **Side Opacity** (default 0.45): minimum coat opacity on vertical faces. Raise this first if sides still look too clear. It never reduces the original opacity or raises it on horizontal top/bottom faces.
- **Side Tint**: colour of the vertical coat, initially blue/teal. Separate from Surface Tint and the water-volume scattering/absorption colours.
- **Side Detail Amount** (0.5): strength of band/streak colour variation. Zero removes this variation; side foam remains separately controlled.
- **Side Detail Scale** (160 cm): world-space pattern size. Larger values make broader details; the shader uses a minimum of 25 cm.
- **Side Detail Speed** (55 cm/s): visual side-pattern speed. Uses the stored flow direction where it lies along the face, with a downward fallback. Zero freezes the side pattern. This is independent of Flow Animation Speed and the fluid solver.
- **Side Foam Amount** (0.18): pale moving wisps on vertical faces. Zero removes these wisps; top shoreline foam uses its existing controls.
- **Side Roughness** (0.32): minimum side roughness, softening glassy reflections while preserving existing rougher shading.
- **Side Shadow Fill** (0.02): small colour/detail lift in shadow. Higher values can appear self-lit.

Side details use world-space analytic bands/streaks, with pixel-footprint filtering and no extra textures or vertex movement. A mask fades them out as the geometric normal approaches horizontal top/bottom surfaces. The existing top, normal, scattering, absorption and caustic branches remain connected. Descriptions were added to 44 current parameters, including the side and flow controls, to explain units and their effects in the material/instance UI.

This material-only update was recompiled and saved. It applies through the existing ocean instance without a C++ rebuild, restart or voxel regeneration. Its final viewport appearance has not been visually validated; tune Side Opacity, Side Tint and Side Detail Amount in the instance as needed.

## Mesh/material contract

Fluid UV0 retains its face texture coordinates. Vertex colour still carries the fluid definition's existing colour.

UV1 (`TextureCoordinate`, Coordinate Index **1**) is reserved for fluid flow:

| UV1 value | Meaning |
| --- | --- |
| X=0, Y=0 | Stationary/source cell, or a mesh without flow metadata |
| X=16 | +X |
| X=17 | -X |
| X=18 | +Y |
| X=19 | -Y |
| X=20 | +Z, reserved for future/custom upward flow |
| X=21 | -Z, falling |
| Y for directed cells | Compact cell level / 15 |

These directions are in voxel/chunk-local axes. The supplied graph decodes them and uses a Local-to-World vector transform. Metadata is constant across each face; simulation direction changes already mark affected water meshes dirty. The compact two-byte voxel representation is unchanged. The extra mesh UV stream increases fluid vertex memory, without adding per-voxel UObjects.

Other fluid materials, including the original sample cave-water material, need an equivalent decode/animation path or an instance of this parent to display directional motion. Do not use reserved UV1 as ordinary texture coordinates in a custom voxel-fluid material. Colours/opacity belong to fluid definitions and material instances, rather than this flow encoding.

## Applying the change

The parent material asset was edited, recompiled and saved through the connected editor. Its current ocean assignment remains `/Game/VoxelWorlds/DA_ocean` -> `MI_VoxelWater_Ocean`. No map, fluid definition or material-instance overrides were reassigned.

Rebuild/restart Unreal and regenerate the voxel meshes to supply the new UV1 data. The asset can be updated before the C++ rebuild: old meshes without metadata use the calm fallback.

For manual inspection, place a source on a ledge and watch the lower-level spread and falling sides. Check flows in different X/Y directions and across chunk boundaries. Ocean source cells should retain calm waves. Tune the four Flow controls on the ocean instance.

The material compilation and save succeeded during authoring. No C++ build, automation suite, PIE session, visual validation or performance capture was run. Visual speed is artistic, not conserved physical velocity. Directions are cardinal per cell; changes at turns can remain visible, and asynchronous mesh updates can temporarily retain an earlier direction.

`Plugins/UltimateVoxelWorlds/Scripts/AddFluidFlowMaterialTools.py` records the idempotent connected ProgrammaticToolset recipe for these graph edits. It is not standalone Unreal Python. A pre-edit material package copy is retained in `Saved/Recovery/FluidFlowShader_20261111/M_VoxelWater_Stylized.uasset`. The older `Scripts/BuildVoxelWaterMaterialTools.py` describes the original material, not the current stylized parent.

`Plugins/UltimateVoxelWorlds/Scripts/AddWaterSideMaterialTools.py` records the subsequent material-only side coat/detail and parameter-description extension. Its pre-edit package is in `Saved/Recovery/WaterSideMaterial_20261111/M_VoxelWater_Stylized.uasset`. Only the parent material was saved; current instance overrides, fluid definitions and map assets were not reassigned or saved.


---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
