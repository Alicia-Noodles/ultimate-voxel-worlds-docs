# Fluid contact reactions

Configurable fluid-contact rules run on the authority and produce registered block/fluid results. See the release validation record for executed checks.

## Configured current-world content

`/UltimateVoxelWorlds/Maps/M_Test` now has six reaction assets assigned to `VWVWorldActor_2`: the following three outcomes for the existing ocean fluid (`Water`) and again for the separate cave-water fluid (`Demo_CaveWater`). Both definitions retain their original settings/materials.

| Lava state/contact | Result at lava cell | Priority |
| --- | --- | --- |
| Source, touching water on any face | `/UltimateVoxelWorlds/Blocks/DA_Obsidian` | 100 |
| Non-source, directly above water | Existing `/UltimateVoxelWorlds/Blocks/DA_StoneBlock` | 80 |
| Non-source, beside or below water | `/UltimateVoxelWorlds/Blocks/DA_CooledRock` | 50 |

Water is retained in all six rules. The rules are under `/UltimateVoxelWorlds/FluidReactions`; the cave-water variants have `_CaveWater` suffixes. These are configurable example choices, not hardcoded Minecraft rules. Above/below is cell orientation, not a separate falling-velocity test.

New `/UltimateVoxelWorlds/Fluids/DA_Lava` has stable Fluid ID **Lava**, flow enabled, collision disabled and Horizontal Level Loss **8** (one sideways cell from an ordinary source on a flat supported floor). It uses `/UltimateVoxelWorlds/Materials/MI_VoxelLava`, parent `M_VoxelLava`: original procedural dark crust/glowing molten seams, with world-space animation and optional flow-direction UV1 support. It has no heat/damage gameplay.

Obsidian reuses the project's existing obsidian texture maps through a copy of the existing stone material instance. Cooled rock reuses the stone material with a darker/more varied treatment. No new image textures were generated. Existing stone/water assets were not overwritten.

**Click Regenerate World before placing Lava** so the current actor's native palette picks up the newly assigned rules and fluid definition. Then use `Set Voxel Fluid At` with Fluid ID `Lava` in an empty voxel adjacent to water. Creating these assets does not add a lava biome or automatically place lava in terrain.


## Create a rule

1. Create a Data Asset of class **VWV Fluid Reaction Rule**.
2. Assign **Fluid A** and **Fluid B**, using two distinct Fluid Definition IDs. Names, colours, biome names and materials do not imply a reaction.
3. Choose **Cell A** and **Cell B**: Any, Source Only or Flowing Only. Flowing Only means a non-source cell; it does not require measured velocity. Ocean-reservoir cells count as sources.
4. Choose permitted contact directions: horizontal X/Y, A above B, and A below B. Above/below refers to voxel Z. Matching is by face-adjacent cells, not diagonals or exact interpolated surface intersections.
5. Select **Result Block A/B**, and/or enable **Consume Fluid A/B**. A selected result block replaces that side's fluid automatically. A consumed side with no block becomes empty air. An unchanged side can act as a catalyst.
6. Add the asset to **VWV World > World > Fluid Reactions > Fluid Reaction Rules**. Leave Enable Fluid Reactions on, enable the main fluid simulation, and regenerate.

Referenced fluids and result blocks join the existing runtime palette automatically; they do not need an artificial biome reference just to make placement work. Result blocks must be solid and have valid non-Air block IDs. There must be at least one actual result/consumption and one permitted contact direction. Invalid/no-op rules are disabled with a warning. Duplicate references to the same rule asset are ignored.

A/B are stable fluid roles, independent of which cell was queued first. For example, if A is lava, Result Block A always replaces the lava cell even when the water cell initiated evaluation. Higher Priority wins among matching rules; equal priority follows the world list order. A cell applies at most one transaction in a step.

## Example: water and lava

Use your own block/material assets. These names illustrate authoring; the runtime contains no hardcoded water/lava/stone/obsidian rules.

| Setting | Source conversion rule | Flowing conversion rule |
| --- | --- | --- |
| Fluid A | Lava definition | Lava definition |
| Fluid B | Water definition | Water definition |
| Cell A | Source Only | Flowing Only |
| Cell B | Any | Any |
| Result Block A | Your obsidian-like block | Your stone-like block |
| Result Block B | None | None |
| Consume Fluid B | Off | Off |

