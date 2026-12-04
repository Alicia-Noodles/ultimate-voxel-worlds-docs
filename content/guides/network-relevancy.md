# Chunk-based edit relevancy

**VWV Block Edits** now enables **Use Chunk Relevancy** by default. Configure it on the authoritative player component. Clients do not choose their subscription bounds.

The server derives a true 3D box from the owned pawn position, world transform, voxel size, chunk dimensions, horizontal streaming radius and combined/separate vertical streaming radii. It adds the world's unload padding and **Network Relevancy Padding** (default 1) so retained chunks and mesh neighbors remain current. Correct floor division handles negative voxel coordinates. Before a pawn exists the subscription is empty; initial synchronization can still complete for game-owned spawning.

World edit records remain server-owned and global for saving. A per-chunk slot index, latest revision and append-only edited-chunk key list avoid scanning unrelated voxel history for delivery. A newly edited distant chunk costs one membership check, without rebuilding or sorting a subscription. Existing edited chunks continue through the revision delivery path. Each player maintains independent chunk scan progress. Newly entering edited chunks receive their latest records, including explicit air/fluid-removal overrides; overlapping chunks retain valid acknowledged progress. Departing chunks stop receiving live records once the replacement subscription commits. On return they receive a fresh baseline even if the client cached earlier edits.

Snapshots read latest records under a revision watermark. Changes made during a partial scan are picked up on another pass. New positions added during that scan are included on the next pass. One reliable batch awaits acknowledgement at a time, with at most 64 records. Partial large chunks rotate fairly rather than monopolizing delivery. Timeout/failure restarts synchronization. The global journal remains available for the optional legacy mode; unrelated journal overruns do not restart the chunk-relevant path.

Server budgets on the component:

- **Max Network Chunk Checks Per Tick**: 256 by default.
- **Max Network Cell Scans Per Tick**: 256 by default, including records skipped because their revision is already acknowledged.
- **Network Relevancy Padding**: additional rings/layers beyond data and unload radii.
- **Max Network Subscription Checks Per Tick**: 4,096 by default. Caps direct spatial lookups and appended-key replay during subscription construction.
- **Network Subscription Budget Ms**: 0.25 ms by default, a soft per-component refresh budget. Timing is checked in groups of 32 operations; allocation/final swap costs and scheduling can exceed it. This is separate from record scan/send budgets.
- **Network Subscription Rebuilding**, **Last Network Subscription Work Ms** and **Last Network Subscription Checks**: server diagnostics. They are not replicated to clients.
- **Received Network Record Count**: lifetime diagnostic count of records received in batches; explicit request-result corrections are separate.

Interest-box construction now runs across component ticks. It visits candidate coordinates in deterministic center-out axis order with direct index lookups, rather than sorting every relevant edited chunk. The old subscription stays active while a replacement is staged. Added keys are replayed after the spatial pass so an edit created behind its scan cursor is not lost. The completed list swaps atomically on the game thread; older copied progress may safely replay revisions that the client already received.

Overlapping movement is coalesced: the current build finishes and the next refresh follows the latest location, avoiding perpetual restarts during walking. Disjoint teleports or pawn loss discard obsolete staging. A first synchronization header establishes the session before lengthy construction, preventing begin-sync retries from restarting the build. Pending requests retain their existing result/rollback lifecycle.

When a replacement commits, **World Synchronized** temporarily clears and **On World Synchronized** fires again after acknowledged catch-up. During construction it continues to describe the old active subscription. This reports edited-state delivery, not chunk collision/mesh readiness. Newly entered geometry can initially show cached/base data until its snapshot arrives; game input/spawn policy should respect both synchronization and terrain readiness. Direct responses to a player's own validated request can include that target's correction independently of subscriptions.

Existing visited-chunk overrides remain cached on the client across terrain unload. Distant *new* changes are withheld, then refresh that cache on reentry. This bounds network delivery, not all client cache memory. There is no disk/save eviction or deletion. World seed changes retain the existing generation reset behavior. Generator/assets, dimensions, transform and streaming settings must match peers; do not change chunk dimensions within an active generation. Choose legacy global mode in component defaults if needed; changing delivery mode in C++ during a session requires restarting synchronization.

Costs and limits: rebuild work scales with the candidate 3D box, not the global number of edited chunks, and is bounded per refresh. Huge vertical regions can take many slices; coalescing intentionally trades temporary interest lag for guaranteed progress. The normal component tick interval is 0.05 seconds, and refreshes also wait for an outstanding batch ACK. More slices therefore add readiness latency. Global append-key backlog is consumed incrementally, not dropped. The key list uses extra server memory, and staging uses temporary per-player arrays/maps. Initial snapshots remain bandwidth/RTT-limited, and global history plus visited-client caches grow with modified positions. No large-radius frame-rate, maximum-player or bandwidth guarantee is made. There is no packet-loss or rendering test in this change.


---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
