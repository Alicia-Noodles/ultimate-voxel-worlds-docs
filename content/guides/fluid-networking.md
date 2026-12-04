# Multiplayer fluid editing

Use the existing **VWV Block Edits** component on the owning replicated Pawn or PlayerController.

- **Request Fluid Edit** takes voxel coordinates and a registered fluid ID. A nonempty ID places a full source. `None` removes fluid.
- **Request Fluid Edit At Hit** converts a voxel-world hit. Adjacent=true selects the placement side; set false when targeting the hit cell. Fluids normally have no collision, so removing a pool generally requires coordinates from your own targeting logic.
- A positive request ID means submitted, not accepted. Use **On Block Edit Result** for approval/rejection. Zero exposes **Last Request Failure Reason**. Block and fluid requests share pending limits, rate limits, sequencing and results.
- Override **Can Player Edit Fluid** on the world for permissions, inventory or claims. This is separate from **Can Player Edit Block**. The default permits edits after generic validation.

Authority validates ownership, generation, initial sync, rate, registered ID, loaded target/ray data, bounds, reach, visibility, occupancy and permission. Fluid cannot replace solid terrain or overwrite a different fluid. Full-source placement is exposed to clients; arbitrary levels/source/direction remain authority-owned. Fluid edits are not predicted. Clients do not run the fluid solver.

Fluid changes use the existing latest-per-position history, revision journal, acknowledged batches and initial baseline. Server WriteFluidCell publishes placement, removal, level/source/direction changes and reaction consumption; reaction-created blocks use the existing block path. Restored fluid-only records and existing packed/legacy fluid overrides are included. Save acknowledgements are independent of network delivery. No per-fluid Actors or tick functions are added.

Client application updates sparse overrides, loaded fluid cells and affected mesh boundaries without dirtying client saves. Fluid-only updates avoid rebuilding unchanged solid terrain. Fluid simulation activation covers the union of server player streaming regions under the existing budgets.

Both peers still need matching assets/settings, including the same registered fluid IDs/materials. Generated oceans remain deterministic local generation; only changes travel over the network. Blueprint sample keyboard wiring is not changed automatically: replace direct client SetVoxelFluidAt calls with Request Fluid Edit, and do not send fluid IDs to Request Block Edit.

Delivery now defaults to [chunk relevancy](network-relevancy.md); server history still grows with modified positions. Legacy global delivery can overrun its bounded journal and trigger baseline restart; no bandwidth or 20-chunk/60-fps claim is made. Batches are not atomic cross-cell reaction transactions, so adjacent changes can briefly arrive in different batches. Reaction visual/audio events and boat physics are not replicated by this change. No new solver, swimming or UI is added.

Basic validation uses the isolated headless dedicated-server/two-client scenario in VWVNetworkIntegrationTests.cpp. It checks source requests, delivery to the distant peer, authoritative level changes, baseline restart, permission rejection, removal and client save cleanliness, alongside previous block checks. It does not exercise actual keyboard bindings, visual rendering, live flow/reaction simulation, fresh late connections, packet loss, multi-process networking or large-world performance.

Additional executed validation, November 14: the same scenario with `-VWVFluidLoad` enabled real server simulation in two bounded basins at the separate player regions, plus 32 water/lava contacts on elevated shelves. After eight seconds, the solver had created 614 non-source fluid cells and all 32 expected solid reaction products. One client restarted its baseline during live simulation. Simulation was then paused to make the final comparison exact: both clients matched the server across 15,884 cell/client comparisons of blocks, fluid IDs and packed level/source/direction state, with clean client save queues. The report records one success, zero warnings and zero failures (`Saved/MultiplayerValidation/FluidLoadReport/index.json`; log `Saved/Logs/FluidLoadTest_20261114.log`). The isolated host build succeeded in 11.14 seconds. No production-code fix was needed.

This validates a bounded load in one-process headless PIE with real networked worlds; it does not establish rendering performance, network-loss/latency behavior, journal-overrun recovery, a new late connection, sustained large-world throughput or a maximum supported fluid/player count. The 0.02-second final drain observed in this run is a local fixture result, not an internet-latency guarantee.


---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
