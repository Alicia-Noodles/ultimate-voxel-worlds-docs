# Ray-tracing participation controls

The earlier clean rendered capture recorded RayTracing_FinishGatherInstances at
4.246 ms per frame on average. That identifies ray-tracing scene preparation as
an investigation target; it does not attribute the cost to grass alone. Terrain,
fluids and HISM decorations now have independent participation controls so their
contributions can be compared in the same loaded world.

On VWVWorldActor, open World > Rendering > Ray Tracing:

- Terrain Visible In Ray Tracing: includes terrain and temporary block edit
  previews.
- Water Visible In Ray Tracing: includes generated fluid mesh components.
- Mesh Decorations Visible In Ray Tracing: includes grass, pebbles and other
  existing HISM decoration components.

All three default to enabled, preserving existing saved worlds' behavior.
Details-panel edits update existing components immediately. Undo reapplies the
restored settings. Newly streamed, edited and regenerated components use the
current settings before registering their render state.

Blueprint/C++ can call SetRayTracingVisibility(Terrain, Water, MeshDecorations),
which applies all three settings to existing components. After assigning the
properties directly, call RefreshRayTracingVisibility; the same function is
available as an editor button. Use these functions on the game thread. There is
no per-frame scan and no terrain regeneration for a participation change.

Disabling participation preserves normal mesh rendering, HISM instances, material
animation, cull distances, raster shadow flags, collision and voxel data. It can
change hardware ray-traced shadows/reflections and hardware Lumen occlusion or
lighting. Compare the appearance as well as CPU time. This is not a global ray
tracing switch, a Nanite dependency, or a guarantee that every engine ray-tracing
task disappears. Software lighting and raster work can still have substantial
costs.

For a short isolation check, hold the same pawn/camera position after streaming
settles. Record all-enabled, decorations-excluded, water-excluded and
terrain-excluded states separately, restoring all-enabled between comparisons.
Change only one group at a time and allow render-state rebuilds and lighting to
settle before measuring. Toggling many components creates one-time render-state
work; do not compare the toggle frame. Use render-thread timing and the
RayTracing_FinishGatherInstances scope, along with appearance checks. Keep the
same GameMode, viewport resolution and rendering settings.

Generated component tags VoxelTerrain, VoxelFluid, VoxelEditPreview and the
existing VoxelMeshDecoration tag allow diagnostic tools to identify the groups.
They do not affect generation or overlap rules.

Source: VWVWorldActor.h/.cpp and VWVWorldActorDecorations.cpp. The existing
Decorations.PlacementAndActorLifecycle check now verifies defaults, new HISM
creation with ray tracing excluded, all eight participation combinations on real
terrain/fluid/HISM components, unchanged data/instance/component identity, and
inheritance during block-edit remeshing. NullRHI validation checks component
wiring; rendered cost and lighting differences require a rendered follow-up
after the main module reload. Actual build/test/reload results are recorded in
WORKLOG.md. No material-section merging is included in this pass.

## Executed validation and stationary comparison

The isolated UE 5.8.2 Development Editor build passed (56.41 s). Two later
test-only incremental builds passed (18.19 s and 19.32 s). The existing focused
Decorations.PlacementAndActorLifecycle check initially exposed two fixture
mistakes: checking before the fluid mesh commit, and expecting two new grass
instances while the fixture also enabled four decorated sides. Those expectations
were corrected. The final single check passed in 0.115 s with zero warnings,
failures or not-run tests, commandlet exit 0. No broad suite or packaged build ran.
Report: Saved/Automation/RayTracingControls/index.json. Before-source, failed
fixture reports and validated SHA256 manifest are preserved under
Saved/Recovery/RayTracingControls_20261110.

The main runtime/editor DLLs had already been rebuilt at 00:39 UTC on November 11
and loaded at 01:40 UTC. Live native readback confirmed all three new properties
on the saved world actor, so another rebuild/restart was unnecessary.

One stationary PIE isolation capture then completed: five 10-second phases,
discarding the first four seconds of each for settling. The same camera held
position (0,310,3082 cm); generation had settled before recording. Every phase
retained 2601 data chunks, 841 mesh jobs and 582794 decoration instances. Only
one group's ray-tracing participation changed at a time. All-enabled was repeated
at the end to assess drift.

| Participation state | Gathering CPU mean | Render-thread mean | GPU mean | Observed FPS |
|---|---:|---:|---:|---:|
| All enabled | 3.345 ms | 16.250 ms | 14.112 ms | 49.34 |
| Decorations excluded | 3.053 ms | 17.885 ms | 8.852 ms | 55.87 |
| Water excluded | 3.898 ms | 20.735 ms | 14.161 ms | 48.20 |
| Terrain excluded | 0.046 ms | 17.386 ms | 14.205 ms | 57.51 |
| All enabled, repeat | 3.684 ms | 19.823 ms | 14.359 ms | 50.42 |

Gathering is the matching CSV scope
Exclusive/RenderThread/RayTracing_FinishGatherInstances, not total ray-tracing CPU.
Terrain clearly dominates this specific CPU scope in this view (about 99% lower
when excluded). Decorations have a smaller gathering-CPU contribution but their
exclusion substantially reduces observed GPU time. Water exclusion shows no
benefit in this view; this does not establish water cost in every scene.

Render-thread means drift between the two all-enabled phases, so these short
sequential samples are not an exact causal FPS prediction. Counts and camera were
fixed, but sky/lighting and system background load were not frozen. Changing
hardware-ray-tracing participation can also change lighting/reflections, so the
excluded states are rendering tradeoffs. Sustained 60 FPS is not established.
The next terrain optimization to investigate is reducing compatible material
sections and mesh-batch setup while retaining terrain ray-tracing participation.

Capture used temporary PIE settings 16x16x95, vertical radius 0, data radius 25,
mesh radius 14, collision -1; ray tracing 1, screen percentage 71, VSync/MaxFPS 0,
Lumen method 1 and virtual shadows enabled. The original saved editor settings
were 16x16x356, vertical radius 1, data radius 20, mesh radius 10 and collision 3.
Native readback after stopping owned PIE confirmed those saved settings and all
three enabled flags remained intact. No map, asset, material or saved rendering
setting was changed by the capture.

Capture completed with no errors/cleanup errors; flags, pawn position/movement/
collision/input were restored, the callback unregistered, Trace.Stop succeeded,
and the CSV finalized before PIE was stopped. Artifacts:
Saved/Profiling/UVW_RTIsolation_20261111/{capture.json,summary.json,analysis.txt,
capture.utrace,settings_verified.json}; source CSV Profile(20261110_205328).csv.
Drivers: Scripts/MeasureVoxelRayTracingCost.py and AnalyzeVoxelRayTracingCost.py.
The original capture's world_settings field was sampled before temporary
overrides; settings_verified.json records native observed applied/restored values.
The driver now records both original and applied values for future runs.


---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
