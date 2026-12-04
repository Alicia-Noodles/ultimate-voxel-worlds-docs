# Shared block material and imported texture sets

Copyright 2026 ParallelBeamStudio. All Rights Reserved.

## Assets

- Master: `/UltimateVoxelWorlds/Materials/Blocks/M_VWVBlockMaster`.
- Block-face instances: `/UltimateVoxelWorlds/Materials/Blocks/Instances/MI_<SetName>`.
- Optional POM example: `/UltimateVoxelWorlds/Materials/Blocks/Examples/MI_Stone_POM`.
- Imported texture copies: `/UltimateVoxelWorlds/Textures/BlockSets256/<SetName>`.
- Reimport PNG sources: plugin `Resources/BlockTextures256/<SetName>`.

The 50 imported texture sets supply 203 texture assets. One master serves all
46 unique plugin block definitions, including underground and decoration sample
blocks. Existing block IDs, solid/collision flags and decoration assignments are
preserved. Original materials and project texture imports are retained.

Grass uses separate top/side instances and dirt below. Pink Grass uses its matching
pink top/side sets. Oak and birch use bark on sides and end-grain textures on top
and bottom. Cactus likewise uses its side and top textures. Other blocks use their
matching set on all faces. Unused imported sets have instances ready for custom blocks;
creating those instances does not register new voxel block definitions.

## Texture inputs

| Parameter | Content | Settings |
| --- | --- | --- |
| BaseColorTexture | Painted surface color | sRGB on |
| NormalTexture | DirectX tangent-space normals | Normal-map compression, sRGB off |
| ORMTexture | R: ambient occlusion, G: roughness, B: metallic | Masks compression, sRGB off |
| HeightTexture | Grayscale surface height | Grayscale compression, sRGB off |
| EmissiveTexture | Optional emission map | sRGB on; UseEmissive enables the branch |

Redstone Ore, Crystal and Deep Echo use their imported emissive maps. `Tint`,
`NormalStrength`, `AOIntensity`, `RoughnessScale` and `MetallicScale` expose shared
controls. `UVScale=1` retains one texture repeat per voxel face; greedy-meshed faces
continue repeating instead of stretching one texture over the whole merged face.

Ice and the prepared Glass instance override the parent's blend mode to translucent,
with two-sided rendering and configurable `Opacity`. The master remains opaque by
default. The specialized fluid shaders and animated decoration materials retain their
own rendering paths; this master replaces voxel-block face materials.

## Optional Parallax Occlusion Mapping

Open a block-face instance, enable **UsePOM**, and adjust:

- **HeightRatio**: default `0.025`; larger values make the apparent surface relief deeper.
- **POMMinSteps / POMMaxSteps**: defaults `8 / 24`. More samples cost more GPU time.
- **POMFadeStart / POMFadeEnd**: defaults `700 / 1600` Unreal centimetres from the camera.
- **HeightChannel**: RGB channel selector; imported maps use red `(1,0,0)`.

The master reuses Unreal's `ParallaxOcclusionMapping` material function, with its
height texture object and ray-marched UVs. It does not use a simple Bump Offset.
POM is off on the ordinary block instances. `MI_Stone_POM` is an enabled example;
assign it to a duplicate Stone block or a test mesh to inspect the option.

Distance fade reduces relief and sampling steps. The static **UsePOM=false** branch
removes the POM path; fading its depth to zero is not equivalent to compiling it out.
Use POM selectively for nearby surfaces, particularly in large streamed worlds.
Large height ratios and grazing views can reveal artifacts around cube edges.

This implementation offsets texture sampling only. Pixel Depth Offset is not bound
in the generated master, so depth/shadow rendering follows the real block surfaces.
It does not move vertices, alter block picking/collision, or create physical crevices.

## Update the world

Regenerate the voxel world or restart PIE after changing block materials. Opening
the master lets you edit every block's shared shading; editing an individual instance
changes that texture set. Keep saved block IDs unchanged when making visual changes.

## Executed checks

Saved assignments were checked for all 46 blocks and their 138 top/side/bottom
slots, with unchanged block identity and solid/collision flags. All 50 material
instances share the master. Texture color-space settings, portable source PNGs,
POM defaults and emissive switches were checked. The material/texture dependency
traversal found no project `/Game` or Survival-plugin dependencies.

The updated voxel world and an isolated POM-enabled Stone cube were rendered
offscreen using D3D12/SM6. This is a shader/visual check, not an FPS benchmark,
packaged build, multiplayer test or owner visual acceptance. Local reports and
captures are in plugin `Intermediate/BlockMaterials`; asset backups are there too.


---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