Result Block A implicitly consumes the lava. Water remains as the catalyst. Horizontal/above/below toggles let you author different outcomes for contact from above instead of treating every orientation alike. Choose a unique Reaction ID for convenient Blueprint effect routing; an empty ID uses the asset name.

Both definitions must have different Fluid IDs. Give lava its own material/instance if it should look different; this feature does not create a lava shader, heat or damage.

Place fluids with **Set Voxel Fluid At**, or the existing Hit Result To Voxel helper followed by that call. To author/test a non-source cell directly, use **Set Voxel Fluid State At** with Source off and a level 1..15. Contact is checked before that queued cell's ordinary flow/decay. An explicit attempt to place a different fluid into an already occupied fluid cell now returns false; target a neighboring empty cell, or deliberately clear the old fluid first.

## Processing, streaming and persistence

- Reactions run inside the existing fluid step. **Max Fluid Reactions Per Step** defaults to 8, sharing Fluid Step Interval, Max Fluid Updates Per Step, the soft time budget, and the existing bounded queue. Zero pauses eligible reaction contacts rather than letting their normal update bypass the pending rule.
- Per-definition Enable Flow can be off while contact reactions remain enabled. The actor's Enable Fluid Simulation must still be on. Fixed editor previews require Simulate Fluids In Editor, just like ordinary flow.
- Only loaded cells in the active fluid region react. Chunk loading order is not used to identify fluid roles. Neighbor data/active-region entry wakes contacts without loading chunks just to react. Configured reaction contacts are included in worker-generated sparse contact lists, including source-source interfaces and vertical contact.
- A small native fluid-ID pair lookup finds candidate rules. No per-voxel UObject, Actor, independent tick, world flood fill, new voxel registry or duplicate feature system is added.
- Both input cells must still contain matching fluid and no solid block. Existing solid terrain, structures and player-placed blocks are not overwritten by a contact reaction.
- Results reuse the normal block-edit and fluid-edit paths. Solid products request coalesced terrain/water/decorations updates; consumption-only changes use water updates. Temporary per-block placement preview components are skipped for reaction products.
- Product IDs and fluid-clear overrides use the existing actor edit persistence. They survive chunk unload/reload and regeneration in that model. This adds no disk-save service; the game must serialize actor edits using its save system.
- Disable a rule while retaining it in the list to stop new reactions and keep its referenced definitions registered for saved products. Removing its last definition reference entirely can make saved IDs unresolvable, just like removing other block definitions. Regenerate after editing rule assets/list contents. Disabling reactions does not undo existing products.

The deadline is cooperative: one block edit, collision/mesh dispatch or a user Blueprint callback can exceed it. These caps are not measured performance results. Large fronts settle progressively. Competing reactions can depend on runtime loading/update order; no network lockstep, pressure, finite-volume chemistry or global deterministic reaction outcome is claimed.

## Blueprint notifications

Bind **On Fluid Reaction** on the world actor. It fires once after both cell changes are applied and supplies:

- Reaction ID, Fluid A/B IDs and voxel coordinates.
- Original levels and source flags.
- Result block IDs and consumption flags.
- A world-space contact midpoint for optional particles/audio.

The core spawns no effects. You can bind pooled effects or gameplay to this event. Data is updated when the event fires; rendered meshes and collision may still be pending their asynchronous commit.

**On Voxel Block Changed** reports explicit block edits, including reaction products, with coordinates, previous ID and new ID. Both reaction cell edits finish before their block notifications fire, followed by the aggregate reaction event. Procedural chunk generation does not emit an event per block. Fluid-only consumption is reported by On Fluid Reaction rather than a fake Air-to-Air block event.

These notifications provide hooks for later portal/frame validation; portals, ignition, teleportation, structure activation and portal persistence are not implemented. The fluid step exits safely if a listener regenerates/clears or destroys the actor.

## Suggested manual verification

After rebuilding/restarting and configuring rules, check source conversion, non-source conversion, catalyst retention, both-cell consumption, orientation restrictions and priority. Repeat across X/Y/Z chunk boundaries and negative coordinates. Check reaction output IDs immediately, then wait for meshes/collision. Leave/revisit the area and regenerate to inspect persistence. Disable a rule while retaining its reference and confirm its old products remain registered. Bind On Fluid Reaction and confirm a single notification for each completed transaction.

No build, automation suite, runtime/editor viewport check, profiling or new asset validation was executed for this feature. The steps above are instructions, not reported results.


---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
