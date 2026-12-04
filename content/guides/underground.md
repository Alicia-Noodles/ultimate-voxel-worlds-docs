# Milestone 3: underground generation

This guide covers underground authoring and integration. See the release validation record for checks executed against the distributed version. Automation results do not establish visual acceptance in your game.

## Integration

UE 5.8; the existing runtime and editor modules remain responsible for generation and authoring. `UVWVCaveGraph` derives from `UVWVWorldGraph` and uses the same editor, typed pins, compiler, cooked instructions and texture-mask resources. No Unreal Water System or competing voxel engine is introduced.

Workers receive immutable native snapshots. Voxel blocks remain byte registry indices; static fluid data remains the existing compact ID/state representation. Editor classes are not needed for runtime evaluation.

Generation order is surface fields/selection, terrain columns and surface liquid regions, base solid blocks, global/biome cave carving, underground stone and cave surface palettes, eligible ore replacement, features, saved player edits, and meshes. Ore follows cave palettes so exposed deposits survive wall replacement. Feature placement cannot replace existing terrain or ores. Player edits win over procedural content. The separate bounded live-fluid system can respond to terrain edits in loaded active regions when enabled; static cave generation itself is not a flow solver.

Underground selection uses independent graph weights and placement constraints before evaluating a selected biome's cave shape. Resolved cave surfaces and final water must not feed that selection. Surface and underground correlation should share an independent region mask rather than query loaded cave chunks.

## Cave Graph authoring

Create a **Voxel Cave Graph** in the Content Browser. The starter graph connects **World Position 3D** to **Tunnel Network** and **Large Chamber**, then **Smooth Union** and **Cave Output**. Assign it to an enabled layer under the world generation profile's Caves settings and enable caves.

Distances use voxel coordinates. Fields at or below zero carve air; positive values retain rock. Min/max implement union/intersection, and subtraction negates the second field. Smooth operations preserve a continuous field before the final carving decision. Noise-derived fields are approximate distances, not exact SDFs.

Use 3D gradient/value/fractal/ridged/cellular noise and domain warp to modify geometry. Shapes include regional tunnels, chambers, shafts, ravines and noise cavities. Layer elevation limits and minimum depth protect the surface; reduce minimum depth or use a separate shallow layer for entrances.

Regional tunnels choose deterministic anchors and canonical connections between adjacent 3D regions. A chunk samples nearby segment plans, independent of load order. Selected edges connect deliberately, but the entire infinite network is not guaranteed to be one connected component.

Regional shape bounds are deliberately finite: radius/chamber radius are capped at 45% of Region Size, branch/shaft/ravine Length at 75%, and Distortion at 25%. Tunnel connections span adjacent regional anchors; Length controls optional branches. Increase Region Size for larger formations. There is no world flood fill.

Use **2D Preview** for XY/XZ/YZ signed field slices, including a selected intermediate node. Set seed, scale, origin Z and slice axis. **3D Preview** displays the carved field boundary within a bounded volume. These are field previews; the profile cross-section and world actor show actual palette-resolved voxels.

## Underground biomes

Create a Data Asset of class `VWVUndergroundBiomeDefinition`. Set a unique Biome ID and preview color, elevation/depth limits, optional surface biome restrictions and rarity. Assign a Cave Shape Graph and floor/wall/ceiling/stone blocks or existing Block Distribution assets.

Create a World Graph, set Domain to **Underground Biomes**, reference these data assets with Biome nodes, build weights from independent 3D noises, depth and region masks, and connect **Biomes Output**. Assign its fallback biome too. Compile and assign the graph to the world generation profile's **Underground Biome Graph** property.

Selection is separate from surface selection. The highest eligible weight wins; equal scores use stable biome ID ordering. The floor palette takes precedence over ceiling, then wall, when more than one face is exposed. Normals point from solid into neighboring cave air. Cave Region ID is a deterministic regional key, not a connected-cavern identifier. Boundary distance for noise-shaped fields is approximate.

## Ore rules

Use an existing **Voxel Block Distribution Graph** asset's **Ore Replacement** array and assign it to an underground biome's Ore Distribution. Each rule selects a registered ore block, eligible host blocks, elevation/depth limits, optional surface/underground biome IDs, probability and exposure policy.

Choose a regional Vein or Cluster and adjust Region Size, Radius, Length, Density, Branching and Distortion. Alternatively assign a World Graph with Domain **Ore** as Field Graph; its scalar output is a signed deposit field (values <= 0 are inside). Existing masks, 3D noise and **Ore Vein/Ore Cluster** nodes can form that field. An optional Mask Graph supplies a 0..1 probability multiplier. First eligible rule wins.

Empty Host Blocks allows any resolved non-air solid. An explicit unresolved host list rejects placement. Ores never fill cave air. Use the existing feature shape system for formations that should grow into air.

## Cave features and structures

Add the existing Feature Shape asset to an underground biome's inherited Features array. Choose Cave Floor, Cave Ceiling, Cave Wall or Underground Chamber under Cave Placement. Shape +Z points away from its supporting surface, so the same authoring tools support hanging and wall-attached variants. Surface remains the default for existing assets.

Set the 3D Placement Cell Size, density, search distance, depth/elevation limits, supporting blocks, minimum clearance and floor radius. Large structures can require a chamber box and reservation padding. Candidate searches are limited to 64 voxels, clearance to 128, floor radius to 32 and chamber box axes to 64. Author larger exact empty-space requirements through the shape itself. Shapes are not split or capped to chunk dimensions.

Multipart weighted variants use the shared shape snapshot. Candidate anchors and local-priority overlap rejection are deterministic. Every affected chunk applies its portion of the same accepted shape. A candidate loses if an intersecting valid candidate has a lower stable priority, even if that competitor itself loses elsewhere; this deliberately avoids load-order-dependent greedy placement. Reservations express procedural eligibility, not globally guaranteed unique POIs.

Placement Mask and Protected Region Mask accept the existing scalar graphs. Surface features can reuse an underground region mask or require an underground biome sampled at Underground Probe Depth. This does not require loaded underground chunks. Saved player edits are applied after formations.

Use **Show Cave Feature Candidates** on the world actor to draw a bounded diagnostic area around Cave Feature Debug Center. Green means accepted, red means rejected; labels explain attachment, clearance, obstruction, masks or reservation failures. This action samples on a worker and discards stale results.

## Inspection

The profile's **Vertical Cross Section** shows terrain, caves and underground palettes/ores using the runtime snapshots. Expensive underground sampling runs on a worker; a newer regeneration supersedes old results. A world actor's **Enable World Cutaway**, axis and voxel coordinate hide one side for inspection without deleting voxel data or saved edits. Regenerate after changing cutaway settings.



---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
