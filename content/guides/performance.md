# Performance and rendering budgets

Generation throughput, frame time and graphics quality are separate measurements. A larger worker count can shorten startup without improving a scene limited by GPU rendering. Configure the world actor's bounded generation, integration, mesh, decoration and collision budgets together.

## Measured release-candidate scene

The Windows Development demo was measured on an AMD Radeon RX 6800M at 1920×1080, seed 43, horizontal radius 20 and 16×16×356 chunks. All 3,362 requested chunks were resident. Bounded ocean/cave follow-ups remained active. Screenshots were disabled in the timing run; GPU CSV instrumentation was enabled.

| Measurement | Ahead | Down |
|---|---:|---:|
| Ten-second view average FPS | 50.0 | 58.5 |
| CSV average frame interval, 300 frames | 19.97 ms | 16.99 ms |
| Game-thread work | 2.05 ms | 2.20 ms |
| Render-thread work | 5.81 ms | 6.71 ms |
| GPU frame time | 18.09 ms | 15.20 ms |
| GPU Shadow Depths pass | 5.98 ms | 3.89 ms |

Thread and GPU timelines overlap; do not add them together. Nested GPU passes can also overlap. These figures characterize one dense forest and hardware/configuration combination, including profiler overhead. They are not a multiplayer, editing, long-duration stability or fixed 60-FPS guarantee. The project's 20-radius/60-FPS acceptance target remains open.

## Preserve appearance first

- Keep compatible faces merged with **Use Greedy Meshing**. **Batch Terrain By Material** combines sections with the same material object and collision policy. Both are enabled in the measured scene.
- Use chunk streaming and mesh/collision distances appropriate to the visible world. Very tall chunks can cover large regions of hidden underground terrain in one primitive's bounds. Changing dimensions also changes streaming granularity and requires matching network configuration.
- Keep actor/component pooling and local edit rebuilds enabled. These address allocation, integration and editing costs; they do not remove a GPU shadow bottleneck.
- Check mesh-decoration bounds, cull distances, instance counts, material cost and shadow flags. The included tree-bush decoration casts shadows and uses vertex displacement. Its exact contribution needs a targeted comparison; pass timings alone do not assign the entire shadow cost to that mesh.
- Some included grass/flower meshes have Nanite enabled in their own assets. The voxel engine and decoration system do not require Nanite. Validate your chosen mesh/rendering path on supported hardware.

Reducing shadow quality, foliage range/density, anti-aliasing cost or render resolution can change appearance. Those are explicit project quality decisions; this plugin does not silently apply them to consumer projects. Renderer settings live in the supplied demo wrapper and your own project, not per-voxel UObject data.

## Editor generation

Manual **Regenerate World** runs bounded asynchronous work. In editor builds, a weak core-ticker fallback advances that existing work when the level viewport is not ticking, requests redraws when meshes/decorations publish and yields to normal viewport ticks. It suspends during PIE and is removed on clear, world cleanup, actor destruction or module shutdown. It does not enable actor ticks or simulate a second game world.

The optional underground showcase uses a 441-chunk bounded preview and a non-destructive Y cutaway selected from generated cave data. Lower **Preview Radius** and **Max Chunks Per Regenerate** for a smaller inspection. No cave graph change is required to move the cut plane.

See [release validation](../integration/status.md) for exact executed checks and remaining gates.


---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
