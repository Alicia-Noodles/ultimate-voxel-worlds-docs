# Release scope and limitations

Copyright 2026 ParallelBeamStudio. All Rights Reserved.

- Initial target: Windows 64-bit, Unreal Engine 5.8 (validation engine 5.8.2). Other engines/platforms require separate build and runtime validation.
- The current solid palette uses byte-sized indices: at most 255 non-air registered block IDs per world. The fluid palette likewise uses byte-sized IDs. Stable definition names, not those indices, are used for persistent identity.
- Chunk dimensions, generation queues, caches, mesh/collision work, fluid steps and network delivery have exposed limits. An arbitrarily large radius/dimension is not a performance guarantee.
- Static ocean/cave proofs are spatially bounded. A proof that needs unavailable fields or exceeds its search bound stays unresolved; no dry edge is invented. Delayed retries can change when a previously pending region becomes visible.
- Live fluid spreading/reactions are bounded cellular rules, not pressure, full hydrology, realistic volume conservation, river routing or a general-purpose fluid solver.
- The plugin exposes fluid queries and buoyancy components. Swimming and a replicated boat/gameplay framework are not included automatically.
- Your game owns save lifecycle. Optional synchronous SaveGame slot helpers are supplied; custom incremental backends must persist changed-voxel batches and feature actor tombstones where used.
- Client/server generation assets/configuration must match. Seed replication alone does not synchronize different authored assets.
- The portable flying-pawn input example demonstrates standalone editing; production multiplayer input uses the owned editing component.
- User-provided voxel materials must support the UV/face conventions they select. Non-solid leaves/decorations and fluids have different collision behavior from solid terrain.
- Demo lighting/material quality depends on the project's rendering settings and hardware. The plugin should not silently override another project's renderer to imitate a screenshot.
- Sustained 60 FPS at a 20-chunk radius has not yet been established by the available validation. No fixed hardware/player-count/performance guarantee should be advertised until a reproducible matching benchmark passes.

## Release candidate status

This preparation is version `1.0.0-rc.3`. Its Win64 Editor/Development/Shipping plugin build, clean-install 100-test suite and short normal-windowed cooked startup/palette/torch check passed; see [the validation record](../integration/status.md). An offscreen startup reset the D3D12 device. Long-session GPU stability, owner visual acceptance and final listing submission remain separate gates. A successful editor compilation or an older test report alone does not establish that a later candidate is publish-ready.


---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
