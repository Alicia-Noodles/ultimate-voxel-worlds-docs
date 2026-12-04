# Getting started

Copyright 2026 ParallelBeamStudio. All Rights Reserved.

## Requirements

The initial release targets Windows 64-bit and Unreal Engine 5.8; the development and validation engine is UE 5.8.2. Opening the Blueprint-only demo with matching prebuilt editor binaries needs no native host module. Rebuilding or packaging a game with code plugins may require the Unreal-supported C++ toolchain and Windows SDK. ProceduralMeshComponent and CommonUI are bundled Unreal plugins and are declared dependencies. Ultimate Survival Core and CRPGInventory are not required.

## Open the included world

1. Install `UltimateVoxelWorlds` under your project's `Plugins` directory, or install the Fab engine plugin. Enable it and restart Unreal when prompted.
   In **Project Settings → Engine → General Settings**, use **CommonGameViewportClient** as the Game Viewport Client Class, or derive your existing viewport client from it. CommonUI requires this for input routing; the supplied demo project is already configured.
2. Enable **Show Plugin Content** in the Content Browser settings.
3. Open `/UltimateVoxelWorlds/Maps/M_Playground`.
4. Press **Play**. Terrain generation and startup preload are enabled on the world actor. The example has a flying Blueprint pawn, so you can inspect the terrain without a character or swimming implementation.
5. To inspect terrain without Play, select the **VWVWorldActor**, then click **Regenerate World**. Preview components are transient and are regenerated after reopening a map.

The demo is a plugin-local copy of the development test map. Its terrain, biome layout, caves, ores, water, sky and post-process configuration are included. Survival-specific chests/workbenches are excluded because they belong to a different product. The original project test map is not deleted by release preparation.

The optional underground authoring example is `/UltimateVoxelWorlds/Samples/Underground/L_UndergroundShowcase`, using `DA_UndergroundWorld` and `Graphs/G_UndergroundExampleSurface` in that folder. Select its world actor and regenerate to inspect its cutaway. This is an additional example; the main starting map is `M_Playground`; the original `M_Test` remains included.

### Demo controls

| Input | Action |
|---|---|
| Mouse | Look |
| W / A / S / D | Fly horizontally |
| E / Q | Fly up / down |
| Tab | Open the block and liquid palette |
| Right mouse | Place the selected block or liquid |
| F | Toggle the camera-mounted torch |
| Left mouse | Remove the picked solid block or fluid |

The initial flying-pawn example demonstrates standalone edits. For multiplayer player input, use the owned editing component described in [Integration](integration.md). World generation and the network API are separate from this sample input wiring.

## Change the world

The demo world actor references `/UltimateVoxelWorlds/Demo/World/DA_CompactBiomeProfile` and `/UltimateVoxelWorlds/Demo/World/G_CompactBiomeWorld_PinkGrove`. Duplicate these before authoring your own version.

- **Seed:** change World Seed on the actor with Override Profile Seed enabled, or change the profile seed and disable that override. Regenerate.
- **Biome regions:** edit the graph's noise/mask/biome nodes leading to **Biomes Output**. Each Biome node references a biome Data Asset. Height output is separate from biome selection. Compile, save, then regenerate.
- **Terrain shape:** change a biome's terrain graph or the profile's fallback graph. Transition widths blend neighboring terrain; changing the graph's spatial frequencies changes region sizes.
- **Surface blocks:** assign the biome's surface/subsurface/deep definitions, or its block-distribution assets. A block's top, side and bottom material overrides control face appearance independently.
- **Water:** liquid biome definitions select the fluid and underwater floor palette. Sea level belongs to the generation profile. Unknown bounded ocean/cave connectivity is reported as pending instead of being guessed dry.
- **Caves and ores:** use the profile's cave layers and independent underground biome graph. Underground biomes reference cave palettes, ore distribution and existing feature shapes. See [Milestone 3 authoring](underground.md).
- **Trees and structures:** add feature placements to biome assets and reference feature shape Data Assets. Double-click a shape to use its visual block-editing designer. Cave floor/wall/ceiling rules use the same placement system.
- **Mesh decorations:** assign mesh decoration presets to blocks or biome overrides. These use batched instances; they are distinct from solid voxel structures.

Graph and Data Asset edits rebuild native generation snapshots when the world regenerates. Editing an asset does not rewrite a saved player's existing block/fluid overrides.

## Streaming and startup

Chunks have true X/Y/Z coordinates. Horizontal and vertical radii, mesh/collision reach, generation workers and integration budgets are exposed on the world actor. Large radii and very tall chunks consume substantially more memory and startup work.

For a grounded player, bind **On Terrain Preload Completed** before starting preload, then choose a safe grounded spawn and possess your character. The returned location is the requested preload anchor, not a verified dry floor or capsule-clear spawn. Also handle failure/cancellation. The example flying pawn does not implement a character spawning framework. See [Startup preload](startup-preload.md).

Terrain readiness does not require every deep cave-water proof to complete unless **Wait For Preload Cave Water** is enabled. Pending cave-water follow-ups reuse resident data and back off when they make no progress. **Ocean Cave Retry Interval**, **Ocean Cave Max Retry Interval** and the proof/planning budgets control that scheduling. Live fluid flow uses its separate step/update budgets.

## Next references

- [Blueprint, C++, network and save integration](integration.md)
- [Biome graph](biome-graph.md)
- [Visual feature designer](feature-designer.md)
- [Mesh decorations](mesh-decorations.md)
- [Minimap widget](minimap.md)
- [Fluid interactions and buoyancy](fluid-interaction.md)
- [Current limitations](limitations.md)
- [Performance measurements and budgets](performance.md)

Legacy engineering notes in the source repository can describe earlier implementations or validation states. Use this guide, the current API tooltips and the release validation record for the distributed version.


---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
