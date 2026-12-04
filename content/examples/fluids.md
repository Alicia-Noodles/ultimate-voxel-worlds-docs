# Water, lava and reactions

## Generate an ocean

Duplicate the demo profile and biome graph. Use biome-reference branches and noise
masks to select a liquid biome. Configure that biome's fluid definition and underwater
floor blocks; set the profile's sea level. Save/compile and regenerate.

Use the liquid-biome workflow for authored ocean regions. The presence of older
water/lake graph operations in the API is not an instruction to enable a second
ocean generator. Unknown bounded cave connectivity stays unresolved until enough
field data is available.

## Edit fluid in a running world

In the standalone demo, **1** places water, **2** lava and **left click** removes
the picked voxel/fluid. For your own Blueprint, use **Trace Loaded Voxel Ray** to
pick loaded fluids as well as solids, then **Hit Result To Voxel** with the desired
adjacent/hit-cell setting. Check validity before calling **Set Voxel Fluid At** on
the authority. Use an owned edit component on network clients.

`Water`, `Lava` and `Demo_CaveWater` are example stable fluid IDs, not asset filenames
or runtime palette numbers. The active profile/reaction setup must register the definition.

## Configure contact reactions

Create a **VWV Fluid Reaction Rule**, select two distinct fluid definitions, source/
flowing filters and allowed face directions. Set result blocks and consumption,
then add the rule to the world's **Fluid Reaction Rules** and regenerate.

The demo includes configurable lava → obsidian/stone/cooled-rock outcomes for ocean
and cave water. These are data assets, not hardcoded biome-name rules.

Tune [flow budgets and spread](../guides/fluid-flow.md). Use
[fluid contact and buoyancy](../guides/fluid-interaction.md) to drive your own effects
or boat. Neither automatically implements swimming or networked boat movement.
