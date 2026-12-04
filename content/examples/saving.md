# Save edited voxels and generated actors

Keep the saved world's ID, effective seed and generation assets compatible. Stable
block/fluid names are save identities; palette indices are session-local.

## Simple explicit SaveGame slot

On the authority, call `SaveWorldChangesToSlot(SlotName, UserIndex, Error)` and check
the boolean/Error. It captures sparse voxel/fluid overrides and feature-actor records,
including destruction tombstones. It does not save whole generated chunks.

Configure the saved identity/seed before `LoadWorldChangesFromSlot`. Use a fresh
world instance when switching saves. For actor restoration, enable **Wait For Save
Restore** before generation can spawn actors. Loading releases the gate; for a new
world without a save, explicitly call **Finish Restoring Actors**.

The convenience slot path is synchronous and can hitch for large saves. It does
not add an automatic autosave timer, asynchronous disk I/O or crash-proof storage.

## Custom backend

Bind **On World Save Requested**, call **Request World Changes Save**, upsert its
records into your accumulated saved world, write asynchronously, then call
**Complete World Changes Save** with the matching request ID and actual outcome.
Do not replace all stored changes with only the newest incremental batch.

The current batch also carries actor changes. Preserve actor state and tombstones;
destroying a generated actor on the server must stay destroyed after reload.
Player changes supersede procedural content. Acknowledgement clears only unchanged
captured dirty revisions, preserving edits made during the write.

See [voxel save contract](../guides/world-saving.md),
[feature actors](../guides/feature-actors.md) and the
[world API](../reference/runtime/vwvworldactor.md). Your own backend and actor gameplay
serialization still require integration testing.
