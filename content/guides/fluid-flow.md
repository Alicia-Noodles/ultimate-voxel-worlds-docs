# Voxel water flow

Fluid simulation uses bounded, budgeted server/standalone updates. See the release validation record for checks executed against this version; the manual scenarios below remain useful when integrating a custom game.

## Setup

On the VWV World actor, expand **World > Water Flow**:

- **Enable Fluid Simulation** enables the local flow queue (default on).
- **Fluid Step Interval** defaults to 0.1 seconds. No catch-up loop runs after a slow frame.
- **Max Fluid Updates Per Step** defaults to 128 cells; **Fluid Simulation Budget Ms** defaults to 0.5 ms. These are work admission limits and a soft game-thread deadline, not a measured frame-time guarantee.
- **Max Queued Fluid Cells** defaults to 16,384. Overflow requests a bounded contact rescan, rather than loading more terrain or forgetting the affected area permanently.
- **Fluid Simulation Radius** and **Fluid Simulation Vertical Radius** are chunk radii around the streaming center (defaults 4 and 1). They do not increase terrain streaming radii or load chunks. Include the ocean opening and the relevant vertical cave chunks to allow that connection to fill.
- **Activate Generated Water Flow** wakes existing water at open contacts. Disabling it leaves explicit edits and saved flowing cells able to wake locally; regenerate after changing initial activation policy.
- **Ocean Caves Use Ocean Water** suppresses independent underground biome pools beneath ocean-owned columns. Regenerate after changing this setting.
- **Simulate Fluids In Editor** is opt-in. With it enabled, the fixed voxel preview uses the same queue around Preview Center Chunk. Editor flow changes are retained as voxel edits; ordinary editor preview generation leaves simulation off. PIE flow does not require this option.

The existing Fluid Definition asset supplies **Enable Flow** and **Horizontal Level Loss**. Default loss 2 gives levels 15, 13, 11, ... across supported horizontal cells. Regenerate after changing definition properties to rebuild the native snapshot. Fluid materials, IDs, tags and collision policy remain on the same asset. Water should normally have collision disabled.

## Behavior

Ordinary sources remain full reservoirs. Water falls downward at full height, spreads horizontally with decreasing levels where the feeding cell is supported, and loses unsupported flow when its feed disappears. It does not create new sources from two adjacent ordinary source cells.

Flowing surfaces now use shared corner heights instead of a separate flat step per cell. Each corner averages adjacent same-fluid levels; touching full cells or same-fluid water above pin the corner to full height. Full ocean/source/falling cells remain full-height and flat. Air, solids and other fluid types do not contribute to the average. Shared corner normals blend lighting, exposed side walls meet the sloped top, and interior walls between same-fluid cells are culled. This is a mesh change only: raw levels, source flags and flow propagation are unchanged. There is no extra setting to enable slopes.

The subsequent [fluid material setup](getting-started.md) reserves mesh UV1 for direction/level metadata. The stylized ocean material uses it for moving ripples and pattern motion along the stored flow direction, including downward motion on falling sides. UV0 and vertex colours are preserved. Stationary source/ocean cells retain the original calm-wave branch. This visual motion does not move vertices or alter simulation speed. Custom fluid materials can use the documented UV1 contract, but do not gain flow animation automatically.

Ocean-generated water carries a compact ocean-reservoir marker. Air connected to it can fill at or below the existing global Sea Level, including sideways and upwards inside caves. This shares the ocean's head instead of inventing another underground surface level. It is an incremental connectivity fill through actual final voxel air, including player-made openings. It does not fill sealed cavities or require an unbounded world flood fill. Inland underground biome pools remain separately configurable. Different fluid IDs do not mix or replace one another automatically.

Ocean filling is progressive. A cave reached only through an unloaded or inactive route remains pending until that route becomes available. Ocean-connected filled cells become reservoir cells and remain filled if the entrance is later sealed. This is a static ocean head rule combined with source/level flow, **not** pressure or finite-volume fluid physics. Lowering sea level or changing generation settings does not erase existing saved fluid edits automatically.

Different fluid IDs remain separate unless a configured [Fluid Reaction Rule](fluid-reactions.md) consumes or converts their adjacent cells. Reaction assets can distinguish source/non-source inputs, contact orientation and solid outputs; the world actor owns the rule list and per-step reaction cap. Static/source fluids can react even with their definition's Enable Flow disabled, while the main fluid simulation must be enabled. Without matching rules there is no automatic mixing or stone creation.

Solid placement displaces fluid in that cell. Removing a block wakes adjacent flow; it can now refill from nearby water. Explicitly clearing a fluid cell can also refill if a source remains nearby. Static behavior is available by disabling simulation or disabling flow on the fluid definition.

## Blueprint and C++

