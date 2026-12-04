# Startup terrain preloading

VWVWorldActor can load a small region before a character exists, then notify
Blueprint or C++ that it is ready. It uses the existing 3D streaming queues,
background data/mesh jobs, processing budgets and persistent edits.

## Blueprint setup

1. In your GameMode, suppress automatic pawn spawning (for example, set Default
   Pawn Class to None and spawn your character explicitly). This feature does
   not replace the GameMode or automatically prevent its usual pawn spawn.
2. Keep the voxel actor's Runtime Streaming enabled. In World > Startup Preload,
   set the horizontal radius and vertical layers above/below. The defaults are
   two chunks horizontally, zero above and one below, clipped to world Z bounds.
3. In the GameMode or loading-screen controller, obtain the voxel actor and bind
   On Terrain Preload Completed and On Terrain Preload Failed before starting.
4. Call Start Terrain Preload At Location with your spawn area's world-space
   location, or assign Preload Anchor and call Start Terrain Preload. Location
   selection falls back to an existing pawn, then the first Player Start sorted
   by name, then the voxel actor's location. Use an explicit anchor/location if
   the GameMode chooses between multiple Player Starts.
5. On Terrain Preload Completed, Spawn Actor From Class using your character
   class and spawn transform, then Possess it with the player controller. Hide
   the loading widget/unpause when appropriate. The event's World Location is
   the requested area reference, not a computed safe floor/capsule location.

The basic flow is:

    BeginPlay -> bind completion/failure -> show loading widget -> start preload
    OnTerrainPreloadCompleted -> spawn character -> possess -> dismiss loading
    OnTerrainPreloadFailed -> show reason / retry / return to menu

Alternatively, enable Preload Terrain On Begin Play on the actor. It takes
precedence over Generate On Begin Play, while remaining disabled by default for
existing worlds. Manual start after binding avoids dependence on BeginPlay order.
Late listeners can inspect Terrain Preload State: Ready means it already finished.

## Completion contract

During Loading, only the configured preload region is desired. Generation is
centered on the chosen location, independently of a controller or pawn. Chunks
outside the normal mesh radius are still meshed when required by this region.
After completion, normal runtime radii resume; the area remains the streaming
center until a pawn is available, then streaming follows that pawn as usual.

Completion fires once per request after all target chunks have data and committed
meshes, their remesh work has settled, and configured readiness requirements are
met. Empty/enclosed chunks count as processed without unnecessary mesh components.
Wait For Preload Decorations also waits for decoration batches to be committed;
it does not wait on a GPU fence or guarantee a particular frame has been displayed.

Preload Collision is enabled by default. Target chunks finish collision cooking
synchronously during their bounded chunk commits, and readiness requires valid
physics meshes/state wherever collision triangles are required. This avoids
accepting an intermediate async cook. Generation and meshing still run on workers;
ordinary gameplay streaming retains async collision cooking. Dense startup chunks
can make individual commits exceed a frame budget, so keep the initial radius
small. Disable this option only when the consumer does not need terrain collision,
such as a free camera. Non-colliding block definitions remain non-colliding.

A manual request reuses cached voxel data. Existing target colliders created by
async cooking are recommitted once when collision readiness is requested. Starting
another request replaces the loading gate without erasing saved block edits.
Clearing/regenerating the world or ending Play cancels the old gate, preventing
its completion delegate from firing against a replaced world.

The actor temporarily allows its streaming tick while paused during loading and
restores its earlier policy when the request ends. A small readiness sweep is
limited to 16 chunks and approximately 0.25 ms per tick, separate from generation
budgets; individual native operations remain indivisible.

## Progress and failures

Terrain Preload State exposes Idle, Loading, Ready, Failed and Cancelled. Use
Get Terrain Preload Progress for a loading widget; it stays below 1 until the
completion contract is met. Preload Ready Chunks / Preload Total Chunks show the
last readiness sweep. Always use the completion event/state to spawn the pawn.

Preload Timeout Seconds defaults to 120; zero disables it. Invalid configuration,
unsupported/nonfinite locations, failed collision cooking or timeout set Failed,
store Preload Failure Reason and broadcast On Terrain Preload Failed. Cancel
Terrain Preload cancels the loading gate and resumes normal streaming; it does
not erase generated terrain or saved edits.

This is a CPU-side terrain readiness gate, not asset loading, multiplayer login
coordination, a save-game manager or automatic safe-spawn selection. Existing
worlds retain their current startup behavior until the option/API is used.

Implemented in VWVWorldActor.h/.cpp. Per user instruction, no builds, automated
checks/tests or runtime verification were run for this change. Rebuild/restart
the editor, then verify the Blueprint flow in PIE.


---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
