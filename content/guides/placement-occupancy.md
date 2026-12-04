# Actor occupancy during block placement

On the VWV World Actor, **World > Blocks > Placement** configures explicit block placement:

- **Check Block Placement Actor Overlaps**: enabled by default. Rejects placing any registered non-Air block when another actor blocks the voxel volume.
- **Block Placement Collision Channel**: defaults to Visibility. Use a custom trace channel such as VoxelPlacement for finer control. Actors that should prevent placement must Block that channel and have query collision enabled. Components responding only with Overlap or Ignore do not prevent placement.
- **Block Placement Collision Inset**: defaults to 1 cm per side. Avoids rejecting cells that merely touch adjacent objects. The effective inset is clamped below the smallest half extent.
- **Block Placement Trace Complex**: defaults off. Prefer simple box/capsule/convex gameplay collision; complex queries follow Unreal's collision support and component configuration.

The query uses the voxel world's translation, rotation and positive scale. It ignores the voxel world actor's own terrain/decorative components. Other actors, including the placing pawn and generated feature actors, can block placement according to their collision responses.

`Is Block Placement Clear` exposes the same actor-overlap check to Blueprint for preview feedback, returning a reason such as `OccupiedByActor`. It does not validate voxel occupancy, reach, authority, permissions or inventory. It expects initialized generation snapshots. Client previews can differ temporarily from the server's collision scene.

## Server enforcement

The authority request validator checks occupancy after gameplay permission callbacks. Direct `Set Voxel Block At` repeats the check before modifying voxel/fluid data, so callers and the demo cannot bypass it. Trusted gameplay transactions use the same path. Network clients continue to submit requests through VWVBlockEditComponent; rejected predicted edits use the existing rollback mechanism. The server's setting and collision scene are authoritative; no client-provided overlap result is trusted.

Air removal remains allowed. Procedural generation, saved-edit restoration and fluid-reaction product blocks do not apply this actor-overlap placement rule. Fluid placement itself is unchanged. This does not reserve cells against actors moving into them later.

## Status

Source implemented. Added `UltimateVoxelWorlds.Editing.ActorPlacementOverlap` covering direct-set rejection, unchanged voxel data, authority validation, disabling the rule, removal, channel selection, overlap-only sensors, adjacent contact and transformed voxel bounds.

See the release validation record for executed checks. When integrating source changes that alter native class layouts, close the editor and rebuild every dependent game module before running; stale dependent binaries can retain invalid member offsets.


---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
