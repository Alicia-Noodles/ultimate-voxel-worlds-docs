# Per-voxel save events

The VWV World actor tracks **modified voxels only**. Untouched terrain, full generated chunks, meshes, HISM instances and per-voxel UObjects are not copied into save batches. The game owns when/where/how to write files. This extension supplies a pending queue, stable batches, acknowledgement and bulk restore; it does not automatically create a save slot or write to disk. For the explicit synchronous SaveGame-slot convenience API, see [Saving example](../examples/saving.md).

See the release validation record for checks executed against this version. Your game's backend file format, asynchronous I/O, error recovery and Blueprint wiring still require integration testing.

## Blueprint setup

1. On the VWV World actor, set **World > Saving > Save World Id** to the identifier for your world/save slot. Keep it stable for that world's existing edits. The effective generation seed is captured automatically (profile seed unless the actor overrides it).
2. In your save manager/level Blueprint, bind **On World Save Requested** on that world reference.
3. On an autosave timer, checkpoint, save key or controlled shutdown, call **Request World Changes Save**. Default **Max Voxels=4096**, clamped to 1..65,536. A false return means no request started: the queue may be empty, a request already active, no event handler bound, or a transaction/event is still running.
4. The event supplies a **VWV World Save Batch**: format version, world ID, seed, request GUID and an array of **VWV Voxel Save Records**. Copy the payload for asynchronous work.
5. Upsert each record into your backend's persistent data using **World Voxel** as its key. Then write using your own SaveGame/database/file code. **Do not replace the entire saved world with only the newest batch**; earlier unrelated saved edits must remain. A batch is a set of updates, not a complete world snapshot.
6. When that write finishes, call **Complete World Changes Save**, supplying the same **Request Id** and the real write success flag. Do not acknowledge success merely because writing was queued.

For example: `Save timer -> Request World Changes Save -> On World Save Requested -> merge records into saved world data -> asynchronous write -> Complete World Changes Save(Request Id, write result)`.

**On World Save Completed** reports the request ID, result and remaining pending voxel count. If entries remain, request another batch on a later tick/timer. A synchronous backend may acknowledge inside the request event, but starting another request while that event is broadcasting is rejected to prevent recursive save-draining. Schedule continuation on the next tick. Only one request is in flight per actor.

If your backend never completes, the request stays active. Get **Active World Save Request Id** and report failure only once the backend has finished/stopped. Reporting failure does not cancel an external disk job; avoid letting an abandoned old job overwrite a newer file. Serialize writes to the same world/slot in your backend, especially if several actors use it.

## What a record means

- **World Voxel**: integer coordinates in this voxel world's grid, including negative X/Y/Z; not Unreal centimetres or a chunk index.
- **Has Block Override / Block Id**: true means store that block override. `Air` is a real saved removal. False means the block aspect was not overridden, so procedural generation or an existing override supplies it.
- **Has Fluid Override / Fluid Id**: true with `None` means explicitly cleared/displaced fluid. False means no fluid override.
- **Fluid Level / Fluid Source / Fluid Direction**: preserves 1..15 levels, source status, and the existing direction/reservoir state. Direction 0..5 is +X,-X,+Y,-Y,+Z,-Z; 6 is ocean reservoir, 7 stationary. Empty fluid has level zero.
- **Revision**: an internal acknowledgement token for this actor's edit history. Do not use it to order records across sessions/actors or as a network revision. Preserve the supplied batch for the current write.

IDs are stable block/fluid names, not runtime byte-palette indices or asset object references. The event captures the current persistent block and fluid overrides together at each position. Ordinary block placement/removal, fluid placement/clearing, simulation updates, fluid displacement and reaction results all enter this queue. Pure procedural generation and regenerated decorations do not.

Repeat edits at a pending position update one map entry rather than append duplicates. Reapplying an identical stored override does not create a new dirty revision. Positions are admitted in queue order; a failed/newer captured position returns to the tail, allowing other pending positions to progress during sustained fluid changes. Only the bounded batch is sorted for stable presentation.

## Safe acknowledgement

Pending entries remain pending during writing. The request remembers each captured coordinate and revision. On success, only entries still at their captured revision are removed from the **needs-saving queue**. A voxel edited during writing stays pending with its latest state. On failure, every captured voxel stays pending and can be retried with a fresh request GUID. Unknown, duplicate and stale completion GUIDs return false and cannot clear a newer request.

Acknowledgement never deletes persistent block/fluid overrides: chunk unload/reload and regeneration still use them. Acknowledged edits are not sent again unless changed or explicitly requeued. Empty pending containers release their backing allocation after completion. Queue memory grows with unsaved modified positions, including simulated-fluid changes; your save schedule/backend throughput must keep up. No hard cap silently discards changes.

The existing fluid-edit storage statistics do not include this general block/fluid pending-save queue's allocations. **Get Pending World Save Count** includes captured positions until they are successfully acknowledged at an unchanged revision.

Pending revision maps and the revision counter are also SaveGame actor properties. The queue's ordering cache is reconstructed if actor data is restored, and active backend requests are not serialized. This does not itself persist an actor automatically. All public save operations/events run on the game thread; marshal custom worker completion callbacks back before acknowledging. Batch records have no UObject references, but your backend still owns safe asynchronous serialization and file replacement.

## Existing changes and new destinations

Call **Queue Existing World Changes For Save** once when establishing a new backend destination or exporting authored/legacy overrides. It queues only stored overrides, including explicit clears, deduplicates shared block/fluid positions and leaves existing pending revisions alone. It scans all modified voxels and can be expensive in a large edited world; it is an explicit export/setup operation, not per-frame work.

Restoring saved edits does not automatically mark them dirty. To copy a restored world to a different destination, explicitly queue existing changes. A backend must preserve its accumulated records between batches; calling Queue Existing does not make each individual batch a complete snapshot.

## Loading

Load your backend's accumulated records and metadata into one or more **VWV World Save Batch** values. Request GUIDs/revisions from the old session are not used to acknowledge or dirty loaded records.

On a fresh world actor:

1. Assign the matching generation profile/assets, set **Save World Id**, and select the saved effective seed. Enable **Override Profile Seed** if setting the actor's seed instead of using the profile seed. The records do not transmit or replace graph/configuration assets.
2. Before generation/preload, call **Apply Saved World Changes** for each batch with **Regenerate=false**. With an already generated preview, stop/clear generated terrain first. Check the returned bool and **Error** after every batch.
3. After all records load, call **Regenerate World** or the existing **Start Terrain Preload** once. Generation applies saved overrides before final meshes; solid blocks take precedence over fluid occupancy.

For a small single import into an existing compatible world, **Regenerate=true** rebuilds once after merging the validated records. It does not call the public placement API for each record, spawn edit previews, enqueue per-record meshes or emit placement/reaction events. Large imports should be staged before generation.

Restore validates the entire supplied batch before changing overrides: format version 1, matching world ID and effective seed, at least one override field per record, registered block/fluid IDs and valid fluid state. It rejects overlapping unsaved local positions, an active save, or a fluid/save transaction. Unknown saved definitions produce an error instead of silently becoming air. Definitions must be referenced/registered by the active profile or reaction setup, as for normal placement. Records within an imported array apply in order; later entries merge their specified aspects.

Restore **merges** overrides; it is not a rollback, world switch or automatic reset of other existing edits. Clear Generated World removes generated data/meshes but deliberately preserves overrides and the save queue. Use a fresh actor/world instance when replacing an existing world/save slot or changing seed; do not relabel an actor containing old overrides. Seed replication/world-switch orchestration remains separate work.



---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
