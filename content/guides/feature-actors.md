# Interactive actors inside voxel features — November 17, 2026

## Authoring

Open a Feature Shape asset, select a part and variation, enable painting and choose **Place actor**. Choose an Actor Blueprint class in the actor picker, then left-click a voxel face or the construction plane. The entry is centered in that voxel’s XY footprint. Cyan wire boxes show actor pivots/placement locations; right-click a cyan box to remove an authored entry. This authoring removal is different from destroying an actor in gameplay. Actor meshes/construction scripts are not executed in the shape preview.

In Details > Parts > Variants > Actors, adjust Actor Class, Local Transform and Terrain Radius. Local translation is in voxels; rotation is relative to the feature attachment, and actor scale is its ordinary relative scale. A floor at local voxel Z=0 has its top at Z=1, so furniture resting on it normally starts at local Z=1. Terrain Radius controls which nearby chunks must finish before spawning. Save the shape asset so its persistent shape/entry GUIDs are retained. Copying actor entries in Details repairs duplicate entry GUIDs; duplicating a whole shape asset generates a new shape identity.

Use the shape in the existing biome Features list. Actor entries are selected with the same random variation as that variation’s voxel blocks. Surface and underground features reuse their existing acceptance, attachment and exclusion planning. An actor-only shape is supported. No biome assets are changed automatically.

## Runtime

The VWVWorldActor now owns a FeatureActors component. Only the authority creates gameplay actors; clients receive normal actor replication. The manager defaults to replicating spawned actors, while the class remains responsible for replicating its gameplay properties and component state and validating interactions. Actors use their class’s network relevancy, not the world actor’s always-relevant policy.

Generation workers carry native class paths and transforms only. Actor classes load asynchronously, then spawning occurs on the game thread after the relevant terrain chunks finish. Actor streaming is constrained by Activation Radius and the world’s collision radius. Defaults are a 3-chunk horizontal activation radius, at most 512 active actors, 2 operation attempts per tick and a .5 ms scheduling budget. A single actor construction cannot be interrupted and can exceed that budget. Spawn collisions defer the attempt rather than changing the authored placement. Cave entries inherit the existing floor/wall/ceiling basis.

A stable placement ID includes world ID, effective seed, persistent shape ID, entry ID, biome ID and feature anchor. It excludes chunk loading order and actor object names. Keep SaveWorldId and the generation configuration stable for a saved world. Changing the seed/world identity or intentionally creating new authored entries creates different placements.

A gameplay Destroy Actor call on the server records a permanent destruction tombstone automatically. Streaming out, regeneration and world teardown remove actors through a separate retirement path and do not create tombstones. Reloaded chunks cannot recreate a tombstoned placement. World teardown is not an automatic disk save; save first.

## Saving and loading: simplest path

Use the VWVWorldActor Blueprint functions:

- **Save World Changes To Slot(Slot Name, User Index)** writes sparse voxel/fluid overrides plus generated actor records/tombstones into a standard SaveGame slot. Check its boolean and Error output. It does not serialize generated chunks. This convenience path is synchronous and may hitch for large saves.
- **Load World Changes From Slot(Slot Name, User Index)** validates world ID, effective seed and format, restores records, regenerates terrain and releases the actor-spawn gate. Configure the saved world’s seed/identity before loading.

For an existing world, set FeatureActors > **Wait For Save Restore** before generation can spawn actors. Restore the save before releasing this gate. For a new world with no save, call **Finish Restoring Actors** explicitly when using the gate. This prevents an early-spawn flash during asynchronous load.

Destruction survives reloading a save only when that save actually contains the destruction record. The system cannot persist an unsaved destruction after application shutdown. Keep all tombstones in your saved world; do not discard them when their chunks unload.

## Existing/custom save backends

FVWVWorldSaveBatch is now format 2, with **ActorChanges** alongside **Changes**. Version 1 voxel-only saves remain accepted. Upsert ActorChanges by PlacementId, preserving bDestroyed records. Save both arrays before calling Complete World Changes Save with success. Existing Blueprint handlers that only copy the Changes array MUST be extended to retain ActorChanges; otherwise they cannot persist actor destruction. Alternatively use the slot helpers above.

Actor and voxel edits share the existing request/acknowledgement transaction. Actor-only batches work. Failed saves are retried. Acknowledging an older actor-state record cannot erase a later destruction revision. Queue Existing World Changes For Save also queues the known actor records for a new save destination. Restoring refuses invalid IDs, duplicate IDs, conflicting unsaved records, invalid state payloads and incompatible world metadata before mutation. Tombstones already present in memory are not overwritten by a later live-state upsert.

## Chest contents, beds and custom state

Destruction tracking needs no interface. To preserve custom actor data across unloading, implement **VWVFeatureActorPersistence** on the actor:

1. **Capture Feature State** returns a game-owned SaveGame object containing its persistent fields.
2. **Restore Feature State** receives that object after actor construction and restores those fields. Replace current contents rather than appending them.
3. After contents/ownership change, call FeatureActors > **Mark Actor State Dirty(Actor)** to notify incremental save logic. Saving through the slot helper also captures all active actors. Capture failure retains the live actor rather than intentionally discarding its state.

The plugin serializes that SaveGame object to a byte payload. Max Actor State Bytes limits one payload (default 1 MiB). It does not automatically inspect arbitrary inventory components. Restore currently happens after FinishSpawning/BeginPlay; actor initialization must avoid irreversible external side effects or unconditional loot drops on every spawn. A pre-BeginPlay restoration hook is not implemented.

UltimateVoxelWorlds does not depend on SurvivalGameplayPack. For an SGP chest, make a host-project Blueprint child/adapter that implements the VWV persistence interface and uses the inventory’s existing save representation. Keep that bridge outside both core plugins. The same pattern works for bed ownership and other game-specific furniture data.

## Known scope

- Intended for stationary interactive props/furniture. General moving entity persistence, unique global POI planning, and actor-transform saves are not provided.
- Preserving actor data requires implementing the optional state interface; actors without it regenerate their class defaults when streamed back in.
- Full Blueprint actor mesh preview, transform gizmos, and interactive multiplayer verification remain future/manual checks. Designer markers and placement are implemented.
- Class availability/cooking, replication of class-specific variables, constructor cost and live streaming performance need checking in the host game.
- No existing world, graph, biome, shape or gameplay Blueprint asset was overwritten, and no dependencies between the two core plugins were added.

## Files

Runtime: VWVFeatureShapeAsset.h/.cpp, VWVFeatureActorComponent.h/.cpp, VWVFeatureActorPersistence.h/.cpp, VWVWorldChangesSaveGame.h, VWVWorldSaveTypes.h, VWVWorldActor.h/.cpp, VWVWorldActorSaving.cpp, VWVUndergroundGeneration.h/.cpp and VWVFeatureCandidateCache.cpp.
Editor: VWVFeatureShapeAssetEditor.h/.cpp, VWVFeatureShapePreviewViewport.h/.cpp, Tests/VWVFeatureActorTestTypes.h, Tests/VWVFeatureActorTests.cpp and the extended VWVFeatureShapeBrushTests.cpp.



---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
