# Streaming frame budgets

The world actor processes streaming every frame, replacing the old0.1-second
work batches. Existing saved actors adopt the new tick interval on BeginPlay or
Regenerate World. Terrain, biomes, static fluids and feature generation formulas
are unchanged.

The World / Runtime Streaming settings now include:

| Setting | Default | Controls |
|---|---:|---|
| Streaming Work Budget Ms |4|Total actor streaming work per frame|
| Data Integration Budget Ms |1|Applying completed native voxel data and boundary updates|
| Data Dispatch Budget Ms |1|Preparing and starting background data jobs|
| Mesh Commit Budget Ms |2|Shared commit/snapshot window; existing per-stage limits also apply|
| Decoration Commit Budget Ms |0.5|Reconciling existing HISM groups and adding new instances|
| Streaming Maintenance Budget Ms |0.5|Retiring old components/data and evicting column-cache buckets|

These are cooperative elapsed-time limits checked between operations. A single
chunk integration, component destruction, HISM reconciliation or mesh/collision
commit cannot be interrupted. They can exceed a budget individually. Stage
budgets share the overall deadline; they are not additive guaranteed allowances.
Per-frame action limits and the existing total worker admission limit still apply.

The frame processes region changes, maintenance, completed data, mesh commits,
decorations, mesh starts, then data dispatch. Nearby completed data integrates
first. Mesh/data queues preserve distance/directional preference; chunks with
saved block edits receive scheduling preference. Existing immediate edit previews
and saved-edit precedence are retained.

Worker callbacks now transfer completed data into a native pending-result map.
Each pending result retains its worker admission slot until integration or rejection,
bounding completed-result accumulation. Latest player edits are applied during
integration. Epoch checks continue to reject results from a previous regeneration.

Desired-region membership rebuilds on chunk-center, radius/bounds, transform or
related configuration changes. Stationary checks do not scan the whole loaded
region again. Camera-direction/strength changes can reorder work without rebuilding
membership. Refresh Streaming remains an explicit forced reconciliation operation.
The membership rebuild/sort itself remains a synchronous operation on a changed
region; extremely large requested regions can still exceed a frame budget.

Height/biome/lake column caches are indexed by chunk XY. Leaving a region schedules
bucket eviction rather than scanning every cached voxel column on every poll.
Cleanup is deferred and rechecks current bounds before deletion, so returning
before cleanup preserves needed data. Components outside mesh radius can remain
briefly while retirement drains. Data outside mesh radius stays available within
the configured data/retention region and does not enter the active mesh queue.

Diagnostics: Get Pending Data Integration Count; Generation Stats now includes
Region Refreshes, Streaming Ticks, Streaming Ms and Max Streaming Tick Ms.
Trace scopes:UVW_StreamingTick,UVW_RegionRefresh,UVW_StreamingMaintenance,
UVW_DataIntegrate,UVW_DataDispatch,UVW_Decorations, plus existing mesh scopes.

The focused Streaming.BudgetedLifecycle test covers negative-coordinate region
loading, unchanged-region checks, radius expansion/shrink (including in-flight
meshes), teleport retirement/return, saved edits and bounded data admission.
Grass placement and actual static-water/edit geometry use their existing regression
tests. See WORKLOG.md for actual build/test outcomes and main-editor activation.
Rendered FPS improvement requires repeating the saved PIE capture after loading
the new main DLLs; isolated NullRHI checks do not establish that result.

The original streaming-budget pass did not change fluid propagation, shaders or
water meshes. The later [voxel flow extension](fluid-flow.md) adds its own local,
budgeted queue and water-only mesh updates while sharing the existing worker and
mesh commit limits. Its new behavior has not been profiled or validated here.


---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
