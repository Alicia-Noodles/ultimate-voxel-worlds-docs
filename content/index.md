# Ultimate Voxel Worlds

**Build voxel worlds with graphs.** Author terrain, biome regions, caves, ores and
reusable features, then generate editable 3D chunks in Unreal Engine.

![A procedurally generated terrain-adaptive village](assets/release-village.jpg)

**ParallelBeamStudio · Free plugin · Unreal Engine 5.8 · Windows 64-bit**

Start with the [included world](guides/getting-started.md), follow a
[worked example](examples/index.md), or look up a function in the
[API reference](reference/index.md). These pages document the current source
checkout; they are not a guarantee about every previously downloaded ZIP.

## Choose a starting point

| I want to… | Open |
| --- | --- |
| Generate my first world | [Getting started](guides/getting-started.md) |
| Try block/liquid editing and the torch | [Blueprint playground](guides/playground.md) |
| Author pink blossom terrain and trees | [Pink Blossom Grove](guides/pink-blossom-grove.md) |
| Customize PBR textures and optional POM | [Block materials](guides/block-materials.md) |
| Design terrain and biome regions | [Biome graph](guides/biome-graph.md) |
| Add caves, underground biomes and ores | [Underground authoring](guides/underground.md) |
| Paint a tree or building | [Feature designer](guides/feature-designer.md) |
| Fit a village to terrain | [Trees and villages](guides/trees-and-villages.md) |
| Add water, lava and contact reactions | [Fluid recipes](examples/fluids.md) |
| Wire server-authoritative editing | [Multiplayer example](examples/multiplayer.md) |
| Save edited voxels and destroyed props | [Saving example](examples/saving.md) |
| Integrate C++ | [C++ integration](integration/cpp.md) |

## What is included

One visual graph framework serves terrain, biomes, masks and underground fields.
Voxel structures reuse the feature-shape designer, while mesh decorations use
batched instances. Fluids have their own compact cells, rendering and bounded
flow/reaction rules. Streaming, edit replication, preload gates and save contracts
are exposed for game-side Blueprint or C++ integration.

No survival or inventory plugin is required. Swimming, NPC behavior, functional
village furniture and replicated boat physics belong to your game.

## Version and validation

The validation engine is **UE 5.8.2**, candidate **1.0.0-rc.3**. The candidate passed
100 automation tests and a short cooked Windows startup/palette/torch check.
Read [version and validation](integration/status.md)
before distributing a new build. A sustained 20-chunk-radius / 60-FPS guarantee
has not been established. See [limits](guides/limitations.md) and
[performance](guides/performance.md) when choosing settings.