- On a VWV World reference, use **Hit Result To Voxel** (`HitResultToVoxel`). Connect the trace Hit Result, leave **Adjacent** enabled for placement, branch on **Valid**, and connect **World Voxel** to `Set Voxel Fluid At`. Disable Adjacent to address the hit voxel instead. The helper accounts for the world actor transform, Voxel Size and negative coordinates. Hits on other actors, nonblocking hits and invalid voxel size/zero hit normal fail with zero output coordinates. Existing block-hit placement/removal use this same conversion.
- `SetVoxelFluidAt(WorldVoxel, FluidId)` places a full ordinary source; `None` clears the cell. Placing a different fluid over an occupied fluid cell returns false; use neighboring air cells for contact reactions.
- `SetVoxelFluidStateAt(WorldVoxel, FluidId, Level, bSource)` places a flowing cell or source. Levels are 1..15; zero clears the cell. Sources are always level 15.
- `GetVoxelFluidState`, `GetVoxelFluidLevel`, `IsVoxelFluidSource`, and existing `GetFluidIdAt`/water queries expose the resolved cell.
- `WakeFluidAt` queues a position and its neighbors without loading chunks.
- `GetActiveFluidCellCount` reports pending unique cells, not all water voxels.

Coordinates are integer world voxel coordinates, including negative X/Y/Z, rather than Unreal centimeters. These actor APIs and simulation mutation run on the game thread.

## Integration and persistence

Cells retain the existing two-byte ID/state representation. Generation and material definitions are separate from runtime flow. Worker generation creates a native contact list so activation does not scan every enclosed ocean cell on the game thread. The simulation only reads loaded native chunk arrays; missing chunk data is unknown, not air. Boundary work is woken when neighboring data loads. Terrain startup preload completes before simulation starts.

Flow changes coalesce into water-only mesh jobs using the existing shared concurrency and commit budgets. Solid edits still request full meshes. Level changes preserve terrain meshes and terrain collision, reuse an existing fluid mesh component where available, and do not rebuild decorations. Wet/dry changes touching eligible decorated blocks refresh their existing HISM batches; unrelated instances remain reconciled through the current decoration system. Cells of the same fluid share corner heights, including along chunk boundaries, so they need no internal height-difference walls.

Water-containing mesh snapshots additionally copy padding edges/corners from the 26 surrounding chunk positions, using loaded native arrays or the existing procedural/edit fallback. Only the extra border lines and corner cells are sampled; this does not load extra voxel chunks or scan the entire padded volume. Fluid edits, nearby solid edits and newly loaded diagonal neighbors refresh affected water meshes. Snapshot sampling and geometry use the same shared helper in runtime and fallback/editor paths. Asynchronous chunk commits can briefly display different snapshots while pending neighbor updates complete; atomic multi-chunk mesh publication is not implemented.

Fluid overrides now use fixed 16-cubed pages with a shared stable-name palette and packed state values. Sparse pages keep sorted local indices; denser pages use direct lookup. Legacy name/state maps are migrated once on generation-snapshot rebuild and their allocations released. Explicit empty overrides remain distinct from unmodified cells. Generation reapplies overrides after procedural terrain/features; solid edits take precedence. Flow states survive native chunk unload/reload and regeneration within the existing actor-edit model. This does not add a disk save-game service: a game must serialize actor edits using its save system. Memory still grows with modified areas; active processing/queue work is bounded. Region-file storage remains future work. See [Performance](performance.md) for rendering budgets and measured results, and [Release validation](../integration/status.md) for executed checks.

The subsequent [per-voxel saving extension](world-saving.md) automatically queues changed block/fluid positions, exposes bounded Blueprint save batches and acknowledges successful writes by revision. Your backend owns the disk write and accumulates records by voxel coordinate. Bulk restore preserves fluid levels/source/direction without requeueing loaded records. This is separate from the active fluid simulation queue and does not replicate changes over a network.

[Multiplayer fluid editing](fluid-networking.md) synchronizes authoritative fluid edits, levels and reaction products through the block-edit component. Clients submit requests and receive state; they do not run the fluid solver or call authority mutation APIs directly.

## Suggested manual verification

1. Rebuild/restart, regenerate the world, then enter PIE. Place a water source above a solid ledge using `SetVoxelFluidAt`. It should fall and spread on the floor with sloped surfaces between lower levels, while the source and ocean surfaces stay flat. Repeat where the flow crosses an X/Y chunk edge or corner, and a downward stream crosses a Z boundary. Clear an isolated ordinary source and let its non-source trail drain.
2. Open a route from existing ocean water into a cave below sea level. Include both the entrance and cave in loaded/active chunk radii. The cave should fill progressively from that connection with the ocean fluid. It should have no independent underground biome pool layer below ocean-owned columns. A sealed nearby cave should remain dry there.
3. Place a solid in flowing water, remove it, then cross horizontal/vertical chunk boundaries. Leave and revisit the edited area. Confirm fluid state, solid edits, terrain collision and surrounding decorations remain consistent.

These are integration verification instructions, not reported results for your game.

## Scope

No swimming, pressure solver, finite-volume conservation, continuous fluid blending/chemistry, full river routing, or active simulation in unloaded chunks. Separate [fluid interaction and buoyancy components](fluid-interaction.md) now provide loaded-data contact events, fractional world-space surface queries and pontoon forces for rigid bodies; character movement remains game-owned. Configurable contact reactions are documented in FluidReactions.md. Surface generation maps describe procedural water rather than later runtime flow. Dynamic water does not regenerate cave geology/palettes as it floods. Runtime arrival order and loading affect transient timing; no cross-client deterministic lockstep is claimed. Flow-direction shading follows stored cardinal directions at an art-directed speed, rather than a physical velocity field. Integer fluid-level queries still return the compact cell level; use Sample Fluid At World Location for rendered-surface-aware point queries.



---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
