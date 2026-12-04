# Liquid-biome shorelines and underwater floors

The world graph seeds liquid regions by referencing biome DAs with **Is Liquid Biome** enabled. Region names are not interpreted by generation: ocean, inland lake, red water and future lava regions can all use this same architecture. A selected liquid biome must have a fluid definition and its terrain must satisfy the profile's sea-level and minimum-depth rules. Connected neighboring columns below sea level can inherit that liquid without changing their land biome.

The intended lake workflow is a graph-authored inland liquid biome. This change does not extend or migrate the older separate lake generator; its existing configuration remains serialized while that work is deferred.

## Underwater surface distribution

On a liquid biome, assign **Under Liquid Surface Distribution Graph** to an existing Voxel Block Distribution Graph asset. Its weight graphs can consume:

- **Is Underwater**: whether generated liquid covers the column.
- **Water Surface Elevation**: the generated fluid surface in voxel Z.
- **Water Depth**: fluid surface minus terrain surface, clamped to zero.
- **Distance to Shore**: an estimate in voxel XY to a nearby generated wet/dry boundary.
- **Water Region Type**: 1 for the liquid-biome path. This value does not distinguish biome names or fluid identities; the selected biome provides its own palette.

For example, use sand as the distribution's base block, add gravel patches with a noise weight, and add stone weighted by Water Depth through Smooth Mask. A constant base weight remains in the pool at every depth. For a full sand-to-stone transition, set Base Weight to zero and use two entries: stone weighted by the depth Smooth Mask and sand weighted by its Invert. Above-water surface, subsurface and deep distributions remain available independently. If the underwater distribution is absent or every candidate has zero weight, **Under Liquid Surface Block** supplies the floor block, falling back to the biome's normal surface block when unset. Existing worlds retain their fixed floor until an underwater distribution is assigned.

This selects one solid block per surface voxel. It does not blend translucent water materials or change fluid simulation behavior.

## Shoreline field

Shoreline sampling uses the generated connected-water field. Disconnected depressions stay dry, while submerged land connected to a liquid region within the configured spread distance becomes wet. Terrain rising above water creates a shoreline. A boundary between two wet liquid biomes is not counted as a shore.

The search uses eight directions and bounded local probes, refined near detected boundaries. Search reach is 128 voxels; no detected boundary returns 1,000,000. Distance is approximate, particularly for narrow inlets or features between search rays/probes. The sampler does not require neighboring chunks to be loaded. It operates on generation settings, not player block edits or flowing-fluid connectivity.

Block generation requests the field only when a distribution weight program references Distance to Shore. Chunk jobs cache wet/dry column samples and distances locally. Synchronous editor/query generation maintains caches invalidated with generation snapshots and edits. Feature rows with restrictive coast-distance requirements use the same liquid-biome shoreline model; unrestricted feature rows avoid the search.

## Previews

The distribution designer now includes **Water context**, **Water Surface Z** and **Distance to Shore** controls. The existing Preview Height acts as terrain surface elevation. These are synthetic preview inputs; they do not query a profile automatically. Change the inputs and click Refresh Preview.

The generation profile's Vertical Block Cross Section supplies actual liquid-biome state, water depth and shoreline distance to distribution weight graphs and previews the underwater floor palette. It only uses profile settings; actor-specific clipping and overrides still need inspection in the generated world. The existing separate lake preview is not extended here.

## Checking in a world

1. Keep the graph and seed used for the verified biome layout.
2. Assign an underwater distribution to a liquid biome and enable Generate Liquid Biomes on its profile.
3. Ensure Sea Level is above that biome's floor and within the actor's generated Z range.
4. Compile weight graphs, regenerate the world, and compare shallow, deep and near-shore floor blocks in the editor and PIE.
5. For coastal land replacements, use the land biome's surface distribution with a Distance to Shore mask. Shore rules do not automatically force sand onto every coast.

Automated cases under `UltimateVoxelWorlds.Water` cover bounded shoreline searches, graph-selected liquid classification, dry and wet sides at negative coordinates, wet-to-wet borders, emergent land, cache reuse and water-context graph inputs. See the worklog for actual build/test execution results; source compilation alone does not verify visuals or gameplay performance.

## Connected water beneath sea level

On the world profile, **Water > Liquids > Extend Liquid Biomes To Connected Terrain** allows liquid-biome water to fill connected low terrain. Paths can bend around obstacles. Terrain at or above Sea Level blocks the path; diagonal corner contact cannot leak through terrain. Minimum Depth applies to source columns; shallow connected shore columns can contain one voxel of water. Disable the option for strict biome-only placement.

This replaces the experimental top-only edge extension and the later distance-limited fill. Actual fluid cells fill from the local terrain surface up through Sea Level; the normal fluid mesh culls internal faces. Land biome identity, terrain heights and configured floor palettes remain local. A deterministic reachable tile-component source supplies the inherited fluid type; source columns retain their own fluid. Generated feature/terrain blocks exclude fluid cells. The profile's Vertical Block Cross Section previews the connected volume and inherited fluid color asynchronously; the 2D Show Water Regions overlay continues to display source biome regions.

Connectivity follows component portals across cached 32x32 XY tiles instead of resampling padded halos. There is no 64/128-voxel dry cutoff. Unknown regions remain pending, and searches yield between bounded background steps. Shared native terrain tiles retain height/biome data beyond visible meshes. See [Minimap](minimap.md) for map integration and [Performance](performance.md) for measured results and budgets. Unknown connectivity remains unresolved rather than becoming an invented dry boundary.

This generation stage is a static heightfield rule. The subsequent optional [voxel flow queue](fluid-flow.md) now propagates water through loaded openings, including ocean-connected caves; block removal can allow refilling when flow is enabled. Placing solids displaces fluid. Regenerate after changing generation settings. A very large source-free heightfield component can reach the safety budget and remain explicitly unresolved; it is not marked dry to manufacture a shoreline. The older separate lake generator is unchanged.



---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
