# VWVWorldActor

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVWorldActor.h`

[Download exact header](../headers/runtime/VWVWorldActor.h)

Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.

## EVWVCutawayAxis { #evwvcutawayaxis }

`ENUM` · source line 35

No source description is supplied. Consult the declaration and implementation before use.

```cpp
enum class EVWVCutawayAxis : uint8 { X,Y,Z };
```

??? info "Unreal metadata"

    ```cpp
    UENUM(BlueprintType)
    ```

## EVWVTerrainPreloadState { #evwvterrainpreloadstate }

`ENUM` · source line 38

No source description is supplied. Consult the declaration and implementation before use.

```cpp
enum class EVWVTerrainPreloadState : uint8 { Idle,Loading,Ready,Failed,Cancelled };
```

??? info "Unreal metadata"

    ```cpp
    UENUM(BlueprintType)
    ```

## FVWVWorldMapSample { #fvwvworldmapsample }

`STRUCT` · source line 49

No source description is supplied. Consult the declaration and implementation before use.

```cpp
struct FVWVWorldMapSample;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT(BlueprintType)
    ```

## FVWVWorldMapSample::TerrainHeight { #fvwvworldmapsample-terrainheight }

`PROPERTY` · source line 54

Resolved terrain surface height in voxel Z for this map sample.

```cpp
int32 TerrainHeight=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Map")
    ```

## FVWVWorldMapSample::BiomeId { #fvwvworldmapsample-biomeid }

`PROPERTY` · source line 56

Stable biome name used by generation rules, graph references and saved world identity.

```cpp
FName BiomeId=NAME_None;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Map")
    ```

## FVWVWorldMapSample::WaterSurface { #fvwvworldmapsample-watersurface }

`PROPERTY` · source line 58

Resolved fluid surface elevation in voxel Z; INDEX_NONE indicates no resolved water surface.

```cpp
int32 WaterSurface=INDEX_NONE;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Map")
    ```

## FVWVWorldMapSample::FluidId { #fvwvworldmapsample-fluidid }

`PROPERTY` · source line 60

Stable fluid definition name; None indicates no fluid where supported.

```cpp
FName FluidId=NAME_None;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Map")
    ```

## FVWVGenerationStats { #fvwvgenerationstats }

`STRUCT` · source line 113

Cumulative worker CPU time is separate from elapsed streaming/frame time. Reset on regeneration.

```cpp
struct FVWVGenerationStats;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT(BlueprintType)
    ```

## FVWVGenerationStats::DataChunks { #fvwvgenerationstats-datachunks }

`PROPERTY` · source line 118

Number of chunk-data generation results included in these statistics since reset.

```cpp
int32 DataChunks=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::MeshChunks { #fvwvgenerationstats-meshchunks }

`PROPERTY` · source line 120

Number of chunk-mesh generation results included in these statistics since reset.

```cpp
int32 MeshChunks=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::DataMs { #fvwvgenerationstats-datams }

`PROPERTY` · source line 122

Cumulative CPU milliseconds spent generating chunk block/data fields; not elapsed frame time.

```cpp
double DataMs=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::WaterMs { #fvwvgenerationstats-waterms }

`PROPERTY` · source line 124

Cumulative CPU milliseconds spent resolving generated water data.

```cpp
double WaterMs=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::OceanRefreshJobs { #fvwvgenerationstats-oceanrefreshjobs }

`PROPERTY` · source line 126

Completed fluid-only cave-water follow-ups, including attempts that remain unresolved.

```cpp
int64 OceanRefreshJobs=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::OceanRefreshStalls { #fvwvgenerationstats-oceanrefreshstalls }

`PROPERTY` · source line 128

Follow-ups with neither resolved cells nor native search-frontier progress.

```cpp
int64 OceanRefreshStalls=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::OceanRefreshMs { #fvwvgenerationstats-oceanrefreshms }

`PROPERTY` · source line 130

Cumulative worker elapsed milliseconds for fluid-only follow-ups, also included in WaterMs.

```cpp
double OceanRefreshMs=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::OceanRefreshResolvedCells { #fvwvgenerationstats-oceanrefreshresolvedcells }

`PROPERTY` · source line 132

Pending cells resolved into proven water, a static pool or proven dry air by follow-ups.

```cpp
int64 OceanRefreshResolvedCells=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::PaletteMs { #fvwvgenerationstats-palettems }

`PROPERTY` · source line 134

Cumulative CPU milliseconds spent resolving biome/block palettes during generation.

```cpp
double PaletteMs=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::FeatureMs { #fvwvgenerationstats-featurems }

`PROPERTY` · source line 136

Cumulative CPU milliseconds spent generating voxel features/decorations data.

```cpp
double FeatureMs=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::MeshMs { #fvwvgenerationstats-meshms }

`PROPERTY` · source line 138

Cumulative CPU milliseconds spent building mesh data on generation workers.

```cpp
double MeshMs=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::SnapshotMs { #fvwvgenerationstats-snapshotms }

`PROPERTY` · source line 140

Cumulative milliseconds spent preparing the immutable snapshots used by mesh generation.

```cpp
double SnapshotMs=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::MaxSnapshotMs { #fvwvgenerationstats-maxsnapshotms }

`PROPERTY` · source line 142

Largest single mesh-snapshot preparation time in milliseconds since statistics reset.

```cpp
double MaxSnapshotMs=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::SnapshotLoadedFaces { #fvwvgenerationstats-snapshotloadedfaces }

`PROPERTY` · source line 144

Number of neighbor faces resolved from already loaded data while building mesh snapshots.

```cpp
int64 SnapshotLoadedFaces=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::SnapshotFallbackCells { #fvwvgenerationstats-snapshotfallbackcells }

`PROPERTY` · source line 146

Number of snapshot cells that required fallback sampling rather than already loaded voxel data.

```cpp
int64 SnapshotFallbackCells=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::CommitMs { #fvwvgenerationstats-commitms }

`PROPERTY` · source line 148

Cumulative milliseconds spent committing completed generated mesh/results on the game thread.

```cpp
double CommitMs=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::MaxCommitMs { #fvwvgenerationstats-maxcommitms }

`PROPERTY` · source line 150

Largest single result-commit time in milliseconds since statistics reset.

```cpp
double MaxCommitMs=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::SharedFieldHits { #fvwvgenerationstats-sharedfieldhits }

`PROPERTY` · source line 152

Number of generation lookups served by shared field/cache data.

```cpp
int64 SharedFieldHits=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::SharedFieldMisses { #fvwvgenerationstats-sharedfieldmisses }

`PROPERTY` · source line 154

Number of generation lookups that required building/sampling missing shared field data.

```cpp
int64 SharedFieldMisses=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::RegionRefreshes { #fvwvgenerationstats-regionrefreshes }

`PROPERTY` · source line 156

Number of shared generation-region data refreshes performed since statistics reset.

```cpp
int32 RegionRefreshes=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::StreamingTicks { #fvwvgenerationstats-streamingticks }

`PROPERTY` · source line 158

Number of runtime streaming updates recorded since statistics reset.

```cpp
int64 StreamingTicks=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::StreamingMs { #fvwvgenerationstats-streamingms }

`PROPERTY` · source line 160

Cumulative game-thread milliseconds spent in runtime streaming updates; not average frame time.

```cpp
double StreamingMs=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::MaxStreamingTickMs { #fvwvgenerationstats-maxstreamingtickms }

`PROPERTY` · source line 162

Largest runtime streaming update duration in milliseconds since statistics reset.

```cpp
double MaxStreamingTickMs=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::DataIntegrationMs { #fvwvgenerationstats-dataintegrationms }

`PROPERTY` · source line 164

Cumulative game-thread milliseconds spent integrating completed chunk-data results.

```cpp
double DataIntegrationMs=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::MaxDataIntegrationMs { #fvwvgenerationstats-maxdataintegrationms }

`PROPERTY` · source line 166

Largest single chunk-data integration duration in milliseconds since statistics reset.

```cpp
double MaxDataIntegrationMs=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::FluidUnitFaces { #fvwvgenerationstats-fluidunitfaces }

`PROPERTY` · source line 168

Number of source unit fluid faces considered by fluid meshing statistics.

```cpp
int64 FluidUnitFaces=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::FluidMeshQuads { #fvwvgenerationstats-fluidmeshquads }

`PROPERTY` · source line 170

Number of fluid render quads emitted after face merging.

```cpp
int64 FluidMeshQuads=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::FluidSectionsUnchanged { #fvwvgenerationstats-fluidsectionsunchanged }

`PROPERTY` · source line 172

Number of fluid mesh sections whose existing buffers were retained without an upload.

```cpp
int64 FluidSectionsUnchanged=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::FluidSectionsUpdated { #fvwvgenerationstats-fluidsectionsupdated }

`PROPERTY` · source line 174

Number of fluid mesh sections uploaded/updated by completed mesh commits.

```cpp
int64 FluidSectionsUpdated=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::TerrainComponentsCreated { #fvwvgenerationstats-terraincomponentscreated }

`PROPERTY` · source line 176

Number of terrain mesh components created instead of reusing an existing component.

```cpp
int64 TerrainComponentsCreated=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::TerrainComponentsReused { #fvwvgenerationstats-terraincomponentsreused }

`PROPERTY` · source line 178

Number of terrain mesh component allocations avoided through reuse.

```cpp
int64 TerrainComponentsReused=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::TerrainSectionsUnchanged { #fvwvgenerationstats-terrainsectionsunchanged }

`PROPERTY` · source line 180

Number of terrain sections whose existing buffers were retained without an upload.

```cpp
int64 TerrainSectionsUnchanged=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::TerrainSectionsUpdated { #fvwvgenerationstats-terrainsectionsupdated }

`PROPERTY` · source line 182

Number of existing terrain sections updated without recreating their section allocation.

```cpp
int64 TerrainSectionsUpdated=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::TerrainSectionsRecreated { #fvwvgenerationstats-terrainsectionsrecreated }

`PROPERTY` · source line 184

Number of terrain sections that required a new/recreated section allocation.

```cpp
int64 TerrainSectionsRecreated=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::TerrainPlanesBuilt { #fvwvgenerationstats-terrainplanesbuilt }

`PROPERTY` · source line 186

Number of terrain meshing planes rebuilt because their inputs changed or were not cached.

```cpp
int64 TerrainPlanesBuilt=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::TerrainPlanesReused { #fvwvgenerationstats-terrainplanesreused }

`PROPERTY` · source line 188

Number of terrain meshing planes reused from the edit mesh cache.

```cpp
int64 TerrainPlanesReused=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::MeshBatchRefreshes { #fvwvgenerationstats-meshbatchrefreshes }

`PROPERTY` · source line 190

Number of batched mesh render-state refreshes performed during result commits.

```cpp
int64 MeshBatchRefreshes=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::CollisionBatchRefreshes { #fvwvgenerationstats-collisionbatchrefreshes }

`PROPERTY` · source line 192

Number of batched collision refreshes requested by terrain commits.

```cpp
int64 CollisionBatchRefreshes=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::FluidMeshRateDeferrals { #fvwvgenerationstats-fluidmeshratedeferrals }

`PROPERTY` · source line 194

Number of fluid mesh rebuilds postponed by fluid mesh rate/work limits.

```cpp
int64 FluidMeshRateDeferrals=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::CollisionCommitDeferrals { #fvwvgenerationstats-collisioncommitdeferrals }

`PROPERTY` · source line 196

Number of collision updates postponed by collision commit limits.

```cpp
int64 CollisionCommitDeferrals=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::FluidBandsBuilt { #fvwvgenerationstats-fluidbandsbuilt }

`PROPERTY` · source line 198

Number of fluid mesh bands rebuilt rather than reused from the edit cache.

```cpp
int64 FluidBandsBuilt=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::FluidBandsReused { #fvwvgenerationstats-fluidbandsreused }

`PROPERTY` · source line 200

Number of unchanged fluid mesh bands reused from the edit cache.

```cpp
int64 FluidBandsReused=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::StreamingMeshPoolHits { #fvwvgenerationstats-streamingmeshpoolhits }

`PROPERTY` · source line 202

Number of streaming mesh-component requests satisfied by the reusable component pool.

```cpp
int64 StreamingMeshPoolHits=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::StreamingMeshesPooled { #fvwvgenerationstats-streamingmeshespooled }

`PROPERTY` · source line 204

Number of mesh components returned to the streaming reuse pool.

```cpp
int64 StreamingMeshesPooled=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVGenerationStats::ResponsiveDataDeferrals { #fvwvgenerationstats-responsivedatadeferrals }

`PROPERTY` · source line 206

Number of data tasks deferred to keep interactive/mesh work responsive.

```cpp
int64 ResponsiveDataDeferrals=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation")
    ```

## FVWVRayTracingParticipation { #fvwvraytracingparticipation }

`STRUCT` · source line 247

On-demand renderer participation counts; no scene traversal during normal ticks.

```cpp
struct FVWVRayTracingParticipation;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT(BlueprintType)
    ```

## FVWVRayTracingParticipation::TerrainComponents { #fvwvraytracingparticipation-terraincomponents }

`PROPERTY` · source line 252

Current number of terrain render components found by this on-demand diagnostic query.

```cpp
int32 TerrainComponents=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Rendering")
    ```

## FVWVRayTracingParticipation::RayTracedTerrainComponents { #fvwvraytracingparticipation-raytracedterraincomponents }

`PROPERTY` · source line 254

Number of terrain render components currently participating in ray tracing.

```cpp
int32 RayTracedTerrainComponents=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Rendering")
    ```

## FVWVRayTracingParticipation::WaterComponents { #fvwvraytracingparticipation-watercomponents }

`PROPERTY` · source line 256

Current number of fluid/water render components found by this diagnostic query.

```cpp
int32 WaterComponents=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Rendering")
    ```

## FVWVRayTracingParticipation::RayTracedWaterComponents { #fvwvraytracingparticipation-raytracedwatercomponents }

`PROPERTY` · source line 258

Number of fluid/water render components currently participating in ray tracing.

```cpp
int32 RayTracedWaterComponents=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Rendering")
    ```

## FVWVRayTracingParticipation::DecorationComponents { #fvwvraytracingparticipation-decorationcomponents }

`PROPERTY` · source line 260

Number of mesh-decoration render components found by this diagnostic query.

```cpp
int32 DecorationComponents=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Rendering")
    ```

## FVWVRayTracingParticipation::RayTracedDecorationComponents { #fvwvraytracingparticipation-raytraceddecorationcomponents }

`PROPERTY` · source line 262

Number of mesh-decoration components currently participating in ray tracing.

```cpp
int32 RayTracedDecorationComponents=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Rendering")
    ```

## FVWVRayTracingParticipation::DecorationInstances { #fvwvraytracingparticipation-decorationinstances }

`PROPERTY` · source line 264

Total decoration mesh instances represented by this diagnostic query.

```cpp
int64 DecorationInstances=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Rendering")
    ```

## FVWVRayTracingParticipation::RayTracedDecorationInstances { #fvwvraytracingparticipation-raytraceddecorationinstances }

`PROPERTY` · source line 266

Total decoration instances whose components currently participate in ray tracing.

```cpp
int64 RayTracedDecorationInstances=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Rendering")
    ```

## FVWVFluidEditStorageStats { #fvwvfluideditstoragestats }

`STRUCT` · source line 269

No source description is supplied. Consult the declaration and implementation before use.

```cpp
struct FVWVFluidEditStorageStats;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT(BlueprintType)
    ```

## FVWVFluidEditStorageStats::OverriddenCells { #fvwvfluideditstoragestats-overriddencells }

`PROPERTY` · source line 274

Number of fluid cells represented by persistent/runtime fluid edit overrides.

```cpp
int64 OverriddenCells=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Fluids")
    ```

## FVWVFluidEditStorageStats::Pages { #fvwvfluideditstoragestats-pages }

`PROPERTY` · source line 276

Number of allocated fluid-edit storage pages.

```cpp
int32 Pages=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Fluids")
    ```

## FVWVFluidEditStorageStats::DensePages { #fvwvfluideditstoragestats-densepages }

`PROPERTY` · source line 278

Number of fluid-edit pages using dense storage instead of a sparse representation.

```cpp
int32 DensePages=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Fluids")
    ```

## FVWVFluidEditStorageStats::FluidNames { #fvwvfluideditstoragestats-fluidnames }

`PROPERTY` · source line 280

Number of distinct fluid names retained by the fluid-edit storage name table.

```cpp
int32 FluidNames=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Fluids")
    ```

## FVWVFluidEditStorageStats::AllocatedBytes { #fvwvfluideditstoragestats-allocatedbytes }

`PROPERTY` · source line 282

Estimated bytes allocated by the reported fluid-edit storage structures.

```cpp
int64 AllocatedBytes=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Fluids")
    ```

## FVWVTerrainRenderStats { #fvwvterrainrenderstats }

`STRUCT` · source line 285

No source description is supplied. Consult the declaration and implementation before use.

```cpp
struct FVWVTerrainRenderStats;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT(BlueprintType)
    ```

## FVWVTerrainRenderStats::Components { #fvwvterrainrenderstats-components }

`PROPERTY` · source line 290

Number of terrain mesh components included in this render diagnostic view.

```cpp
int32 Components=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Rendering")
    ```

## FVWVTerrainRenderStats::Sections { #fvwvterrainrenderstats-sections }

`PROPERTY` · source line 292

Total terrain mesh sections included in this render diagnostic view.

```cpp
int32 Sections=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Rendering")
    ```

## FVWVTerrainRenderStats::Triangles { #fvwvterrainrenderstats-triangles }

`PROPERTY` · source line 294

Total terrain render triangles included in this diagnostic view.

```cpp
int64 Triangles=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Rendering")
    ```

## AVWVWorldActor { #avwvworldactor }

`CLASS` · source line 297

No source description is supplied. Consult the declaration and implementation before use.

```cpp
class ULTIMATEVOXELWORLDSRUNTIME_API AVWVWorldActor : public AActor;
```

??? info "Unreal metadata"

    ```cpp
    UCLASS(BlueprintType)
    ```

## AVWVWorldActor::NetworkWorldState { #avwvworldactor-networkworldstate }

`PROPERTY` · source line 320

Authoritative world seed and generation identity replicated to clients before compatible world edits can synchronize.

```cpp
FVWVNetworkWorldState NetworkWorldState;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(ReplicatedUsing=OnRep_NetworkWorldState,BlueprintReadOnly,Category="World|Multiplayer")
    ```

## AVWVWorldActor::OnNetworkSeedReady { #avwvworldactor-onnetworkseedready }

`PROPERTY` · source line 322

Raised when the authoritative world seed/generation identity becomes available for generation and synchronization.

```cpp
FVWVNetworkSeedReady OnNetworkSeedReady;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintAssignable,Category="World|Multiplayer")
    ```

## AVWVWorldActor::IsNetworkWorldReady { #avwvworldactor-isnetworkworldready }

`FUNCTION` · source line 324

True once this actor has a valid authoritative generation identity and seed. Edited-world synchronization is tracked separately by the player block-edit component.

```cpp
bool IsNetworkWorldReady() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Multiplayer")
    ```

## AVWVWorldActor::SetNetworkWorldSeed { #avwvworldactor-setnetworkworldseed }

`FUNCTION` · source line 325

Server-only seed change. Requires no active save. Existing overrides/unsaved edits require explicit Discard Current Edits; save the old world first. Clears old runtime overrides and regenerates all peers. Does not delete any disk save.

```cpp
bool SetNetworkWorldSeed(int32 Seed,bool bDiscardCurrentEdits=false);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,BlueprintAuthorityOnly,Category="World|Multiplayer",meta=(ToolTip="Server-only seed change. Requires no active save. Existing overrides/unsaved edits require explicit Discard Current Edits; save the old world first. Clears old runtime overrides and regenerates all peers. Does not delete any disk save."))
    ```

## AVWVWorldActor::CanPlayerEditBlock { #avwvworldactor-canplayereditblock }

`FUNCTION` · source line 328

Server-side game eligibility hook, after reach/visibility/native data checks.
Override for inventory, claims, protected blocks and other gameplay permissions.

```cpp
bool CanPlayerEditBlock(APawn* Player,FIntVector WorldVoxel,FName BlockId,FString& Reason);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintNativeEvent,Category="World|Multiplayer")
    ```

## AVWVWorldActor::CanPlayerEditFluid { #avwvworldactor-canplayereditfluid }

`FUNCTION` · source line 330

Server-side gameplay permission hook for a validated fluid edit. Override to reject protected cells or apply game-specific rules; return false and set Reason on rejection. This hook does not perform the edit.

```cpp
bool CanPlayerEditFluid(APawn* Player,FIntVector WorldVoxel,FName FluidId,FString& Reason);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintNativeEvent,Category="World|Multiplayer")
    ```

## AVWVWorldActor::MaxServerStreamingPlayers { #avwvworldactor-maxserverstreamingplayers }

`PROPERTY` · source line 331

Server streams a union of regions around this many player pawns, using the existing streaming radii and job budgets. Clients stream only their local region. Larger player/radius counts increase memory and collision work.

```cpp
int32 MaxServerStreamingPlayers=32;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Multiplayer",meta=(ClampMin="1",ClampMax="128",ToolTip="Server streams a union of regions around this many player pawns, using the existing streaming radii and job budgets. Clients stream only their local region. Larger player/radius counts increase memory and collision work."))
    ```

## AVWVWorldActor::WorldGraph { #avwvworldactor-worldgraph }

`PROPERTY` · source line 333

Compiled graph providing the base procedural terrain-height field.

```cpp
TObjectPtr<UVWVWorldGraph> WorldGraph;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Generation")
    ```

## AVWVWorldActor::GenerationProfile { #avwvworldactor-generationprofile }

`PROPERTY` · source line 335

Shared profile supplying biome, cave, water and generation policy for this voxel world.

```cpp
TObjectPtr<UVWVWorldGenerationProfile> GenerationProfile;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Generation")
    ```

## AVWVWorldActor::WorldSeed { #avwvworldactor-worldseed }

`PROPERTY` · source line 337

Seed used to make procedural results repeatable. The effective seed must agree across generation, networking and saves.

```cpp
int32 WorldSeed=1337;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Generation")
    ```

## AVWVWorldActor::bOverrideProfileSeed { #avwvworldactor-boverrideprofileseed }

`PROPERTY` · source line 339

Use this actor's WorldSeed instead of the assigned generation profile's seed.

```cpp
bool bOverrideProfileSeed=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Generation",meta=(EditCondition="GenerationProfile != nullptr"))
    ```

## AVWVWorldActor::VoxelSize { #avwvworldactor-voxelsize }

`PROPERTY` · source line 341

World-space side length in centimeters of one voxel. Changes world scale and coordinate conversion, not the number of voxels.

```cpp
float VoxelSize=100.0f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Generation",meta=(ClampMin="50"))
    ```

## AVWVWorldActor::ChunkDimensions { #avwvworldactor-chunkdimensions }

`PROPERTY` · source line 342

Voxels per chunk on each axis. No fixed upper dimension cap; allocation/index limits and available memory still apply. Regenerate after changing dimensions.

```cpp
FIntVector ChunkDimensions=FIntVector(32,32,32);
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Chunks",meta=(ClampMin="8",ToolTip="Voxels per chunk on each axis. No fixed upper dimension cap; allocation/index limits and available memory still apply. Regenerate after changing dimensions."))
    ```

## AVWVWorldActor::HorizontalPreviewRadius { #avwvworldactor-horizontalpreviewradius }

`PROPERTY` · source line 344

Horizontal preview radius in chunks around PreviewCenterChunk for editor generation.

```cpp
int32 HorizontalPreviewRadius=2;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Chunks",meta=(ClampMin="0",ClampMax="8"))
    ```

## AVWVWorldActor::VerticalPreviewRadius { #avwvworldactor-verticalpreviewradius }

`PROPERTY` · source line 345

Preview chunk layers above and below Preview Center Chunk, clipped to Minimum/Maximum World Voxel Z. Max Chunks Per Regenerate still controls the preview budget.

```cpp
int32 VerticalPreviewRadius=1;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Chunks",meta=(ClampMin="0",UIMax="8",ToolTip="Preview chunk layers above and below Preview Center Chunk, clipped to Minimum/Maximum World Voxel Z. Max Chunks Per Regenerate still controls the preview budget."))
    ```

## AVWVWorldActor::MaxChunksPerRegenerate { #avwvworldactor-maxchunksperregenerate }

`PROPERTY` · source line 346

Maximum editor-preview chunks queued per regeneration. Preview generation is asynchronous; larger requests still increase total work and memory.

```cpp
int32 MaxChunksPerRegenerate=96;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Chunks",meta=(ClampMin="1",ClampMax="512",ToolTip="Maximum editor-preview chunks queued per regeneration. Preview generation is asynchronous; larger requests still increase total work and memory."))
    ```

## AVWVWorldActor::PreviewCenterChunk { #avwvworldactor-previewcenterchunk }

`PROPERTY` · source line 348

Chunk coordinate at the center of the editor preview region; not a position in centimeters.

```cpp
FIntVector PreviewCenterChunk=FIntVector::ZeroValue;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Chunks")
    ```

## AVWVWorldActor::bEnableRuntimeStreaming { #avwvworldactor-benableruntimestreaming }

`PROPERTY` · source line 350

Load/unload voxel chunks around runtime player interests instead of keeping only a fixed editor preview.

```cpp
bool bEnableRuntimeStreaming=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming")
    ```

## AVWVWorldActor::HorizontalRuntimeRadius { #avwvworldactor-horizontalruntimeradius }

`PROPERTY` · source line 352

Horizontal runtime streaming radius in chunk coordinates around player interests.

```cpp
int32 HorizontalRuntimeRadius=4;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="0",ClampMax="32"))
    ```

## AVWVWorldActor::VerticalRuntimeRadius { #avwvworldactor-verticalruntimeradius }

`PROPERTY` · source line 353

Chunk layers loaded above and below the player. No fixed upper radius cap; clipped to Minimum/Maximum World Voxel Z.

```cpp
int32 VerticalRuntimeRadius=1;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="0",UIMax="4",ToolTip="Chunk layers loaded above and below the player. No fixed upper radius cap; clipped to Minimum/Maximum World Voxel Z."))
    ```

## AVWVWorldActor::bSeparateVerticalStreamingRadii { #avwvworldactor-bseparateverticalstreamingradii }

`PROPERTY` · source line 355

Use separate above-player and below-player vertical radii rather than the shared vertical streaming setting.

```cpp
bool bSeparateVerticalStreamingRadii=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming")
    ```

## AVWVWorldActor::VerticalRadiusAbovePlayer { #avwvworldactor-verticalradiusaboveplayer }

`PROPERTY` · source line 357

Number of vertical chunk layers retained above the player's streaming center when separate radii are enabled.

```cpp
int32 VerticalRadiusAbovePlayer=1;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(EditCondition="bSeparateVerticalStreamingRadii",ClampMin="0"))
    ```

## AVWVWorldActor::VerticalRadiusBelowPlayer { #avwvworldactor-verticalradiusbelowplayer }

`PROPERTY` · source line 359

Number of vertical chunk layers retained below the player's streaming center when separate radii are enabled.

```cpp
int32 VerticalRadiusBelowPlayer=2;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(EditCondition="bSeparateVerticalStreamingRadii",ClampMin="0"))
    ```

## AVWVWorldActor::MeshRuntimeRadius { #avwvworldactor-meshruntimeradius }

`PROPERTY` · source line 360

Horizontal chunk mesh radius. -1 meshes the entire data radius. Data beyond this radius remains available without render components.

```cpp
int32 MeshRuntimeRadius=-1;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="-1",ToolTip="Horizontal chunk mesh radius. -1 meshes the entire data radius. Data beyond this radius remains available without render components."))
    ```

## AVWVWorldActor::CollisionRuntimeRadius { #avwvworldactor-collisionruntimeradius }

`PROPERTY` · source line 361

Horizontal collision cooking radius. -1 uses the mesh radius. Re-entering this radius rebuilds collision within mesh budgets.

```cpp
int32 CollisionRuntimeRadius=-1;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="-1",ToolTip="Horizontal collision cooking radius. -1 uses the mesh radius. Re-entering this radius rebuilds collision within mesh budgets."))
    ```

## AVWVWorldActor::ChunkUnloadPadding { #avwvworldactor-chunkunloadpadding }

`PROPERTY` · source line 362

Hysteresis rings/layers retained beyond the data radius before unloading. Saved edits survive unload.

```cpp
int32 ChunkUnloadPadding=1;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="0",ClampMax="8",ToolTip="Hysteresis rings/layers retained beyond the data radius before unloading. Saved edits survive unload."))
    ```

## AVWVWorldActor::bDirectionalChunkPriority { #avwvworldactor-bdirectionalchunkpriority }

`PROPERTY` · source line 363

Prefer generating and meshing chunks in the player's camera view direction. Changes scheduling only, not the loaded region or terrain. Off preserves distance-only generation.

```cpp
bool bDirectionalChunkPriority=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(DisplayName="Directional Chunk Priority",ToolTip="Prefer generating and meshing chunks in the player's camera view direction. Changes scheduling only, not the loaded region or terrain. Off preserves distance-only generation."))
    ```

## AVWVWorldActor::DirectionalChunkPriorityStrength { #avwvworldactor-directionalchunkprioritystrength }

`PROPERTY` · source line 364

Forward generation preference: 0 uses distance only; 1 gives the strongest forward bias while retaining distance priority. Updates on the next streaming interval; work already in progress is not cancelled.

```cpp
float DirectionalChunkPriorityStrength=0.75f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(EditCondition="bDirectionalChunkPriority",ClampMin="0",ClampMax="1",ToolTip="Forward generation preference: 0 uses distance only; 1 gives the strongest forward bias while retaining distance priority. Updates on the next streaming interval; work already in progress is not cancelled."))
    ```

## AVWVWorldActor::MaxConcurrentChunkDataTasks { #avwvworldactor-maxconcurrentchunkdatatasks }

`PROPERTY` · source line 366

Maximum chunk-data generation jobs allowed to run concurrently; larger values use more CPU and temporary memory.

```cpp
int32 MaxConcurrentChunkDataTasks=4;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="1",ClampMax="16"))
    ```

## AVWVWorldActor::bResponsiveWorkerScheduling { #avwvworldactor-bresponsiveworkerscheduling }

`PROPERTY` · source line 367

Reduce new background data admission while terrain/water meshes are waiting. Existing jobs finish normally; voxel output and visibility settings are unchanged.

```cpp
bool bResponsiveWorkerScheduling=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ToolTip="Reduce new background data admission while terrain/water meshes are waiting. Existing jobs finish normally; voxel output and visibility settings are unchanged."))
    ```

## AVWVWorldActor::BackgroundDataTasksWhileMeshesPending { #avwvworldactor-backgrounddatataskswhilemeshespending }

`PROPERTY` · source line 369

Limit on background data generation jobs while mesh work is still pending, reserving resources for visible terrain.

```cpp
int32 BackgroundDataTasksWhileMeshesPending=1;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="1",UIMax="16"))
    ```

## AVWVWorldActor::StreamingMeshPoolMaxComponents { #avwvworldactor-streamingmeshpoolmaxcomponents }

`PROPERTY` · source line 370

Retain recent terrain/water components for the same chunk coordinate. Zero disables pooling. Avoids relocating components with asynchronous collision cooks.

```cpp
int32 StreamingMeshPoolMaxComponents=64;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Streaming Pool",meta=(ClampMin="0",ToolTip="Retain recent terrain/water components for the same chunk coordinate. Zero disables pooling. Avoids relocating components with asynchronous collision cooks."))
    ```

## AVWVWorldActor::StreamingMeshPoolMB { #avwvworldactor-streamingmeshpoolmb }

`PROPERTY` · source line 371

Accounted idle CPU mesh geometry budget in MiB. GPU/physics allocations are not included. Zero disables pooling.

```cpp
int32 StreamingMeshPoolMB=64;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Streaming Pool",meta=(ClampMin="0",UIMax="512",ToolTip="Accounted idle CPU mesh geometry budget in MiB. GPU/physics allocations are not included. Zero disables pooling."))
    ```

## AVWVWorldActor::bEnableLocalTerrainRebuilds { #avwvworldactor-benablelocalterrainrebuilds }

`PROPERTY` · source line 372

Cache greedy face planes near players and rebuild only planes affected by changed voxels or neighbors. Does not add mesh sections/draw calls. First cold build fills the cache.

```cpp
bool bEnableLocalTerrainRebuilds=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Edit Updates",meta=(ToolTip="Cache greedy face planes near players and rebuild only planes affected by changed voxels or neighbors. Does not add mesh sections/draw calls. First cold build fills the cache."))
    ```

## AVWVWorldActor::TerrainEditMeshCacheMB { #avwvworldactor-terraineditmeshcachemb }

`PROPERTY` · source line 373

Native terrain edit cache budget in MiB; zero disables it. Active worker references can temporarily exceed retained storage.

```cpp
int32 TerrainEditMeshCacheMB=64;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Edit Updates",meta=(ClampMin="0",UIMax="512",ToolTip="Native terrain edit cache budget in MiB; zero disables it. Active worker references can temporarily exceed retained storage."))
    ```

## AVWVWorldActor::TerrainEditMeshCacheRadius { #avwvworldactor-terraineditmeshcacheradius }

`PROPERTY` · source line 374

Horizontal cache radius around each streaming player. Chunk storage dimensions and view distance are unchanged.

```cpp
int32 TerrainEditMeshCacheRadius=2;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Edit Updates",meta=(ClampMin="0",ToolTip="Horizontal cache radius around each streaming player. Chunk storage dimensions and view distance are unchanged."))
    ```

## AVWVWorldActor::bEnableLocalFluidRebuilds { #avwvworldactor-benablelocalfluidrebuilds }

`PROPERTY` · source line 376

Use bounded cached fluid mesh rebuilding near edits instead of rebuilding unrelated fluid regions.

```cpp
bool bEnableLocalFluidRebuilds=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Fluid Updates")
    ```

## AVWVWorldActor::FluidMeshBandHeight { #avwvworldactor-fluidmeshbandheight }

`PROPERTY` · source line 377

Vertical fluid mesh band height in voxels. Neighbor padding preserves shared slopes; results retain existing material sections.

```cpp
int32 FluidMeshBandHeight=16;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Fluid Updates",meta=(ClampMin="1",ToolTip="Vertical fluid mesh band height in voxels. Neighbor padding preserves shared slopes; results retain existing material sections."))
    ```

## AVWVWorldActor::FluidEditMeshCacheMB { #avwvworldactor-fluideditmeshcachemb }

`PROPERTY` · source line 378

Retained native fluid mesh cache budget in MiB. Zero disables; worker pins can add temporary memory.

```cpp
int32 FluidEditMeshCacheMB=32;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Fluid Updates",meta=(ClampMin="0",ToolTip="Retained native fluid mesh cache budget in MiB. Zero disables; worker pins can add temporary memory."))
    ```

## AVWVWorldActor::FluidEditMeshCacheRadius { #avwvworldactor-fluideditmeshcacheradius }

`PROPERTY` · source line 380

Radius in chunk coordinates around player/edit interests where fluid edit mesh caches are retained.

```cpp
int32 FluidEditMeshCacheRadius=2;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Fluid Updates",meta=(ClampMin="0"))
    ```

## AVWVWorldActor::NewChunkTasksPerTick { #avwvworldactor-newchunktaskspertick }

`PROPERTY` · source line 382

Maximum new chunk-generation tasks dispatched in one streaming update.

```cpp
int32 NewChunkTasksPerTick=2;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="1",ClampMax="8"))
    ```

## AVWVWorldActor::MeshBuildsPerTick { #avwvworldactor-meshbuildspertick }

`PROPERTY` · source line 384

Maximum chunk-mesh build jobs admitted by one streaming update.

```cpp
int32 MeshBuildsPerTick=1;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="1",ClampMax="8"))
    ```

## AVWVWorldActor::MeshCommitsPerTick { #avwvworldactor-meshcommitspertick }

`PROPERTY` · source line 385

Maximum completed chunk mesh commits per tick, independent of worker admission. Existing time budgets also apply.

```cpp
int32 MeshCommitsPerTick=1;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Edit Updates",meta=(ClampMin="1",ToolTip="Maximum completed chunk mesh commits per tick, independent of worker admission. Existing time budgets also apply."))
    ```

## AVWVWorldActor::CollisionMeshCommitsPerTick { #avwvworldactor-collisionmeshcommitspertick }

`PROPERTY` · source line 386

Maximum collision-bearing chunk commits per tick. A component refresh is indivisible; asynchronous cooking and previous collision remain enabled as before.

```cpp
int32 CollisionMeshCommitsPerTick=1;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Edit Updates",meta=(ClampMin="1",ToolTip="Maximum collision-bearing chunk commits per tick. A component refresh is indivisible; asynchronous cooking and previous collision remain enabled as before."))
    ```

## AVWVWorldActor::FluidMeshUpdateInterval { #avwvworldactor-fluidmeshupdateinterval }

`PROPERTY` · source line 387

Minimum seconds between fluid-only mesh dispatches for a chunk. Coalesces sustained edits without delaying fluid simulation. Zero disables throttling.

```cpp
float FluidMeshUpdateInterval=0.033f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Fluid Updates",meta=(ClampMin="0",ToolTip="Minimum seconds between fluid-only mesh dispatches for a chunk. Coalesces sustained edits without delaying fluid simulation. Zero disables throttling."))
    ```

## AVWVWorldActor::MaxConcurrentMeshTasks { #avwvworldactor-maxconcurrentmeshtasks }

`PROPERTY` · source line 388

Worker slots reserved for ready mesh jobs within the total concurrent job limit. Prevents data jobs starving visible terrain.

```cpp
int32 MaxConcurrentMeshTasks=2;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="1",ClampMax="8",ToolTip="Worker slots reserved for ready mesh jobs within the total concurrent job limit. Prevents data jobs starving visible terrain."))
    ```

## AVWVWorldActor::MeshCommitBudgetMs { #avwvworldactor-meshcommitbudgetms }

`PROPERTY` · source line 389

Game-thread mesh commit budget in milliseconds per tick. One indivisible chunk commit may exceed the budget.

```cpp
float MeshCommitBudgetMs=2;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="0.1",UIMax="8",ToolTip="Game-thread mesh commit budget in milliseconds per tick. One indivisible chunk commit may exceed the budget."))
    ```

## AVWVWorldActor::StreamingWorkBudgetMs { #avwvworldactor-streamingworkbudgetms }

`PROPERTY` · source line 390

Total main-thread streaming work per frame. Checked between operations; individual chunk/component operations can exceed this budget.

```cpp
float StreamingWorkBudgetMs=4;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="0.1",UIMax="8",ToolTip="Total main-thread streaming work per frame. Checked between operations; individual chunk/component operations can exceed this budget."))
    ```

## AVWVWorldActor::DataIntegrationBudgetMs { #avwvworldactor-dataintegrationbudgetms }

`PROPERTY` · source line 392

Soft game-thread budget in milliseconds for integrating completed chunk-data results in an update.

```cpp
float DataIntegrationBudgetMs=1;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="0.1",UIMax="4"))
    ```

## AVWVWorldActor::DataDispatchBudgetMs { #avwvworldactor-datadispatchbudgetms }

`PROPERTY` · source line 394

Soft game-thread budget in milliseconds for preparing/dispatching chunk-data jobs in an update.

```cpp
float DataDispatchBudgetMs=1;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="0.1",UIMax="4"))
    ```

## AVWVWorldActor::DecorationCommitBudgetMs { #avwvworldactor-decorationcommitbudgetms }

`PROPERTY` · source line 396

Soft game-thread budget in milliseconds for committing completed mesh-decoration data in an update.

```cpp
float DecorationCommitBudgetMs=0.5f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="0.1",UIMax="4"))
    ```

## AVWVWorldActor::StreamingMaintenanceBudgetMs { #avwvworldactor-streamingmaintenancebudgetms }

`PROPERTY` · source line 398

Soft game-thread budget in milliseconds for streaming bookkeeping and maintenance in an update.

```cpp
float StreamingMaintenanceBudgetMs=0.5f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="0.1",UIMax="4"))
    ```

## AVWVWorldActor::StreamUpdateInterval { #avwvworldactor-streamupdateinterval }

`PROPERTY` · source line 400

Seconds between normal runtime streaming-interest updates.

```cpp
float StreamUpdateInterval=0.25f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="0.05",ClampMax="2.0"))
    ```

## AVWVWorldActor::WorldDataCacheMB { #avwvworldactor-worlddatacachemb }

`PROPERTY` · source line 401

Memory budget in MB for shared native terrain/biome tiles, retained independently of visible meshes. Active jobs may temporarily hold additional tile references.

```cpp
int32 WorldDataCacheMB=128;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Data Cache",meta=(ClampMin="8",ClampMax="1024",ToolTip="Memory budget in MB for shared native terrain/biome tiles, retained independently of visible meshes. Active jobs may temporarily hold additional tile references."))
    ```

## AVWVWorldActor::WorldDataPrefetchRings { #avwvworldactor-worlddataprefetchrings }

`PROPERTY` · source line 402

Extra horizontal chunk rings to prefetch lightweight terrain data beyond the runtime render radius. Does not create voxel chunks or meshes.

```cpp
int32 WorldDataPrefetchRings=2;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Data Cache",meta=(ClampMin="0",ClampMax="8",ToolTip="Extra horizontal chunk rings to prefetch lightweight terrain data beyond the runtime render radius. Does not create voxel chunks or meshes."))
    ```

## AVWVWorldActor::UndergroundFieldCacheMB { #avwvworldactor-undergroundfieldcachemb }

`PROPERTY` · source line 403

Shared native 3D cave-field cache retained across chunk jobs and mesh unloads. MB of accounted page storage; active jobs can pin additional pages. Zero disables. Regenerate after changing.

```cpp
int32 UndergroundFieldCacheMB=128;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Data Cache",meta=(ClampMin="0",ClampMax="1024",ToolTip="Shared native 3D cave-field cache retained across chunk jobs and mesh unloads. MB of accounted page storage; active jobs can pin additional pages. Zero disables. Regenerate after changing."))
    ```

## AVWVWorldActor::bUseGreedyMeshing { #avwvworldactor-busegreedymeshing }

`PROPERTY` · source line 404

Merge compatible solid faces into larger quads. Preserves per-voxel decorations, material/color boundaries and repeated voxel UVs. Full stationary fluid faces may also merge when their definition permits it; sloped or moving water keeps its cell surface grid. Regenerate after changing.

```cpp
bool bUseGreedyMeshing=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Meshing",meta=(ToolTip="Merge compatible solid faces into larger quads. Preserves per-voxel decorations, material/color boundaries and repeated voxel UVs. Full stationary fluid faces may also merge when their definition permits it; sloped or moving water keeps its cell surface grid. Regenerate after changing."))
    ```

## AVWVWorldActor::bBatchTerrainByMaterial { #avwvworldactor-bbatchterrainbymaterial }

`PROPERTY` · source line 405

Combine terrain draw sections using the exact same material object and block collision policy. Preserves triangles, normals, UVs, colors and voxel IDs. Off restores legacy block/orientation material slots. Regenerate after changing this or block material assignments.

```cpp
bool bBatchTerrainByMaterial=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Meshing",meta=(ToolTip="Combine terrain draw sections using the exact same material object and block collision policy. Preserves triangles, normals, UVs, colors and voxel IDs. Off restores legacy block/orientation material slots. Regenerate after changing this or block material assignments."))
    ```

## AVWVWorldActor::GetTerrainRenderStats { #avwvworldactor-getterrainrenderstats }

`FUNCTION` · source line 406

Count resident terrain components, nonempty draw sections and triangles. Diagnostic scan only when requested; excludes fluids, decorations and temporary edit previews.

```cpp
FVWVTerrainRenderStats GetTerrainRenderStats() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Debug",meta=(ToolTip="Count resident terrain components, nonempty draw sections and triangles. Diagnostic scan only when requested; excludes fluids, decorations and temporary edit previews."))
    ```

## AVWVWorldActor::bTerrainVisibleInRayTracing { #avwvworldactor-bterrainvisibleinraytracing }

`PROPERTY` · source line 407

Include terrain and temporary block edit previews in hardware ray tracing. Disabling can change ray-traced reflections, shadows and hardware Lumen. Normal rendering and collision remain enabled. Details edits apply immediately; use Set Ray Tracing Visibility or Refresh Ray Tracing Visibility from Blueprint/C++.

```cpp
bool bTerrainVisibleInRayTracing=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Ray Tracing",meta=(DisplayName="Terrain Visible In Ray Tracing",ToolTip="Include terrain and temporary block edit previews in hardware ray tracing. Disabling can change ray-traced reflections, shadows and hardware Lumen. Normal rendering and collision remain enabled. Details edits apply immediately; use Set Ray Tracing Visibility or Refresh Ray Tracing Visibility from Blueprint/C++."))
    ```

## AVWVWorldActor::bWaterVisibleInRayTracing { #avwvworldactor-bwatervisibleinraytracing }

`PROPERTY` · source line 408

Include generated fluid meshes in hardware ray tracing. Normal water rendering and voxel fluid data are unchanged. Details edits apply immediately; use Set Ray Tracing Visibility or Refresh Ray Tracing Visibility from Blueprint/C++.

```cpp
bool bWaterVisibleInRayTracing=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Ray Tracing",meta=(DisplayName="Water Visible In Ray Tracing",ToolTip="Include generated fluid meshes in hardware ray tracing. Normal water rendering and voxel fluid data are unchanged. Details edits apply immediately; use Set Ray Tracing Visibility or Refresh Ray Tracing Visibility from Blueprint/C++."))
    ```

## AVWVWorldActor::bMeshDecorationsVisibleInRayTracing { #avwvworldactor-bmeshdecorationsvisibleinraytracing }

`PROPERTY` · source line 409

Include grass, pebbles and other HISM mesh decorations in hardware ray tracing. Disabling can reduce ray-tracing instance collection; it does not remove normal rendering, material animation or raster shadows. Details edits apply immediately; use Set Ray Tracing Visibility or Refresh Ray Tracing Visibility from Blueprint/C++.

```cpp
bool bMeshDecorationsVisibleInRayTracing=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Ray Tracing",meta=(DisplayName="Mesh Decorations Visible In Ray Tracing",ToolTip="Include grass, pebbles and other HISM mesh decorations in hardware ray tracing. Disabling can reduce ray-tracing instance collection; it does not remove normal rendering, material animation or raster shadows. Details edits apply immediately; use Set Ray Tracing Visibility or Refresh Ray Tracing Visibility from Blueprint/C++."))
    ```

## AVWVWorldActor::SetRayTracingVisibility { #avwvworldactor-setraytracingvisibility }

`FUNCTION` · source line 410

Set ray-tracing participation for terrain, fluids and mesh decorations, updating existing components without regenerating voxel data.

```cpp
void SetRayTracingVisibility(bool bTerrain,bool bWater,bool bMeshDecorations);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="World|Rendering",meta=(ToolTip="Set ray-tracing participation for terrain, fluids and mesh decorations, updating existing components without regenerating voxel data."))
    ```

## AVWVWorldActor::RefreshRayTracingVisibility { #avwvworldactor-refreshraytracingvisibility }

`FUNCTION` · source line 411

Apply the three ray-tracing visibility properties to existing generated components. Does not regenerate terrain or grass.

```cpp
void RefreshRayTracingVisibility();
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(CallInEditor,BlueprintCallable,Category="World|Rendering",meta=(ToolTip="Apply the three ray-tracing visibility properties to existing generated components. Does not regenerate terrain or grass."))
    ```

## AVWVWorldActor::GetRayTracingParticipation { #avwvworldactor-getraytracingparticipation }

`FUNCTION` · source line 412

On-demand generated component/decoration instance counts and hardware ray-tracing participation. Does not change settings or render visibility.

```cpp
FVWVRayTracingParticipation GetRayTracingParticipation() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Rendering|Ray Tracing",meta=(ToolTip="On-demand generated component/decoration instance counts and hardware ray-tracing participation. Does not change settings or render visibility."))
    ```

## AVWVWorldActor::GetTerrainEditMeshCacheBytes { #avwvworldactor-getterraineditmeshcachebytes }

`FUNCTION` · source line 414

Accounted native bytes retained by the terrain edit-mesh LRU. Excludes GPU/physics storage and extra immutable entries pinned by active workers.

```cpp
int64 GetTerrainEditMeshCacheBytes() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Rendering|Edit Updates")
    ```

## AVWVWorldActor::GetFluidEditMeshCacheBytes { #avwvworldactor-getfluideditmeshcachebytes }

`FUNCTION` · source line 416

Accounted native bytes retained by the fluid-band mesh LRU. Excludes GPU/physics allocations and extra cache snapshots pinned by active workers.

```cpp
int64 GetFluidEditMeshCacheBytes() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Rendering|Fluid Updates")
    ```

## AVWVWorldActor::GetStreamingMeshPoolCount { #avwvworldactor-getstreamingmeshpoolcount }

`FUNCTION` · source line 418

Number of idle terrain and fluid procedural mesh components retained for reuse at their original chunk coordinates. Does not count active chunk components.

```cpp
int32 GetStreamingMeshPoolCount() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Rendering|Streaming Pool")
    ```

## AVWVWorldActor::GetStreamingMeshPoolBytes { #avwvworldactor-getstreamingmeshpoolbytes }

`FUNCTION` · source line 420

Accounted CPU geometry bytes in the idle component pool. Does not include GPU buffers, physics allocations or active chunk meshes.

```cpp
int64 GetStreamingMeshPoolBytes() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Rendering|Streaming Pool")
    ```

## AVWVWorldActor::MinVoxelZ { #avwvworldactor-minvoxelz }

`PROPERTY` · source line 427

Inclusive world depth limit in voxel coordinates, relative to this actor. Terrain and fluids below this height are omitted; chunk loading is clipped to this bound.

```cpp
int32 MinVoxelZ=-32;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Terrain",meta=(DisplayName="Minimum World Voxel Z",ToolTip="Inclusive world depth limit in voxel coordinates, relative to this actor. Terrain and fluids below this height are omitted; chunk loading is clipped to this bound."))
    ```

## AVWVWorldActor::MaxVoxelZ { #avwvworldactor-maxvoxelz }

`PROPERTY` · source line 428

Inclusive world height limit in voxel coordinates, relative to this actor. Terrain heights and fluids are capped here; chunk loading is clipped to this bound.

```cpp
int32 MaxVoxelZ=63;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Terrain",meta=(DisplayName="Maximum World Voxel Z",ToolTip="Inclusive world height limit in voxel coordinates, relative to this actor. Terrain heights and fluids are capped here; chunk loading is clipped to this bound."))
    ```

## AVWVWorldActor::SurfaceDepth { #avwvworldactor-surfacedepth }

`PROPERTY` · source line 430

Thickness in voxels of the surface/subsurface palette layer above deeper terrain.

```cpp
int32 SurfaceDepth=3;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Terrain",meta=(ClampMin="1"))
    ```

## AVWVWorldActor::SurfaceBlock { #avwvworldactor-surfaceblock }

`PROPERTY` · source line 432

Default block definition used for the terrain's top surface when no distribution overrides it.

```cpp
TObjectPtr<UVWVBlockDefinition> SurfaceBlock;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Blocks")
    ```

## AVWVWorldActor::SubsurfaceBlock { #avwvworldactor-subsurfaceblock }

`PROPERTY` · source line 434

Default block definition used beneath the top surface within the configured surface depth.

```cpp
TObjectPtr<UVWVBlockDefinition> SubsurfaceBlock;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Blocks")
    ```

## AVWVWorldActor::DeepBlock { #avwvworldactor-deepblock }

`PROPERTY` · source line 436

Fallback block definition used for deeper solid terrain.

```cpp
TObjectPtr<UVWVBlockDefinition> DeepBlock;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Blocks")
    ```

## AVWVWorldActor::AdditionalBlockDefinitions { #avwvworldactor-additionalblockdefinitions }

`PROPERTY` · source line 438

Extra placeable blocks not produced by terrain generation, such as manufactured bricks/glass. Configure identically on server/clients before generation. Appended after generated/reaction palettes; existing indices keep their order.

```cpp
TArray<TObjectPtr<UVWVBlockDefinition>> AdditionalBlockDefinitions;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Blocks")
    ```

## AVWVWorldActor::GrassMaterial { #avwvworldactor-grassmaterial }

`PROPERTY` · source line 440

Fallback surface/grass material used by the world's default block palette.

```cpp
TObjectPtr<UMaterialInterface> GrassMaterial;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Terrain")
    ```

## AVWVWorldActor::DirtMaterial { #avwvworldactor-dirtmaterial }

`PROPERTY` · source line 442

Fallback subsurface/dirt material used by the world's default block palette.

```cpp
TObjectPtr<UMaterialInterface> DirtMaterial;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Terrain")
    ```

## AVWVWorldActor::StoneMaterial { #avwvworldactor-stonematerial }

`PROPERTY` · source line 444

Fallback deep/stone material used by the world's default block palette.

```cpp
TObjectPtr<UMaterialInterface> StoneMaterial;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Terrain")
    ```

## AVWVWorldActor::bEnableMeshDecorations { #avwvworldactor-benablemeshdecorations }

`PROPERTY` · source line 445

Render block/biome mesh decoration presets using HISM components. No Nanite or per-instance actors. Regenerate after changing.

```cpp
bool bEnableMeshDecorations=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Mesh Decorations",meta=(ToolTip="Render block/biome mesh decoration presets using HISM components. No Nanite or per-instance actors. Regenerate after changing."))
    ```

## AVWVWorldActor::MaxDecorationInstancesPerChunk { #avwvworldactor-maxdecorationinstancesperchunk }

`PROPERTY` · source line 446

Hard instance budget per 3D chunk. Zero disables decorations. Lower preset density or candidates if this cap is reached.

```cpp
int32 MaxDecorationInstancesPerChunk=2048;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Mesh Decorations",meta=(ClampMin="0",ClampMax="65536",ToolTip="Hard instance budget per 3D chunk. Zero disables decorations. Lower preset density or candidates if this cap is reached."))
    ```

## AVWVWorldActor::DecorationBuildsPerTick { #avwvworldactor-decorationbuildspertick }

`PROPERTY` · source line 447

Maximum chunks of decoration components committed per frame. Placement transforms are generated by existing background mesh jobs.

```cpp
int32 DecorationBuildsPerTick=1;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Mesh Decorations",meta=(ClampMin="1",ClampMax="8",ToolTip="Maximum chunks of decoration components committed per frame. Placement transforms are generated by existing background mesh jobs."))
    ```

## AVWVWorldActor::GetMeshDecorationInstanceCount { #avwvworldactor-getmeshdecorationinstancecount }

`FUNCTION` · source line 449

Count mesh-decoration instances currently held by this world actor across its loaded HISM components. Does not include voxel structure blocks.

```cpp
int32 GetMeshDecorationInstanceCount() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Debug")
    ```

## AVWVWorldActor::bGenerateOnBeginPlay { #avwvworldactor-bgenerateonbeginplay }

`PROPERTY` · source line 451

Start world generation/streaming automatically when gameplay begins.

```cpp
bool bGenerateOnBeginPlay=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Generation")
    ```

## AVWVWorldActor::bPreloadTerrainOnBeginPlay { #avwvworldactor-bpreloadterrainonbeginplay }

`PROPERTY` · source line 452

Load the startup region before normal streaming, then broadcast On Terrain Preload Completed. Requires runtime streaming. Does not spawn or suppress the GameMode's default pawn.

```cpp
bool bPreloadTerrainOnBeginPlay=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Startup Preload",meta=(ToolTip="Load the startup region before normal streaming, then broadcast On Terrain Preload Completed. Requires runtime streaming. Does not spawn or suppress the GameMode's default pawn."))
    ```

## AVWVWorldActor::PreloadAnchor { #avwvworldactor-preloadanchor }

`PROPERTY` · source line 453

Optional startup location anchor, usually a Player Start. Otherwise uses an existing pawn, then the first Player Start by name, then this actor's location.

```cpp
TObjectPtr<AActor> PreloadAnchor;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditInstanceOnly,BlueprintReadWrite,Category="World|Startup Preload",meta=(ToolTip="Optional startup location anchor, usually a Player Start. Otherwise uses an existing pawn, then the first Player Start by name, then this actor's location."))
    ```

## AVWVWorldActor::bFindDryStartupLocation { #avwvworldactor-bfinddrystartuplocation }

`PROPERTY` · source line 455

Start Terrain Preload finds dry terrain before broadcasting the spawn position. Explicit Start Terrain Preload At Location requests retain their exact position. Authority only.

```cpp
bool bFindDryStartupLocation=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Startup Preload")
    ```

## AVWVWorldActor::StartupLandSearchRadius { #avwvworldactor-startuplandsearchradius }

`PROPERTY` · source line 457

Maximum dry-start search distance in voxels from the startup anchor.

```cpp
int32 StartupLandSearchRadius=2048;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Startup Preload",meta=(ClampMin="0"))
    ```

## AVWVWorldActor::StartupLandSearchStep { #avwvworldactor-startuplandsearchstep }

`PROPERTY` · source line 459

Candidate grid spacing in voxels; smaller values find smaller islands at increased sampling cost.

```cpp
int32 StartupLandSearchStep=32;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Startup Preload",meta=(ClampMin="1"))
    ```

## AVWVWorldActor::StartupLandCandidatesPerTick { #avwvworldactor-startuplandcandidatespertick }

`PROPERTY` · source line 461

Maximum ready land candidates examined per tick. Pending shared terrain data pauses this search.

```cpp
int32 StartupLandCandidatesPerTick=16;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Startup Preload",meta=(ClampMin="1"))
    ```

## AVWVWorldActor::StartupLandMaximumCandidates { #avwvworldactor-startuplandmaximumcandidates }

`PROPERTY` · source line 463

Total candidate budget before preload reports failure instead of spawning underwater.

```cpp
int32 StartupLandMaximumCandidates=16384;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Startup Preload",meta=(ClampMin="1"))
    ```

## AVWVWorldActor::StartupSpawnClearance { #avwvworldactor-startupspawnclearance }

`PROPERTY` · source line 465

Returned spawn position's clearance above the dry terrain in world units. Set for the pawn capsule used by the GameMode.

```cpp
float StartupSpawnClearance=200;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Startup Preload",meta=(ClampMin="0"))
    ```

## AVWVWorldActor::PreloadHorizontalRadius { #avwvworldactor-preloadhorizontalradius }

`PROPERTY` · source line 467

Horizontal radius in chunks that the startup preload gate loads before reporting completion.

```cpp
int32 PreloadHorizontalRadius=2;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Startup Preload",meta=(ClampMin="0",ClampMax="32"))
    ```

## AVWVWorldActor::PreloadVerticalRadiusAbove { #avwvworldactor-preloadverticalradiusabove }

`PROPERTY` · source line 469

Vertical chunk layers above the startup anchor included in the preload gate.

```cpp
int32 PreloadVerticalRadiusAbove=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Startup Preload",meta=(ClampMin="0"))
    ```

## AVWVWorldActor::PreloadVerticalRadiusBelow { #avwvworldactor-preloadverticalradiusbelow }

`PROPERTY` · source line 471

Vertical chunk layers below the startup anchor included in the preload gate.

```cpp
int32 PreloadVerticalRadiusBelow=1;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Startup Preload",meta=(ClampMin="0"))
    ```

## AVWVWorldActor::bPreloadCollision { #avwvworldactor-bpreloadcollision }

`PROPERTY` · source line 472

Make collision available before completion. Startup-region commits finish collision cooking synchronously; ordinary gameplay streaming retains async collision cooking.

```cpp
bool bPreloadCollision=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Startup Preload",meta=(ToolTip="Make collision available before completion. Startup-region commits finish collision cooking synchronously; ordinary gameplay streaming retains async collision cooking."))
    ```

## AVWVWorldActor::bWaitForPreloadDecorations { #avwvworldactor-bwaitforpreloaddecorations }

`PROPERTY` · source line 474

Require configured decoration work for the startup region to finish before preload completion.

```cpp
bool bWaitForPreloadDecorations=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Startup Preload")
    ```

## AVWVWorldActor::bWaitForPreloadCaveWater { #avwvworldactor-bwaitforpreloadcavewater }

`PROPERTY` · source line 476

Also wait for cave-water classification. Disabled by default so deep water searches cannot prevent a dry-land character spawn.

```cpp
bool bWaitForPreloadCaveWater=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Startup Preload")
    ```

## AVWVWorldActor::PreloadTimeoutSeconds { #avwvworldactor-preloadtimeoutseconds }

`PROPERTY` · source line 477

Seconds allowed for a request. Zero disables the timeout.

```cpp
float PreloadTimeoutSeconds=120;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Startup Preload",meta=(ClampMin="0",ToolTip="Seconds allowed for a request. Zero disables the timeout."))
    ```

## AVWVWorldActor::OnTerrainPreloadCompleted { #avwvworldactor-onterrainpreloadcompleted }

`PROPERTY` · source line 479

Raised when the startup region's required data, meshes and configured collision/decorations are ready.

```cpp
FVWVTerrainPreloadCompleted OnTerrainPreloadCompleted;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintAssignable,Category="World|Startup Preload")
    ```

## AVWVWorldActor::OnTerrainPreloadFailed { #avwvworldactor-onterrainpreloadfailed }

`PROPERTY` · source line 481

Raised when a startup preload cannot complete; inspect the reason before releasing a game-specific loading gate.

```cpp
FVWVTerrainPreloadFailed OnTerrainPreloadFailed;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintAssignable,Category="World|Startup Preload")
    ```

## AVWVWorldActor::TerrainPreloadState { #avwvworldactor-terrainpreloadstate }

`PROPERTY` · source line 483

Current startup terrain-preload gate state, such as loading, ready, failed or cancelled.

```cpp
EVWVTerrainPreloadState TerrainPreloadState=EVWVTerrainPreloadState::Idle;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(VisibleInstanceOnly,BlueprintReadOnly,Transient,Category="World|Startup Preload")
    ```

## AVWVWorldActor::PreloadWorldLocation { #avwvworldactor-preloadworldlocation }

`PROPERTY` · source line 485

World-space anchor position of the current/latest startup preload request.

```cpp
FVector PreloadWorldLocation=FVector::ZeroVector;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(VisibleInstanceOnly,BlueprintReadOnly,Transient,Category="World|Startup Preload")
    ```

## AVWVWorldActor::PreloadReadyChunks { #avwvworldactor-preloadreadychunks }

`PROPERTY` · source line 487

Number of required startup preload chunks currently ready under the configured gate requirements.

```cpp
int32 PreloadReadyChunks=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(VisibleInstanceOnly,BlueprintReadOnly,Transient,Category="World|Startup Preload")
    ```

## AVWVWorldActor::PreloadTotalChunks { #avwvworldactor-preloadtotalchunks }

`PROPERTY` · source line 489

Total chunks required by the current startup preload request.

```cpp
int32 PreloadTotalChunks=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(VisibleInstanceOnly,BlueprintReadOnly,Transient,Category="World|Startup Preload")
    ```

## AVWVWorldActor::PreloadFailureReason { #avwvworldactor-preloadfailurereason }

`PROPERTY` · source line 491

Explanation of the latest startup-preload failure; empty when no failure is recorded.

```cpp
FString PreloadFailureReason;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(VisibleInstanceOnly,BlueprintReadOnly,Transient,Category="World|Startup Preload")
    ```

## AVWVWorldActor::StartTerrainPreload { #avwvworldactor-startterrainpreload }

`FUNCTION` · source line 492

Begin or replace a startup preload request using its anchor/pawn/Player Start. Bind completion before calling. No pawn is required.

```cpp
bool StartTerrainPreload();
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="World|Startup Preload",meta=(ToolTip="Begin or replace a startup preload request using its anchor/pawn/Player Start. Bind completion before calling. No pawn is required."))
    ```

## AVWVWorldActor::StartTerrainPreloadAtLocation { #avwvworldactor-startterrainpreloadatlocation }

`FUNCTION` · source line 493

Preload a nearby region around an explicit world-space position. Completion means voxel data and meshes are committed, including required collision and optional decorations.

```cpp
bool StartTerrainPreloadAtLocation(FVector WorldLocation);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="World|Startup Preload",meta=(ToolTip="Preload a nearby region around an explicit world-space position. Completion means voxel data and meshes are committed, including required collision and optional decorations."))
    ```

## AVWVWorldActor::CancelTerrainPreload { #avwvworldactor-cancelterrainpreload }

`FUNCTION` · source line 494

Cancel the loading gate and resume normal streaming. Does not erase terrain or saved edits.

```cpp
void CancelTerrainPreload();
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="World|Startup Preload",meta=(ToolTip="Cancel the loading gate and resume normal streaming. Does not erase terrain or saved edits."))
    ```

## AVWVWorldActor::GetTerrainPreloadProgress { #avwvworldactor-getterrainpreloadprogress }

`FUNCTION` · source line 496

Fraction of requested startup chunks ready, from zero to one. Remains below one until the stable readiness sweep completes; consult TerrainPreloadState for idle, failure or cancellation.

```cpp
float GetTerrainPreloadProgress() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Startup Preload")
    ```

## AVWVWorldActor::bShowBiomeColorView { #avwvworldactor-bshowbiomecolorview }

`PROPERTY` · source line 497

Overrides block materials and colors chunk meshes by their dominant biome Preview Color.

```cpp
bool bShowBiomeColorView=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Visualization",meta=(ToolTip="Overrides block materials and colors chunk meshes by their dominant biome Preview Color."))
    ```

## AVWVWorldActor::bEnableWorldCutaway { #avwvworldactor-benableworldcutaway }

`PROPERTY` · source line 498

Render-only cutaway. Voxels on the positive side of the plane are hidden and the cut face is meshed. Does not remove terrain data or player edits. Regenerate after changing.

```cpp
bool bEnableWorldCutaway=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Visualization",meta=(ToolTip="Render-only cutaway. Voxels on the positive side of the plane are hidden and the cut face is meshed. Does not remove terrain data or player edits. Regenerate after changing."))
    ```

## AVWVWorldActor::CutawayAxis { #avwvworldactor-cutawayaxis }

`PROPERTY` · source line 500

World voxel axis used by the render-only cutaway plane.

```cpp
EVWVCutawayAxis CutawayAxis=EVWVCutawayAxis::Y;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Visualization",meta=(EditCondition="bEnableWorldCutaway"))
    ```

## AVWVWorldActor::CutawayVoxelCoordinate { #avwvworldactor-cutawayvoxelcoordinate }

`PROPERTY` · source line 502

Voxel coordinate of the cutaway plane along the selected axis; does not delete voxel data or player edits.

```cpp
int32 CutawayVoxelCoordinate=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Visualization",meta=(EditCondition="bEnableWorldCutaway"))
    ```

## AVWVWorldActor::RegenerateWorld { #avwvworldactor-regenerateworld }

`FUNCTION` · source line 504

Rebuild immutable generation snapshots and queue a new runtime streaming region or fixed editor preview. Clears generated data/meshes while retaining persistent block/fluid overrides; completion is asynchronous.

```cpp
void RegenerateWorld();
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(CallInEditor,BlueprintCallable,Category="World")
    ```

## AVWVWorldActor::ClearGeneratedWorld { #avwvworldactor-cleargeneratedworld }

`FUNCTION` · source line 506

Cancel outstanding generation epochs and remove generated chunk data, meshes, decorations and reuse caches. Persistent block/fluid overrides and dirty save records remain available.

```cpp
void ClearGeneratedWorld();
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(CallInEditor,BlueprintCallable,Category="World")
    ```

## AVWVWorldActor::FeatureActors { #avwvworldactor-featureactors }

`PROPERTY` · source line 508

Lifecycle/persistence manager for interactive actors authored in feature variations.

```cpp
TObjectPtr<UVWVFeatureActorComponent> FeatureActors;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="World|Feature Actors")
    ```

## AVWVWorldActor::SaveWorldChangesToSlot { #avwvworldactor-saveworldchangestoslot }

`FUNCTION` · source line 510

Explicit synchronous convenience save of sparse world changes, including actor tombstones.

```cpp
bool SaveWorldChangesToSlot(const FString& SlotName,int32 UserIndex,FString& Error);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="World|Saving")
    ```

## AVWVWorldActor::LoadWorldChangesFromSlot { #avwvworldactor-loadworldchangesfromslot }

`FUNCTION` · source line 512

Restore a complete sparse save before releasing the actor-spawn gate.

```cpp
bool LoadWorldChangesFromSlot(const FString& SlotName,int32 UserIndex,FString& Error);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="World|Saving")
    ```

## AVWVWorldActor::SaveWorldId { #avwvworldactor-saveworldid }

`PROPERTY` · source line 524

Save backend/slot label. Keep stable for this actor's world and its existing overrides.

```cpp
FName SaveWorldId=TEXT("World");
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="World|Saving")
    ```

## AVWVWorldActor::OnWorldSaveRequested { #avwvworldactor-onworldsaverequested }

`PROPERTY` · source line 529

A stable batch of modified voxels ready for your save backend. Upsert by WorldVoxel, then acknowledge this RequestId only after writing succeeds. Does not write a file automatically.

```cpp
FVWVWorldSaveRequested OnWorldSaveRequested;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintAssignable,Category="World|Saving",meta=(ToolTip="A stable batch of modified voxels ready for your save backend. Upsert by WorldVoxel, then acknowledge this RequestId only after writing succeeds. Does not write a file automatically."))
    ```

## AVWVWorldActor::OnWorldSaveCompleted { #avwvworldactor-onworldsavecompleted }

`PROPERTY` · source line 531

Raised when the host acknowledges completion/failure of an issued world-save batch.

```cpp
FVWVWorldSaveCompleted OnWorldSaveCompleted;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintAssignable,Category="World|Saving")
    ```

## AVWVWorldActor::GetPendingWorldSaveCount { #avwvworldactor-getpendingworldsavecount }

`FUNCTION` · source line 533

Number of distinct modified voxel coordinates still awaiting successful save acknowledgement, including records in the active batch and edits made while that batch is in flight.

```cpp
int32 GetPendingWorldSaveCount() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Saving")
    ```

## AVWVWorldActor::IsWorldSaveInProgress { #avwvworldactor-isworldsaveinprogress }

`FUNCTION` · source line 535

True while one save batch is awaiting completion through Complete World Changes Save. The host game owns disk/database I/O.

```cpp
bool IsWorldSaveInProgress() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Saving")
    ```

## AVWVWorldActor::GetActiveWorldSaveRequestId { #avwvworldactor-getactiveworldsaverequestid }

`FUNCTION` · source line 537

GUID of the currently outstanding save batch, or an invalid GUID when no batch is active. Acknowledge this exact ID after persistence succeeds or fails.

```cpp
FGuid GetActiveWorldSaveRequestId() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Saving")
    ```

## AVWVWorldActor::RequestWorldChangesSave { #avwvworldactor-requestworldchangessave }

`FUNCTION` · source line 538

Emit up to MaxVoxels pending positions through OnWorldSaveRequested. False when empty, already saving, no handler, or during a fluid transaction. Only one batch is in flight per actor. No disk write or generation occurs.

```cpp
bool RequestWorldChangesSave(int32 MaxVoxels=4096);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="World|Saving",meta=(ToolTip="Emit up to MaxVoxels pending positions through OnWorldSaveRequested. False when empty, already saving, no handler, or during a fluid transaction. Only one batch is in flight per actor. No disk write or generation occurs."))
    ```

## AVWVWorldActor::CompleteWorldChangesSave { #avwvworldactor-completeworldchangessave }

`FUNCTION` · source line 539

Acknowledge the matching request after your backend finishes. Success clears only unchanged captured revisions from the pending queue. Failure retains them. Persistent voxel overrides remain. Call on the game thread.

```cpp
bool CompleteWorldChangesSave(FGuid RequestId,bool bSucceeded);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="World|Saving",meta=(ToolTip="Acknowledge the matching request after your backend finishes. Success clears only unchanged captured revisions from the pending queue. Failure retains them. Persistent voxel overrides remain. Call on the game thread."))
    ```

## AVWVWorldActor::QueueExistingWorldChangesForSave { #avwvworldactor-queueexistingworldchangesforsave }

`FUNCTION` · source line 540

Explicitly queue all existing overrides for a new save destination, including authored/legacy/restored edits. Walks modified voxels only; can be expensive for large edited worlds. Already pending entries retain their revisions.

```cpp
int32 QueueExistingWorldChangesForSave();
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="World|Saving",meta=(ToolTip="Explicitly queue all existing overrides for a new save destination, including authored/legacy/restored edits. Walks modified voxels only; can be expensive for large edited worlds. Already pending entries retain their revisions."))
    ```

## AVWVWorldActor::ApplySavedWorldChanges { #avwvworldactor-applysavedworldchanges }

`FUNCTION` · source line 541

Validate then merge saved voxel overrides without marking them dirty. World ID/seed/version must match. Rejects unknown definitions, active save requests and overlapping unsaved edits. Regenerate=true rebuilds once after import; false requires generation already stopped/cleared, then regenerate or preload after all batches.

```cpp
bool ApplySavedWorldChanges(const FVWVWorldSaveBatch& Batch,FString& Error,bool bRegenerate=true);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="World|Saving",meta=(ToolTip="Validate then merge saved voxel overrides without marking them dirty. World ID/seed/version must match. Rejects unknown definitions, active save requests and overlapping unsaved edits. Regenerate=true rebuilds once after import; false requires generation already stopped/cleared, then regenerate or preload after all batches."))
    ```

## AVWVWorldActor::RefreshStreaming { #avwvworldactor-refreshstreaming }

`FUNCTION` · source line 542

Refresh desired chunks immediately after a teleport or streaming-setting change. Keeps cached data and saved edits.

```cpp
void RefreshStreaming();
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="World|Runtime Streaming",meta=(ToolTip="Refresh desired chunks immediately after a teleport or streaming-setting change. Keeps cached data and saved edits."))
    ```

## AVWVWorldActor::IsChunkDataLoaded { #avwvworldactor-ischunkdataloaded }

`FUNCTION` · source line 544

True when solid voxel data for this FIntVector chunk coordinate is resident. Does not imply a mesh, collision body or resolved neighbor data is ready.

```cpp
bool IsChunkDataLoaded(FIntVector Chunk) const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Runtime Streaming")
    ```

## AVWVWorldActor::ToggleBiomeColorView { #avwvworldactor-togglebiomecolorview }

`FUNCTION` · source line 545

Toggle biome-color rendering and regenerate the current preview.

```cpp
void ToggleBiomeColorView();
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(CallInEditor,BlueprintCallable,Category="World|Visualization",meta=(ToolTip="Toggle biome-color rendering and regenerate the current preview."))
    ```

## AVWVWorldActor::SetVoxelBlockAt { #avwvworldactor-setvoxelblockat }

`FUNCTION` · source line 547

Apply a block override at an integer world-voxel coordinate on authority. Uses a registered stable BlockId; Air removes a block. Returns false on invalid/rejected edits and queues affected mesh/save/network work on success. Clients should use a player block-edit component.

```cpp
bool SetVoxelBlockAt(FIntVector WorldVoxel,FName BlockId);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="World|Blocks")
    ```

## AVWVWorldActor::bCheckBlockPlacementActorOverlaps { #avwvworldactor-bcheckblockplacementactoroverlaps }

`PROPERTY` · source line 549

Reject explicit block placement where another actor blocks the configured collision channel. Applied on authority by direct setters and server edit requests; does not change procedural generation, saved edits, removal or fluid reactions.

```cpp
bool bCheckBlockPlacementActorOverlaps=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Blocks|Placement")
    ```

## AVWVWorldActor::BlockPlacementCollisionChannel { #avwvworldactor-blockplacementcollisionchannel }

`PROPERTY` · source line 551

Other actors must Block this channel and have query collision enabled to prevent placement. The voxel world's own components are ignored; the placing pawn is not ignored.

```cpp
TEnumAsByte<ECollisionChannel> BlockPlacementCollisionChannel=ECC_Visibility;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Blocks|Placement",meta=(EditCondition="bCheckBlockPlacementActorOverlaps"))
    ```

## AVWVWorldActor::BlockPlacementCollisionInset { #avwvworldactor-blockplacementcollisioninset }

`PROPERTY` · source line 553

Shrink each side of the voxel's world-space overlap box by this many centimeters, preventing adjacent contact from rejecting placement. Clamped below the smallest half extent so the query remains nonempty.

```cpp
float BlockPlacementCollisionInset=1.f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Blocks|Placement",meta=(ClampMin="0",EditCondition="bCheckBlockPlacementActorOverlaps",Units="cm"))
    ```

## AVWVWorldActor::bBlockPlacementTraceComplex { #avwvworldactor-bblockplacementtracecomplex }

`PROPERTY` · source line 555

Query complex collision where supported by the other component's collision configuration. Simple collision is faster and recommended for gameplay blockers.

```cpp
bool bBlockPlacementTraceComplex=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Blocks|Placement",meta=(EditCondition="bCheckBlockPlacementActorOverlaps"))
    ```

## AVWVWorldActor::IsBlockPlacementClear { #avwvworldactor-isblockplacementclear }

`FUNCTION` · source line 557

Preview the actor-overlap rule using this world's current collision scene. Does not edit cells or validate reach, permissions, voxel occupancy or authority. Server placement always repeats this check. Air removal and a disabled rule return true. Requires a valid registered block after generation snapshots are initialized.

```cpp
bool IsBlockPlacementClear(FIntVector WorldVoxel,FName BlockId,FString& Reason) const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,BlueprintPure=false,Category="World|Blocks|Placement")
    ```

## AVWVWorldActor::TraceLoadedVoxelRay { #avwvworldactor-traceloadedvoxelray }

`FUNCTION` · source line 559

Pick loaded solid or fluid voxel cells without requiring collision. Returns false at unknown data, world bounds or the MaxCells traversal budget. Partial fluids are picked as full cells.

```cpp
bool TraceLoadedVoxelRay(FVector Start,FVector End,FIntVector& HitVoxel,FIntVector& AdjacentVoxel,bool bIncludeFluids=true,int32 MaxCells=4096) const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,BlueprintPure=false,Category="World|Coordinates",meta=(AdvancedDisplay="MaxCells",ToolTip="Pick loaded solid or fluid voxel cells without requiring collision. Returns false at unknown data, world bounds or the MaxCells traversal budget. Partial fluids are picked as full cells."))
    ```

## AVWVWorldActor::OnVoxelBlockChanged { #avwvworldactor-onvoxelblockchanged }

`PROPERTY` · source line 560

Explicit block edits, including reaction products. Generation does not emit one event per voxel. Mesh/collision updates finish asynchronously.

```cpp
FVWVVoxelBlockChanged OnVoxelBlockChanged;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintAssignable,Category="World|Blocks",meta=(ToolTip="Explicit block edits, including reaction products. Generation does not emit one event per voxel. Mesh/collision updates finish asynchronously."))
    ```

## AVWVWorldActor::bEnableFluidReactions { #avwvworldactor-benablefluidreactions }

`PROPERTY` · source line 563

Contact reactions run inside the enabled fluid simulation step, including static/source fluids. Regenerate after changing rules or initial activation settings.

```cpp
bool bEnableFluidReactions=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Fluid Reactions",meta=(ToolTip="Contact reactions run inside the enabled fluid simulation step, including static/source fluids. Regenerate after changing rules or initial activation settings."))
    ```

## AVWVWorldActor::FluidReactionRules { #avwvworldactor-fluidreactionrules }

`PROPERTY` · source line 564

Reusable fluid-pair rules. Results and referenced fluids are registered automatically. Higher priority wins; equal priority follows this order. Regenerate after editing.

```cpp
TArray<TObjectPtr<UVWVFluidReactionRule>> FluidReactionRules;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Fluid Reactions",meta=(ToolTip="Reusable fluid-pair rules. Results and referenced fluids are registered automatically. Higher priority wins; equal priority follows this order. Regenerate after editing."))
    ```

## AVWVWorldActor::MaxFluidReactionsPerStep { #avwvworldactor-maxfluidreactionsperstep }

`PROPERTY` · source line 565

Maximum contact transactions per fluid step, sharing its time/update budget. Zero pauses reactions; matching cells wait rather than bypassing the rule.

```cpp
int32 MaxFluidReactionsPerStep=8;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Fluid Reactions",meta=(ClampMin="0",ClampMax="128",ToolTip="Maximum contact transactions per fluid step, sharing its time/update budget. Zero pauses reactions; matching cells wait rather than bypassing the rule."))
    ```

## AVWVWorldActor::OnFluidReaction { #avwvworldactor-onfluidreaction }

`PROPERTY` · source line 566

Broadcast once after both reaction cells are updated. Bind optional particles, audio or gameplay here; no effects or Actors are spawned by the fluid system.

```cpp
FVWVFluidReactionCompleted OnFluidReaction;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintAssignable,Category="World|Fluid Reactions",meta=(ToolTip="Broadcast once after both reaction cells are updated. Bind optional particles, audio or gameplay here; no effects or Actors are spawned by the fluid system."))
    ```

## AVWVWorldActor::bEnableFluidSimulation { #avwvworldactor-benablefluidsimulation }

`PROPERTY` · source line 568

Advance the bounded local fluid simulation around relevant gameplay regions.

```cpp
bool bEnableFluidSimulation=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow")
    ```

## AVWVWorldActor::bSimulateFluidsInEditor { #avwvworldactor-bsimulatefluidsineditor }

`PROPERTY` · source line 569

Opt in to flowing water in the fixed editor voxel preview. Flow edits are retained like other voxel edits. PIE simulates independently of this option.

```cpp
bool bSimulateFluidsInEditor=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ToolTip="Opt in to flowing water in the fixed editor voxel preview. Flow edits are retained like other voxel edits. PIE simulates independently of this option."))
    ```

## AVWVWorldActor::FluidStepInterval { #avwvworldactor-fluidstepinterval }

`PROPERTY` · source line 571

Seconds between fluid simulation steps.

```cpp
float FluidStepInterval=0.1f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ClampMin="0.02"))
    ```

## AVWVWorldActor::MaxFluidUpdatesPerStep { #avwvworldactor-maxfluidupdatesperstep }

`PROPERTY` · source line 573

Maximum queued fluid-cell updates processed by one simulation step.

```cpp
int32 MaxFluidUpdatesPerStep=128;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ClampMin="1"))
    ```

## AVWVWorldActor::FluidSimulationBudgetMs { #avwvworldactor-fluidsimulationbudgetms }

`PROPERTY` · source line 575

Soft CPU time budget in milliseconds for one fluid simulation update.

```cpp
float FluidSimulationBudgetMs=0.5f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ClampMin="0.05"))
    ```

## AVWVWorldActor::MaxQueuedFluidCells { #avwvworldactor-maxqueuedfluidcells }

`PROPERTY` · source line 577

Maximum pending fluid-cell wake/update entries retained by the simulation queue.

```cpp
int32 MaxQueuedFluidCells=16384;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ClampMin="64"))
    ```

## AVWVWorldActor::FluidSimulationRadius { #avwvworldactor-fluidsimulationradius }

`PROPERTY` · source line 579

Horizontal simulation radius in chunk coordinates around relevant player/world interests.

```cpp
int32 FluidSimulationRadius=4;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ClampMin="0",ClampMax="32"))
    ```

## AVWVWorldActor::FluidSimulationVerticalRadius { #avwvworldactor-fluidsimulationverticalradius }

`PROPERTY` · source line 581

Vertical simulation reach in chunk layers above and below the relevant center.

```cpp
int32 FluidSimulationVerticalRadius=1;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ClampMin="0",ClampMax="32"))
    ```

## AVWVWorldActor::bActivateGeneratedWaterFlow { #avwvworldactor-bactivategeneratedwaterflow }

`PROPERTY` · source line 582

Wake generated water only at open downward/side contacts near the active player region. Uses a bounded incremental scan, not a full ocean simulation.

```cpp
bool bActivateGeneratedWaterFlow=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ToolTip="Wake generated water only at open downward/side contacts near the active player region. Uses a bounded incremental scan, not a full ocean simulation."))
    ```

## AVWVWorldActor::bOceanCavesUseOceanWater { #avwvworldactor-boceancavesuseoceanwater }

`PROPERTY` · source line 583

Resolve static ocean water through graph-defined cave connections in all three axes. Pending water may finish after terrain publication. Sealed cavities are not automatically flooded. Independent cave pools beneath ocean columns are suppressed. Player edits retain precedence; later edits use the bounded flow system. Regenerate after changing.

```cpp
bool bOceanCavesUseOceanWater=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ToolTip="Resolve static ocean water through graph-defined cave connections in all three axes. Pending water may finish after terrain publication. Sealed cavities are not automatically flooded. Independent cave pools beneath ocean columns are suppressed. Player edits retain precedence; later edits use the bounded flow system. Regenerate after changing."))
    ```

## AVWVWorldActor::OceanOpeningCacheColumns { #avwvworldactor-oceanopeningcachecolumns }

`PROPERTY` · source line 585

Retained vertical seabed-opening results per generation snapshot. Zero disables caching; geometry/fluid results are unchanged. Bounds memory and avoids rescanning the same columns for vertical chunks.

```cpp
int32 OceanOpeningCacheColumns=16384;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ClampMin="0"))
    ```

## AVWVWorldActor::OceanCaveRetainedTiles { #avwvworldactor-oceancaveretainedtiles }

`PROPERTY` · source line 587

Completed native 16-cubed ocean/cave topology tiles retained per snapshot; active worker searches may temporarily pin additional tiles.

```cpp
int32 OceanCaveRetainedTiles=512;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ClampMin="1"))
    ```

## AVWVWorldActor::OceanCaveSearchBudget { #avwvworldactor-oceancavesearchbudget }

`PROPERTY` · source line 589

Maximum topology regions/components visited to prove one ocean connection. Budget-limited water stays unresolved and backs off; increase this budget and regenerate to retry with a larger bound.

```cpp
int32 OceanCaveSearchBudget=4096;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ClampMin="1"))
    ```

## AVWVWorldActor::OceanCavePlanningBudgetMs { #avwvworldactor-oceancaveplanningbudgetms }

`PROPERTY` · source line 591

Soft worker time slice for cave-water classification per chunk job. Unfinished cells remain explicitly unresolved and receive bounded fluid-only follow-up jobs.

```cpp
float OceanCavePlanningBudgetMs=2.f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ClampMin="0.05"))
    ```

## AVWVWorldActor::OceanCaveRetryInterval { #avwvworldactor-oceancaveretryinterval }

`PROPERTY` · source line 593

Minimum seconds between cave-water follow-ups for one chunk. Progress resumes promptly; stalled searches back off.

```cpp
float OceanCaveRetryInterval=0.25f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ClampMin="0.001",Units="s"))
    ```

## AVWVWorldActor::OceanCaveMaxRetryInterval { #avwvworldactor-oceancavemaxretryinterval }

`PROPERTY` · source line 595

Maximum seconds between stalled cave-water retries. Pending water remains unknown; changing graph/seed settings and regenerating resets retry state.

```cpp
float OceanCaveMaxRetryInterval=30.f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ClampMin="0.001",Units="s"))
    ```

## AVWVWorldActor::GetPendingOceanChunkCount { #avwvworldactor-getpendingoceanchunkcount }

`FUNCTION` · source line 597

Resident voxel-data chunks with unresolved static ocean/cave classification; independent of terrain/collision readiness. Includes retained data outside the active streaming radius.

```cpp
int32 GetPendingOceanChunkCount() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Debug")
    ```

## AVWVWorldActor::SetVoxelFluidAt { #avwvworldactor-setvoxelfluidat }

`FUNCTION` · source line 599

On authority, place a full source of the registered FluidId at an air voxel, or clear fluid with None. Returns false for invalid/blocked/rejected placement. Does not speculatively replace another fluid type; clients use network fluid edit requests.

```cpp
bool SetVoxelFluidAt(FIntVector WorldVoxel,FName FluidId);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="World|Water")
    ```

## AVWVWorldActor::SetVoxelFluidStateAt { #avwvworldactor-setvoxelfluidstateat }

`FUNCTION` · source line 600

Set a source or flowing cell. Level is 1..15; zero/None clears it. Source cells are full-height reservoirs.

```cpp
bool SetVoxelFluidStateAt(FIntVector WorldVoxel,FName FluidId,int32 Level=15,bool bSource=false);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="World|Water",meta=(ToolTip="Set a source or flowing cell. Level is 1..15; zero/None clears it. Source cells are full-height reservoirs."))
    ```

## AVWVWorldActor::GetVoxelFluidState { #avwvworldactor-getvoxelfluidstate }

`FUNCTION` · source line 602

Return the resolved compact fluid cell at an integer world-voxel coordinate. FluidId zero is empty; nonzero IDs belong to this world runtime palette. Use Get Fluid Id At for a stable name.

```cpp
FVWVFluidVoxelData GetVoxelFluidState(FIntVector WorldVoxel);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Water")
    ```

## AVWVWorldActor::SampleFluidAtWorldLocation { #avwvworldactor-samplefluidatworldlocation }

`FUNCTION` · source line 604

Sample a world-space point using loaded voxel cells and the rendered fluid surface triangles. Unknown data returns false, distinct from known dry air. Optional upward search (0..64 cells) finds the top of the same contiguous fluid column. Unresolved depth is a known lower bound, not an invented sea level.

```cpp
bool SampleFluidAtWorldLocation(FVector WorldLocation,FVWVFluidPointSample& Sample,int32 MaxSurfaceSearchCells=0) const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Fluid Interaction",meta=(ReturnDisplayName="Data Available",ToolTip="Sample a world-space point using loaded voxel cells and the rendered fluid surface triangles. Unknown data returns false, distinct from known dry air. Optional upward search (0..64 cells) finds the top of the same contiguous fluid column. Unresolved depth is a known lower bound, not an invented sea level."))
    ```

## AVWVWorldActor::GetVoxelFluidLevel { #avwvworldactor-getvoxelfluidlevel }

`FUNCTION` · source line 606

Return the packed fluid fill level, zero for an empty cell and 1..15 for fluid. This is a cell-state level, not world-space surface height or immersion depth.

```cpp
int32 GetVoxelFluidLevel(FIntVector WorldVoxel);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Water")
    ```

## AVWVWorldActor::IsVoxelFluidSource { #avwvworldactor-isvoxelfluidsource }

`FUNCTION` · source line 608

True when the resolved fluid cell has its source flag set; returns false for an empty cell.

```cpp
bool IsVoxelFluidSource(FIntVector WorldVoxel);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Water")
    ```

## AVWVWorldActor::WakeFluidAt { #avwvworldactor-wakefluidat }

`FUNCTION` · source line 609

Wake a cell and its neighbors without loading new voxel chunks.

```cpp
void WakeFluidAt(FIntVector WorldVoxel);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="World|Water Flow",meta=(ToolTip="Wake a cell and its neighbors without loading new voxel chunks."))
    ```

## AVWVWorldActor::GetActiveFluidCellCount { #avwvworldactor-getactivefluidcellcount }

`FUNCTION` · source line 611

Number of distinct fluid cells currently queued for simulation/reaction processing. Does not count every fluid voxel in loaded chunks.

```cpp
int32 GetActiveFluidCellCount() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Water Flow")
    ```

## AVWVWorldActor::GetFluidEditStorageStats { #avwvworldactor-getfluideditstoragestats }

`FUNCTION` · source line 612

On-demand native edit-container statistics. Walks saved pages, not voxels; avoid calling every frame in a large world. Does not include UObject/global name-table or mesh memory.

```cpp
FVWVFluidEditStorageStats GetFluidEditStorageStats() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Water Flow",meta=(ToolTip="On-demand native edit-container statistics. Walks saved pages, not voxels; avoid calling every frame in a large world. Does not include UObject/global name-table or mesh memory."))
    ```

## AVWVWorldActor::RemoveVoxelBlockAt { #avwvworldactor-removevoxelblockat }

`FUNCTION` · source line 613

Removes the voxel at integer world-voxel coordinates.

```cpp
bool RemoveVoxelBlockAt(FIntVector WorldVoxel);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="World|Blocks",meta=(ToolTip="Removes the voxel at integer world-voxel coordinates."))
    ```

## AVWVWorldActor::HitResultToVoxel { #avwvworldactor-hitresulttovoxel }

`FUNCTION` · source line 615

Convert a blocking hit on this VWV World into voxel Int Vector coordinates using its transform and Voxel Size. Adjacent=true selects the neighboring placement cell; false selects the hit cell. Check Valid before using World Voxel; invalid hits return zero coordinates.

```cpp
bool HitResultToVoxel(const FHitResult& Hit,FIntVector& WorldVoxel,bool bAdjacent=true) const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Coordinates",meta=(DisplayName="Hit Result To Voxel",ReturnDisplayName="Valid",ToolTip="Convert a blocking hit on this VWV World into voxel Int Vector coordinates using its transform and Voxel Size. Adjacent=true selects the neighboring placement cell; false selects the hit cell. Check Valid before using World Voxel; invalid hits return zero coordinates."))
    ```

## AVWVWorldActor::ModifyBlockAtHit { #avwvworldactor-modifyblockathit }

`FUNCTION` · source line 617

Uses the hit location and face normal to remove the hit voxel when BlockId is Air, or place BlockId in the adjacent voxel.

```cpp
bool ModifyBlockAtHit(const FHitResult& Hit,FName BlockId);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="World|Blocks",meta=(ToolTip="Uses the hit location and face normal to remove the hit voxel when BlockId is Air, or place BlockId in the adjacent voxel."))
    ```

## AVWVWorldActor::RemoveBlockAtHit { #avwvworldactor-removeblockathit }

`FUNCTION` · source line 618

Removes the voxel hit by a trace against this world.

```cpp
bool RemoveBlockAtHit(const FHitResult& Hit);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="World|Blocks",meta=(ToolTip="Removes the voxel hit by a trace against this world."))
    ```

## AVWVWorldActor::GetGeneratedChunkCount { #avwvworldactor-getgeneratedchunkcount }

`FUNCTION` · source line 620

Number of chunks marked complete by the streaming pipeline, including retained data-only chunks that intentionally have no render mesh.

```cpp
int32 GetGeneratedChunkCount() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Debug")
    ```

## AVWVWorldActor::GetQueuedGenerationCount { #avwvworldactor-getqueuedgenerationcount }

`FUNCTION` · source line 622

Number of chunk-data coordinates waiting for worker admission. Excludes active generation jobs and completed results awaiting integration.

```cpp
int32 GetQueuedGenerationCount() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Debug")
    ```

## AVWVWorldActor::GetActiveGenerationCount { #avwvworldactor-getactivegenerationcount }

`FUNCTION` · source line 624

Number of in-flight chunk-data generation jobs. Mesh workers and completed integration/commit queues have separate counters.

```cpp
int32 GetActiveGenerationCount() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Debug")
    ```

## AVWVWorldActor::GetGenerationStats { #avwvworldactor-getgenerationstats }

`FUNCTION` · source line 626

Return cumulative generation, mesh, streaming, cache and commit diagnostics for this world since its most recent regeneration/reset. Worker CPU totals are not elapsed frame times.

```cpp
FVWVGenerationStats GetGenerationStats() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Debug")
    ```

## AVWVWorldActor::GetDesiredChunkCount { #avwvworldactor-getdesiredchunkcount }

`FUNCTION` · source line 628

Number of 3D chunk coordinates in the current requested runtime/preview region, whether queued, generating or already loaded.

```cpp
int32 GetDesiredChunkCount() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Debug")
    ```

## AVWVWorldActor::GetLoadedVoxelChunkCount { #avwvworldactor-getloadedvoxelchunkcount }

`FUNCTION` · source line 630

Number of chunk solid-data arrays currently resident. Meshes, collision and decoration readiness are tracked separately.

```cpp
int32 GetLoadedVoxelChunkCount() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Debug")
    ```

## AVWVWorldActor::GetReadyMeshCount { #avwvworldactor-getreadymeshcount }

`FUNCTION` · source line 632

Number of chunk coordinates waiting to dispatch terrain mesh work. Excludes in-flight mesh workers, pending mesh commits and the separate dirty-fluid queue.

```cpp
int32 GetReadyMeshCount() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Debug")
    ```

## AVWVWorldActor::GetPendingMeshCommitCount { #avwvworldactor-getpendingmeshcommitcount }

`FUNCTION` · source line 634

Number of completed worker mesh results waiting to be applied on the game thread.

```cpp
int32 GetPendingMeshCommitCount() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Debug")
    ```

## AVWVWorldActor::GetPendingDataIntegrationCount { #avwvworldactor-getpendingdataintegrationcount }

`FUNCTION` · source line 636

Number of completed chunk-data results waiting for budgeted game-thread integration.

```cpp
int32 GetPendingDataIntegrationCount() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Debug")
    ```

## AVWVWorldActor::GetUndergroundFieldCacheBytes { #avwvworldactor-getundergroundfieldcachebytes }

`FUNCTION` · source line 638

Accounted bytes retained by the shared native cave-field page cache, or zero without an underground snapshot. Active job references can retain additional memory.

```cpp
int64 GetUndergroundFieldCacheBytes() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Debug")
    ```

## AVWVWorldActor::GetFluidIdAt { #avwvworldactor-getfluididat }

`FUNCTION` · source line 639

Return the stable fluid definition ID at a voxel, including water, lava and custom fluids, or None when no resolved fluid is present.

```cpp
FName GetFluidIdAt(FIntVector WorldVoxel);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Water",meta=(ToolTip="Return the stable fluid definition ID at a voxel, including water, lava and custom fluids, or None when no resolved fluid is present."))
    ```

## AVWVWorldActor::IsVoxelUnderwater { #avwvworldactor-isvoxelunderwater }

`FUNCTION` · source line 640

True when this voxel contains any resolved fluid, including flowing fluid, lava and custom liquids. Use Get Fluid Id At to distinguish types; this is a voxel-state query, not a point-immersion test.

```cpp
bool IsVoxelUnderwater(FIntVector WorldVoxel);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Water",meta=(ToolTip="True when this voxel contains any resolved fluid, including flowing fluid, lava and custom liquids. Use Get Fluid Id At to distinguish types; this is a voxel-state query, not a point-immersion test."))
    ```

## AVWVWorldActor::GetWaterSurfaceAt { #avwvworldactor-getwatersurfaceat }

`FUNCTION` · source line 641

Return the base liquid-biome/regional-lake surface in voxel Z at voxel XY, or INDEX_NONE without a resolved surface. Does not measure edited/flowing fluid surfaces; use Sample Fluid At World Location for loaded-cell immersion.

```cpp
int32 GetWaterSurfaceAt(int32 WorldX,int32 WorldY);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Water",meta=(ToolTip="Return the base liquid-biome/regional-lake surface in voxel Z at voxel XY, or INDEX_NONE without a resolved surface. Does not measure edited/flowing fluid surfaces; use Sample Fluid At World Location for loaded-cell immersion."))
    ```

## AVWVWorldActor::GetLoadedWaterVoxelCount { #avwvworldactor-getloadedwatervoxelcount }

`FUNCTION` · source line 643

Count all nonempty fluid cells in loaded chunk fluid arrays, including non-water fluids. Scans resident arrays on demand; avoid calling every frame in large worlds.

```cpp
int32 GetLoadedWaterVoxelCount() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Debug")
    ```

## AVWVWorldActor::GetVoxelBlockId { #avwvworldactor-getvoxelblockid }

`FUNCTION` · source line 644

Returns the resolved block ID; Air for an empty voxel. Unloaded queries require ready shared terrain data.

```cpp
FName GetVoxelBlockId(FIntVector WorldVoxel);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="World|Blocks",meta=(ToolTip="Returns the resolved block ID; Air for an empty voxel. Unloaded queries require ready shared terrain data."))
    ```

## AVWVWorldActor::GetUndergroundBiomeAt { #avwvworldactor-getundergroundbiomeat }

`FUNCTION` · source line 645

Samples independent underground biome selection without requiring underground chunks. Returns None if shared surface terrain data is pending or no biome is eligible.

```cpp
FName GetUndergroundBiomeAt(FIntVector WorldVoxel);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="World|Underground",meta=(ToolTip="Samples independent underground biome selection without requiring underground chunks. Returns None if shared surface terrain data is pending or no biome is eligible."))
    ```

## AVWVWorldActor::CaveFeatureDebugCenter { #avwvworldactor-cavefeaturedebugcenter }

`PROPERTY` · source line 647

Voxel coordinate at the center of cave-feature candidate debugging.

```cpp
FIntVector CaveFeatureDebugCenter=FIntVector(0,0,-32);
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Underground Debug")
    ```

## AVWVWorldActor::CaveFeatureDebugRadius { #avwvworldactor-cavefeaturedebugradius }

`PROPERTY` · source line 649

Radius in voxels of the bounded region drawn by cave-feature debugging.

```cpp
int32 CaveFeatureDebugRadius=16;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Underground Debug",meta=(ClampMin="1",ClampMax="32"))
    ```

## AVWVWorldActor::ShowCaveFeatureCandidates { #avwvworldactor-showcavefeaturecandidates }

`FUNCTION` · source line 650

Asynchronously draw cave feature candidates: green accepted, red rejected, with rejection reasons. Does not change voxels.

```cpp
void ShowCaveFeatureCandidates();
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(CallInEditor,BlueprintCallable,Category="World|Underground Debug",meta=(ToolTip="Asynchronously draw cave feature candidates: green accepted, red rejected, with rejection reasons. Does not change voxels."))
    ```

## AVWVWorldActor::TryGetWorldMapSample { #avwvworldactor-trygetworldmapsample }

`FUNCTION` · source line 651

Nonblocking base-generation map sample in voxel XY. False means data is queued/pending. Reuses shared terrain and liquid-biome data without generating voxel meshes. Does not include player block edits or the legacy separate lake generator.

```cpp
bool TryGetWorldMapSample(FIntPoint WorldVoxelXY,FVWVWorldMapSample& Sample);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="World|Map",meta=(ToolTip="Nonblocking base-generation map sample in voxel XY. False means data is queued/pending. Reuses shared terrain and liquid-biome data without generating voxel meshes. Does not include player block edits or the legacy separate lake generator."))
    ```

## AVWVWorldActor::RequestWorldMapTile { #avwvworldactor-requestworldmaptile }

`FUNCTION` · source line 652

Request one 32x32 world-data tile in the background. Tile coordinates use floor division, including negative coordinates. No meshes or actors are created.

```cpp
void RequestWorldMapTile(FIntPoint TileCoordinate);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="World|Map",meta=(ToolTip="Request one 32x32 world-data tile in the background. Tile coordinates use floor division, including negative coordinates. No meshes or actors are created."))
    ```

## AVWVWorldActor::GetCachedWorldDataTileCount { #avwvworldactor-getcachedworlddatatilecount }

`FUNCTION` · source line 654

Number of terrain tile entries in the shared world-data cache. Entries can still be building rather than fully ready; no voxel chunks are allocated by this query.

```cpp
int32 GetCachedWorldDataTileCount() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Debug")
    ```

## AVWVWorldActor::GetUnresolvedWaterRegionCount { #avwvworldactor-getunresolvedwaterregioncount }

`FUNCTION` · source line 656

Number of connected-water searches that reached their safety bound without proving wet/dry connectivity. Unresolved regions remain pending rather than inventing a dry shoreline.

```cpp
int32 GetUnresolvedWaterRegionCount() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Debug")
    ```

## AVWVWorldActor::GetWorldMapDataRevision { #avwvworldactor-getworldmapdatarevision }

`FUNCTION` · source line 657

Changes whenever generation snapshots are rebuilt. Map views should discard stale base textures when this revision changes; moving or unloading chunks does not change it.

```cpp
int32 GetWorldMapDataRevision() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="World|Map",meta=(ToolTip="Changes whenever generation snapshots are rebuilt. Map views should discard stale base textures when this revision changes; moving or unloading chunks does not change it."))
    ```

## Delegate signatures

```cpp
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FVWVTerrainPreloadCompleted,FVector,WorldLocation);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FVWVTerrainPreloadFailed,const FString&,Reason);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FVWVFluidReactionCompleted,const FVWVFluidReactionEvent&,Reaction);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FVWVVoxelBlockChanged,FIntVector,WorldVoxel,FName,PreviousBlockId,FName,NewBlockId);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FVWVWorldSaveRequested,const FVWVWorldSaveBatch&,Batch);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FVWVWorldSaveCompleted,FGuid,RequestId,bool,bSucceeded,int32,PendingVoxels);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FVWVNetworkSeedReady,int32,Seed,FGuid,GenerationId);
```

## Header declarations

The complete source includes native helpers and implementation details. Private declarations are not supported public API.

??? info "Expand source header"

    ```cpp
    // Copyright 2026 ParallelBeamStudio. All Rights Reserved.
    #pragma once
    
    #include "CoreMinimal.h"
    #include "GameFramework/Actor.h"
    #include "Engine/EngineTypes.h"
    #include "VWVWorldGraph.h"
    #include "VWVBlockDefinition.h"
    #include "VWVBiomeDefinition.h"
    #include "VWVWaterGeneration.h"
    #include "VWVFluidReactionRule.h"
    #include "VWVFluidInteractionTypes.h"
    #include "VWVWorldSaveTypes.h"
    #include "VWVFeatureActorComponent.h"
    #include "VWVNetworkTypes.h"
    #include "VWVOceanRefreshPolicy.h"
    #include "VWVWorldActor.generated.h"
    
    class UProceduralMeshComponent;
    class FVWVOceanOpeningCache;
    class FVWVOceanCaveConnectivity;
    struct FProcMeshSection;
    class UMaterialInterface;
    class FVWVWorldDataCache;
    struct FVWVUndergroundSnapshot;
    class FVWVUndergroundSampler;
    struct FVWVTerrainSectionLayout;
    struct FVWVTerrainEditMeshCache;
    class FVWVTerrainEditMeshStore;
    struct FVWVFluidEditMeshCache;
    class FVWVFluidEditMeshStore;
    class UVWVBlockEditComponent;
    class APawn;
    
    UENUM(BlueprintType)
    enum class EVWVCutawayAxis : uint8 { X,Y,Z };
    
    UENUM(BlueprintType)
    enum class EVWVTerrainPreloadState : uint8 { Idle,Loading,Ready,Failed,Cancelled };
    
    DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FVWVTerrainPreloadCompleted,FVector,WorldLocation);
    DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FVWVTerrainPreloadFailed,const FString&,Reason);
    DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FVWVFluidReactionCompleted,const FVWVFluidReactionEvent&,Reaction);
    DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FVWVVoxelBlockChanged,FIntVector,WorldVoxel,FName,PreviousBlockId,FName,NewBlockId);
    DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FVWVWorldSaveRequested,const FVWVWorldSaveBatch&,Batch);
    DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FVWVWorldSaveCompleted,FGuid,RequestId,bool,bSucceeded,int32,PendingVoxels);
    DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FVWVNetworkSeedReady,int32,Seed,FGuid,GenerationId);
    
    USTRUCT(BlueprintType)
    struct FVWVWorldMapSample
    {
    	GENERATED_BODY()
    	/** Resolved terrain surface height in voxel Z for this map sample. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Map") int32 TerrainHeight=0;
    	/** Stable biome name used by generation rules, graph references and saved world identity. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Map") FName BiomeId=NAME_None;
    	/** Resolved fluid surface elevation in voxel Z; INDEX_NONE indicates no resolved water surface. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Map") int32 WaterSurface=INDEX_NONE;
    	/** Stable fluid definition name; None indicates no fluid where supported. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Map") FName FluidId=NAME_None;
    };
    
    struct FVWVChunkGenerationResult
    {
    	/** Worker CPU milliseconds for data, water, palette and feature stages; cumulative work is distinct from elapsed frame time. */
    	double DataMs=0,WaterMs=0,PaletteMs=0,FeatureMs=0;
    	/** Shared exact cave-field cache hits/misses observed while building this chunk result. */
    	uint64 SharedFieldHits=0,SharedFieldMisses=0;
    	/** Signed 3D chunk coordinate of this worker result. */
    	FIntVector Coordinate = FIntVector::ZeroValue;
    	/** World streaming epoch captured at dispatch; results from older epochs are rejected. */
    	uint32 Epoch = 0;
    	/** True when the worker deferred generation until required immutable terrain/water inputs become ready. */
    	bool bWaitingForWorldData=false;
    	/** Terrain can publish while bounded cave/ocean connectivity continues separately. */
    	bool bOceanWaterPending=false;
    	/** Follow-up job updates procedural fluid data only, preserving terrain, features and collision. */
    	bool bOceanRefreshOnly=false;
    	/** Retry hints report actual search/cell progress, missing fields and bounded-search exhaustion separately. */
    	bool bOceanRefreshProgress=false,bOceanRefreshWaiting=false,bOceanRefreshLimited=false;
    	/** Row-major XY terrain elevations in voxel Z, shared with other vertical chunks. */
    	TArray<int32> Heights;
    	/** Row-major XY static-fluid surface levels; INDEX_NONE denotes a dry column. */
    	TArray<int32> WaterSurfaceHeights;
    	/** Row-major XY water kinds: zero dry, one connected liquid-biome region, two optional regional lake. */
    	TArray<uint8> WaterRegionTypes;
    	/** Row-major dominant surface-biome indices into this generation snapshot. */
    	TArray<int32> BiomeIndices;
    	/** Dense chunk-local solid block palette indices; zero is air. */
    	TArray<uint8> Blocks;
    	/** Optional dense chunk-local two-byte fluid cells; solid data and fluid state are separate. */
    	TArray<FVWVFluidVoxelData> Fluids;
    	/** Chunk-local cell indices that require bounded wake scanning after integration. */
    	TArray<int32> FluidWakeCandidates;
    	/** Chunk-local cells occupied/reserved by procedural cave features for later precedence checks. */
    	TSet<int32> CaveFeatureCells;
        /** Deterministic actor descriptions; applied only on the game-thread authority. */
        TArray<FVWVFeatureActorPlan> FeatureActors; 
    };
    
    /** Final procedural XY columns, shared by vertical chunks. Native arrays transfer from workers. */
    struct FVWVGeneratedColumnTile
    {
    	/** XY voxel dimensions of this generated column tile, independent of chunk Z depth. */
    	FIntPoint Dimensions=FIntPoint::ZeroValue;
    	/** Parallel row-major XY columns: terrain elevation, dominant biome index and static water surface level. */
    	TArray<int32> Heights,BiomeIndices,WaterSurfaceHeights;
    	/** Row-major XY water kinds: zero dry, one connected liquid-biome region, two optional regional lake. */
    	TArray<uint8> WaterRegionTypes;
    };
    
    /** Cumulative worker CPU time is separate from elapsed streaming/frame time. Reset on regeneration. */
    USTRUCT(BlueprintType)
    struct FVWVGenerationStats
    {
    	GENERATED_BODY()
    	/** Number of chunk-data generation results included in these statistics since reset. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int32 DataChunks=0;
    	/** Number of chunk-mesh generation results included in these statistics since reset. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int32 MeshChunks=0;
    	/** Cumulative CPU milliseconds spent generating chunk block/data fields; not elapsed frame time. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") double DataMs=0;
    	/** Cumulative CPU milliseconds spent resolving generated water data. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") double WaterMs=0;
    	/** Completed fluid-only cave-water follow-ups, including attempts that remain unresolved. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int64 OceanRefreshJobs=0;
    	/** Follow-ups with neither resolved cells nor native search-frontier progress. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int64 OceanRefreshStalls=0;
    	/** Cumulative worker elapsed milliseconds for fluid-only follow-ups, also included in WaterMs. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") double OceanRefreshMs=0;
    	/** Pending cells resolved into proven water, a static pool or proven dry air by follow-ups. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int64 OceanRefreshResolvedCells=0;
    	/** Cumulative CPU milliseconds spent resolving biome/block palettes during generation. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") double PaletteMs=0;
    	/** Cumulative CPU milliseconds spent generating voxel features/decorations data. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") double FeatureMs=0;
    	/** Cumulative CPU milliseconds spent building mesh data on generation workers. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") double MeshMs=0;
    	/** Cumulative milliseconds spent preparing the immutable snapshots used by mesh generation. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") double SnapshotMs=0;
    	/** Largest single mesh-snapshot preparation time in milliseconds since statistics reset. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") double MaxSnapshotMs=0;
    	/** Number of neighbor faces resolved from already loaded data while building mesh snapshots. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int64 SnapshotLoadedFaces=0;
    	/** Number of snapshot cells that required fallback sampling rather than already loaded voxel data. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int64 SnapshotFallbackCells=0;
    	/** Cumulative milliseconds spent committing completed generated mesh/results on the game thread. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") double CommitMs=0;
    	/** Largest single result-commit time in milliseconds since statistics reset. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") double MaxCommitMs=0;
    	/** Number of generation lookups served by shared field/cache data. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int64 SharedFieldHits=0;
    	/** Number of generation lookups that required building/sampling missing shared field data. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int64 SharedFieldMisses=0;
    	/** Number of shared generation-region data refreshes performed since statistics reset. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int32 RegionRefreshes=0;
    	/** Number of runtime streaming updates recorded since statistics reset. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int64 StreamingTicks=0;
    	/** Cumulative game-thread milliseconds spent in runtime streaming updates; not average frame time. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") double StreamingMs=0;
    	/** Largest runtime streaming update duration in milliseconds since statistics reset. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") double MaxStreamingTickMs=0;
    	/** Cumulative game-thread milliseconds spent integrating completed chunk-data results. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") double DataIntegrationMs=0;
    	/** Largest single chunk-data integration duration in milliseconds since statistics reset. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") double MaxDataIntegrationMs=0;
    	/** Number of source unit fluid faces considered by fluid meshing statistics. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int64 FluidUnitFaces=0;
    	/** Number of fluid render quads emitted after face merging. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int64 FluidMeshQuads=0;
    	/** Number of fluid mesh sections whose existing buffers were retained without an upload. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int64 FluidSectionsUnchanged=0;
    	/** Number of fluid mesh sections uploaded/updated by completed mesh commits. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int64 FluidSectionsUpdated=0;
    	/** Number of terrain mesh components created instead of reusing an existing component. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int64 TerrainComponentsCreated=0;
    	/** Number of terrain mesh component allocations avoided through reuse. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int64 TerrainComponentsReused=0;
    	/** Number of terrain sections whose existing buffers were retained without an upload. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int64 TerrainSectionsUnchanged=0;
    	/** Number of existing terrain sections updated without recreating their section allocation. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int64 TerrainSectionsUpdated=0;
    	/** Number of terrain sections that required a new/recreated section allocation. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int64 TerrainSectionsRecreated=0;
    	/** Number of terrain meshing planes rebuilt because their inputs changed or were not cached. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int64 TerrainPlanesBuilt=0;
    	/** Number of terrain meshing planes reused from the edit mesh cache. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int64 TerrainPlanesReused=0;
    	/** Number of batched mesh render-state refreshes performed during result commits. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int64 MeshBatchRefreshes=0;
    	/** Number of batched collision refreshes requested by terrain commits. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int64 CollisionBatchRefreshes=0;
    	/** Number of fluid mesh rebuilds postponed by fluid mesh rate/work limits. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int64 FluidMeshRateDeferrals=0;
    	/** Number of collision updates postponed by collision commit limits. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int64 CollisionCommitDeferrals=0;
    	/** Number of fluid mesh bands rebuilt rather than reused from the edit cache. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int64 FluidBandsBuilt=0;
    	/** Number of unchanged fluid mesh bands reused from the edit cache. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int64 FluidBandsReused=0;
    	/** Number of streaming mesh-component requests satisfied by the reusable component pool. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int64 StreamingMeshPoolHits=0;
    	/** Number of mesh components returned to the streaming reuse pool. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int64 StreamingMeshesPooled=0;
    	/** Number of data tasks deferred to keep interactive/mesh work responsive. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Generation") int64 ResponsiveDataDeferrals=0;
    };
    
    struct FVWVChunkMeshSection
    {
    	// Final upload buffers are prepared by mesh workers, never shared with caches.
    	/** Worker-prepared upload buffers used only by final commits; immutable plane/band cache entries keep this null. */
    	TSharedPtr<FProcMeshSection,ESPMode::ThreadSafe> Prepared;
    	/** Chunk-local vertex positions in centimeters, using the configured voxel size. */
    	TArray<FVector> V;
    	/** Triangle vertex indices into V, grouped in threes with consistent face winding. */
    	TArray<int32> I;
    	/** One normal per vertex, including shared fluid slope normals. */
    	TArray<FVector> N;
    	/** Primary texture coordinates; merged faces repeat their material once per voxel. */
    	TArray<FVector2D> UV;
    	/** Fluid-only UV1 metadata: X=16+flow direction (0..5), Y=level/15. Zero means stationary. */
    	TArray<FVector2D> FlowUV;
    	/** Optional per-vertex debug/biome tint; omitted terrain colors imply white. */
    	TArray<FColor> Colors;
    };
    
    struct FVWVChunkMeshResult
    {
    	/** Immutable terrain cache candidate published only after this mesh result is accepted. */
    	TSharedPtr<const FVWVTerrainEditMeshCache,ESPMode::ThreadSafe> TerrainCache;
    	/** Immutable fluid-band cache candidate; stale/dirty results never replace retained entries. */
    	TSharedPtr<const FVWVFluidEditMeshCache,ESPMode::ThreadSafe> FluidCache;
    	/** Number of recomputed/reused fluid bands accounted when the mesh result commits. */
    	int32 FluidBandsBuilt=0,FluidBandsReused=0;
    	/** Number of recomputed/reused greedy terrain face planes for this result. */
    	int32 TerrainPlanesBuilt=0,TerrainPlanesReused=0;
    	/** Final terrain and fluid material-section buffers handed from workers to the game thread. */
    	TArray<FVWVChunkMeshSection> Sections,Fluids;
    	/** Generic decoration placement batches reconciled only after acceptance of this mesh snapshot. */
    	TArray<FVWVChunkDecorationBatch> Decorations;
    	/** Commit policy: preserve terrain for fluid-only results and update decorations only when this snapshot includes them. */
    	bool bFluidOnly=false,bUpdateDecorations=true;
    };
    
    /** On-demand renderer participation counts; no scene traversal during normal ticks. */
    USTRUCT(BlueprintType)
    struct FVWVRayTracingParticipation
    {
    	GENERATED_BODY()
    	/** Current number of terrain render components found by this on-demand diagnostic query. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Rendering") int32 TerrainComponents=0;
    	/** Number of terrain render components currently participating in ray tracing. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Rendering") int32 RayTracedTerrainComponents=0;
    	/** Current number of fluid/water render components found by this diagnostic query. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Rendering") int32 WaterComponents=0;
    	/** Number of fluid/water render components currently participating in ray tracing. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Rendering") int32 RayTracedWaterComponents=0;
    	/** Number of mesh-decoration render components found by this diagnostic query. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Rendering") int32 DecorationComponents=0;
    	/** Number of mesh-decoration components currently participating in ray tracing. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Rendering") int32 RayTracedDecorationComponents=0;
    	/** Total decoration mesh instances represented by this diagnostic query. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Rendering") int64 DecorationInstances=0;
    	/** Total decoration instances whose components currently participate in ray tracing. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Rendering") int64 RayTracedDecorationInstances=0;
    };
    
    USTRUCT(BlueprintType)
    struct FVWVFluidEditStorageStats
    {
    	GENERATED_BODY()
    	/** Number of fluid cells represented by persistent/runtime fluid edit overrides. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Fluids") int64 OverriddenCells=0;
    	/** Number of allocated fluid-edit storage pages. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Fluids") int32 Pages=0;
    	/** Number of fluid-edit pages using dense storage instead of a sparse representation. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Fluids") int32 DensePages=0;
    	/** Number of distinct fluid names retained by the fluid-edit storage name table. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Fluids") int32 FluidNames=0;
    	/** Estimated bytes allocated by the reported fluid-edit storage structures. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Fluids") int64 AllocatedBytes=0;
    };
    
    USTRUCT(BlueprintType)
    struct FVWVTerrainRenderStats
    {
    	GENERATED_BODY()
    	/** Number of terrain mesh components included in this render diagnostic view. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Rendering") int32 Components=0;
    	/** Total terrain mesh sections included in this render diagnostic view. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Rendering") int32 Sections=0;
    	/** Total terrain render triangles included in this diagnostic view. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Statistics|Rendering") int64 Triangles=0;
    };
    
    UCLASS(BlueprintType)
    class ULTIMATEVOXELWORLDSRUNTIME_API AVWVWorldActor : public AActor
    {
    	GENERATED_BODY()
        friend class UVWVFeatureActorComponent;
        friend struct FVWVFeatureActorTestAccess;
        friend struct FVWVBlockPlacementTestAccess;
    /** Initialize the root component and default world generation/streaming tick policy. */
    public:
    	AVWVWorldActor();
        /** Trusted synchronous native integration; no cross-plugin types. Loaded streaming cells only. */
        bool ValidateGameplayBlockTarget(APawn* Player,FIntVector Cell,FName NewId,float Reach,bool bVisibility,bool bSupport,FString& Reason);
        /** Validate and synchronously stage a trusted native block transaction against expected block/generation. Successful callers must pair it with FinishGameplayBlockCommit. */
        bool BeginGameplayBlockCommit(APawn* Player,FIntVector Cell,FName ExpectedId,FName NewId,FGuid Generation,float Reach,bool bVisibility,bool bSupport,FString& Reason);
        /** Publish only after the peer's prepared states have committed. Must pair with successful Begin. */
        void FinishGameplayBlockCommit();
        /** Read a stable block name from a loaded cell in a network-ready world; false means unavailable/out-of-bounds data. Does not force generation. */
        bool QueryLoadedGameplayBlock(FIntVector Cell,FName& BlockId) const;
        /** Loaded authoritative/predicted cell clearance query, independent of cooked mesh collision. False means unresolved; collidable fluids conservatively occupy their cell. Does not generate chunks. */
        bool QueryLoadedGameplayCollision(FIntVector Cell,bool& bOccupied) const;
    	/** Register authoritative world properties for replication; chunk meshes and minimap pixels remain client-local. */
    	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
    	/** Authoritative world seed and generation identity replicated to clients before compatible world edits can synchronize. */
    	UPROPERTY(ReplicatedUsing=OnRep_NetworkWorldState,BlueprintReadOnly,Category="World|Multiplayer") FVWVNetworkWorldState NetworkWorldState;
    	/** Raised when the authoritative world seed/generation identity becomes available for generation and synchronization. */
    	UPROPERTY(BlueprintAssignable,Category="World|Multiplayer") FVWVNetworkSeedReady OnNetworkSeedReady;
    	/** True once this actor has a valid authoritative generation identity and seed. Edited-world synchronization is tracked separately by the player block-edit component. */
    	UFUNCTION(BlueprintPure,Category="World|Multiplayer") bool IsNetworkWorldReady() const {return bNetworkWorldReady;}
    	UFUNCTION(BlueprintCallable,BlueprintAuthorityOnly,Category="World|Multiplayer",meta=(ToolTip="Server-only seed change. Requires no active save. Existing overrides/unsaved edits require explicit Discard Current Edits; save the old world first. Clears old runtime overrides and regenerates all peers. Does not delete any disk save.")) bool SetNetworkWorldSeed(int32 Seed,bool bDiscardCurrentEdits=false);
    	/** Server-side game eligibility hook, after reach/visibility/native data checks.
    	 * Override for inventory, claims, protected blocks and other gameplay permissions. */
    	UFUNCTION(BlueprintNativeEvent,Category="World|Multiplayer") bool CanPlayerEditBlock(APawn* Player,FIntVector WorldVoxel,FName BlockId,FString& Reason);
    	/** Server-side gameplay permission hook for a validated fluid edit. Override to reject protected cells or apply game-specific rules; return false and set Reason on rejection. This hook does not perform the edit. */
    	UFUNCTION(BlueprintNativeEvent,Category="World|Multiplayer") bool CanPlayerEditFluid(APawn* Player,FIntVector WorldVoxel,FName FluidId,FString& Reason);
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Multiplayer",meta=(ClampMin="1",ClampMax="128",ToolTip="Server streams a union of regions around this many player pawns, using the existing streaming radii and job budgets. Clients stream only their local region. Larger player/radius counts increase memory and collision work.")) int32 MaxServerStreamingPlayers=32;
    	/** Compiled graph providing the base procedural terrain-height field. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Generation") TObjectPtr<UVWVWorldGraph> WorldGraph;
    	/** Shared profile supplying biome, cave, water and generation policy for this voxel world. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Generation") TObjectPtr<UVWVWorldGenerationProfile> GenerationProfile;
    	/** Seed used to make procedural results repeatable. The effective seed must agree across generation, networking and saves. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Generation") int32 WorldSeed=1337;
    	/** Use this actor's WorldSeed instead of the assigned generation profile's seed. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Generation",meta=(EditCondition="GenerationProfile != nullptr")) bool bOverrideProfileSeed=false;
    	/** World-space side length in centimeters of one voxel. Changes world scale and coordinate conversion, not the number of voxels. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Generation",meta=(ClampMin="50")) float VoxelSize=100.0f;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Chunks",meta=(ClampMin="8",ToolTip="Voxels per chunk on each axis. No fixed upper dimension cap; allocation/index limits and available memory still apply. Regenerate after changing dimensions.")) FIntVector ChunkDimensions=FIntVector(32,32,32);
    	/** Horizontal preview radius in chunks around PreviewCenterChunk for editor generation. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Chunks",meta=(ClampMin="0",ClampMax="8")) int32 HorizontalPreviewRadius=2;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Chunks",meta=(ClampMin="0",UIMax="8",ToolTip="Preview chunk layers above and below Preview Center Chunk, clipped to Minimum/Maximum World Voxel Z. Max Chunks Per Regenerate still controls the preview budget.")) int32 VerticalPreviewRadius=1;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Chunks",meta=(ClampMin="1",ClampMax="512",ToolTip="Maximum editor-preview chunks queued per regeneration. Preview generation is asynchronous; larger requests still increase total work and memory.")) int32 MaxChunksPerRegenerate=96;
    	/** Chunk coordinate at the center of the editor preview region; not a position in centimeters. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Chunks") FIntVector PreviewCenterChunk=FIntVector::ZeroValue;
    	/** Load/unload voxel chunks around runtime player interests instead of keeping only a fixed editor preview. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming") bool bEnableRuntimeStreaming=true;
    	/** Horizontal runtime streaming radius in chunk coordinates around player interests. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="0",ClampMax="32")) int32 HorizontalRuntimeRadius=4;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="0",UIMax="4",ToolTip="Chunk layers loaded above and below the player. No fixed upper radius cap; clipped to Minimum/Maximum World Voxel Z.")) int32 VerticalRuntimeRadius=1;
    	/** Use separate above-player and below-player vertical radii rather than the shared vertical streaming setting. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming") bool bSeparateVerticalStreamingRadii=false;
    	/** Number of vertical chunk layers retained above the player's streaming center when separate radii are enabled. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(EditCondition="bSeparateVerticalStreamingRadii",ClampMin="0")) int32 VerticalRadiusAbovePlayer=1;
    	/** Number of vertical chunk layers retained below the player's streaming center when separate radii are enabled. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(EditCondition="bSeparateVerticalStreamingRadii",ClampMin="0")) int32 VerticalRadiusBelowPlayer=2;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="-1",ToolTip="Horizontal chunk mesh radius. -1 meshes the entire data radius. Data beyond this radius remains available without render components.")) int32 MeshRuntimeRadius=-1;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="-1",ToolTip="Horizontal collision cooking radius. -1 uses the mesh radius. Re-entering this radius rebuilds collision within mesh budgets.")) int32 CollisionRuntimeRadius=-1;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="0",ClampMax="8",ToolTip="Hysteresis rings/layers retained beyond the data radius before unloading. Saved edits survive unload.")) int32 ChunkUnloadPadding=1;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(DisplayName="Directional Chunk Priority",ToolTip="Prefer generating and meshing chunks in the player's camera view direction. Changes scheduling only, not the loaded region or terrain. Off preserves distance-only generation.")) bool bDirectionalChunkPriority=false;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(EditCondition="bDirectionalChunkPriority",ClampMin="0",ClampMax="1",ToolTip="Forward generation preference: 0 uses distance only; 1 gives the strongest forward bias while retaining distance priority. Updates on the next streaming interval; work already in progress is not cancelled.")) float DirectionalChunkPriorityStrength=0.75f;
    	/** Maximum chunk-data generation jobs allowed to run concurrently; larger values use more CPU and temporary memory. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="1",ClampMax="16")) int32 MaxConcurrentChunkDataTasks=4;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ToolTip="Reduce new background data admission while terrain/water meshes are waiting. Existing jobs finish normally; voxel output and visibility settings are unchanged.")) bool bResponsiveWorkerScheduling=true;
    	/** Limit on background data generation jobs while mesh work is still pending, reserving resources for visible terrain. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="1",UIMax="16")) int32 BackgroundDataTasksWhileMeshesPending=1;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Streaming Pool",meta=(ClampMin="0",ToolTip="Retain recent terrain/water components for the same chunk coordinate. Zero disables pooling. Avoids relocating components with asynchronous collision cooks.")) int32 StreamingMeshPoolMaxComponents=64;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Streaming Pool",meta=(ClampMin="0",UIMax="512",ToolTip="Accounted idle CPU mesh geometry budget in MiB. GPU/physics allocations are not included. Zero disables pooling.")) int32 StreamingMeshPoolMB=64;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Edit Updates",meta=(ToolTip="Cache greedy face planes near players and rebuild only planes affected by changed voxels or neighbors. Does not add mesh sections/draw calls. First cold build fills the cache.")) bool bEnableLocalTerrainRebuilds=true;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Edit Updates",meta=(ClampMin="0",UIMax="512",ToolTip="Native terrain edit cache budget in MiB; zero disables it. Active worker references can temporarily exceed retained storage.")) int32 TerrainEditMeshCacheMB=64;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Edit Updates",meta=(ClampMin="0",ToolTip="Horizontal cache radius around each streaming player. Chunk storage dimensions and view distance are unchanged.")) int32 TerrainEditMeshCacheRadius=2;
    	/** Use bounded cached fluid mesh rebuilding near edits instead of rebuilding unrelated fluid regions. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Fluid Updates") bool bEnableLocalFluidRebuilds=true;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Fluid Updates",meta=(ClampMin="1",ToolTip="Vertical fluid mesh band height in voxels. Neighbor padding preserves shared slopes; results retain existing material sections.")) int32 FluidMeshBandHeight=16;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Fluid Updates",meta=(ClampMin="0",ToolTip="Retained native fluid mesh cache budget in MiB. Zero disables; worker pins can add temporary memory.")) int32 FluidEditMeshCacheMB=32;
    	/** Radius in chunk coordinates around player/edit interests where fluid edit mesh caches are retained. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Fluid Updates",meta=(ClampMin="0")) int32 FluidEditMeshCacheRadius=2;
    	/** Maximum new chunk-generation tasks dispatched in one streaming update. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="1",ClampMax="8")) int32 NewChunkTasksPerTick=2;
    	/** Maximum chunk-mesh build jobs admitted by one streaming update. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="1",ClampMax="8")) int32 MeshBuildsPerTick=1;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Edit Updates",meta=(ClampMin="1",ToolTip="Maximum completed chunk mesh commits per tick, independent of worker admission. Existing time budgets also apply.")) int32 MeshCommitsPerTick=1;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Edit Updates",meta=(ClampMin="1",ToolTip="Maximum collision-bearing chunk commits per tick. A component refresh is indivisible; asynchronous cooking and previous collision remain enabled as before.")) int32 CollisionMeshCommitsPerTick=1;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Fluid Updates",meta=(ClampMin="0",ToolTip="Minimum seconds between fluid-only mesh dispatches for a chunk. Coalesces sustained edits without delaying fluid simulation. Zero disables throttling.")) float FluidMeshUpdateInterval=0.033f;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="1",ClampMax="8",ToolTip="Worker slots reserved for ready mesh jobs within the total concurrent job limit. Prevents data jobs starving visible terrain.")) int32 MaxConcurrentMeshTasks=2;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="0.1",UIMax="8",ToolTip="Game-thread mesh commit budget in milliseconds per tick. One indivisible chunk commit may exceed the budget.")) float MeshCommitBudgetMs=2;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="0.1",UIMax="8",ToolTip="Total main-thread streaming work per frame. Checked between operations; individual chunk/component operations can exceed this budget.")) float StreamingWorkBudgetMs=4;
    	/** Soft game-thread budget in milliseconds for integrating completed chunk-data results in an update. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="0.1",UIMax="4")) float DataIntegrationBudgetMs=1;
    	/** Soft game-thread budget in milliseconds for preparing/dispatching chunk-data jobs in an update. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="0.1",UIMax="4")) float DataDispatchBudgetMs=1;
    	/** Soft game-thread budget in milliseconds for committing completed mesh-decoration data in an update. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="0.1",UIMax="4")) float DecorationCommitBudgetMs=0.5f;
    	/** Soft game-thread budget in milliseconds for streaming bookkeeping and maintenance in an update. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="0.1",UIMax="4")) float StreamingMaintenanceBudgetMs=0.5f;
    	/** Seconds between normal runtime streaming-interest updates. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Runtime Streaming",meta=(ClampMin="0.05",ClampMax="2.0")) float StreamUpdateInterval=0.25f;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Data Cache",meta=(ClampMin="8",ClampMax="1024",ToolTip="Memory budget in MB for shared native terrain/biome tiles, retained independently of visible meshes. Active jobs may temporarily hold additional tile references.")) int32 WorldDataCacheMB=128;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Data Cache",meta=(ClampMin="0",ClampMax="8",ToolTip="Extra horizontal chunk rings to prefetch lightweight terrain data beyond the runtime render radius. Does not create voxel chunks or meshes.")) int32 WorldDataPrefetchRings=2;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Data Cache",meta=(ClampMin="0",ClampMax="1024",ToolTip="Shared native 3D cave-field cache retained across chunk jobs and mesh unloads. MB of accounted page storage; active jobs can pin additional pages. Zero disables. Regenerate after changing.")) int32 UndergroundFieldCacheMB=128;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Meshing",meta=(ToolTip="Merge compatible solid faces into larger quads. Preserves per-voxel decorations, material/color boundaries and repeated voxel UVs. Full stationary fluid faces may also merge when their definition permits it; sloped or moving water keeps its cell surface grid. Regenerate after changing.")) bool bUseGreedyMeshing=true;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Meshing",meta=(ToolTip="Combine terrain draw sections using the exact same material object and block collision policy. Preserves triangles, normals, UVs, colors and voxel IDs. Off restores legacy block/orientation material slots. Regenerate after changing this or block material assignments.")) bool bBatchTerrainByMaterial=true;
    	UFUNCTION(BlueprintPure,Category="World|Debug",meta=(ToolTip="Count resident terrain components, nonempty draw sections and triangles. Diagnostic scan only when requested; excludes fluids, decorations and temporary edit previews.")) FVWVTerrainRenderStats GetTerrainRenderStats() const;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Ray Tracing",meta=(DisplayName="Terrain Visible In Ray Tracing",ToolTip="Include terrain and temporary block edit previews in hardware ray tracing. Disabling can change ray-traced reflections, shadows and hardware Lumen. Normal rendering and collision remain enabled. Details edits apply immediately; use Set Ray Tracing Visibility or Refresh Ray Tracing Visibility from Blueprint/C++.")) bool bTerrainVisibleInRayTracing=true;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Ray Tracing",meta=(DisplayName="Water Visible In Ray Tracing",ToolTip="Include generated fluid meshes in hardware ray tracing. Normal water rendering and voxel fluid data are unchanged. Details edits apply immediately; use Set Ray Tracing Visibility or Refresh Ray Tracing Visibility from Blueprint/C++.")) bool bWaterVisibleInRayTracing=true;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Rendering|Ray Tracing",meta=(DisplayName="Mesh Decorations Visible In Ray Tracing",ToolTip="Include grass, pebbles and other HISM mesh decorations in hardware ray tracing. Disabling can reduce ray-tracing instance collection; it does not remove normal rendering, material animation or raster shadows. Details edits apply immediately; use Set Ray Tracing Visibility or Refresh Ray Tracing Visibility from Blueprint/C++.")) bool bMeshDecorationsVisibleInRayTracing=true;
    	UFUNCTION(BlueprintCallable,Category="World|Rendering",meta=(ToolTip="Set ray-tracing participation for terrain, fluids and mesh decorations, updating existing components without regenerating voxel data.")) void SetRayTracingVisibility(bool bTerrain,bool bWater,bool bMeshDecorations);
    	UFUNCTION(CallInEditor,BlueprintCallable,Category="World|Rendering",meta=(ToolTip="Apply the three ray-tracing visibility properties to existing generated components. Does not regenerate terrain or grass.")) void RefreshRayTracingVisibility();
    	UFUNCTION(BlueprintPure,Category="World|Rendering|Ray Tracing",meta=(ToolTip="On-demand generated component/decoration instance counts and hardware ray-tracing participation. Does not change settings or render visibility.")) FVWVRayTracingParticipation GetRayTracingParticipation() const;
    	/** Accounted native bytes retained by the terrain edit-mesh LRU. Excludes GPU/physics storage and extra immutable entries pinned by active workers. */
    	UFUNCTION(BlueprintPure,Category="World|Rendering|Edit Updates") int64 GetTerrainEditMeshCacheBytes() const;
    	/** Accounted native bytes retained by the fluid-band mesh LRU. Excludes GPU/physics allocations and extra cache snapshots pinned by active workers. */
    	UFUNCTION(BlueprintPure,Category="World|Rendering|Fluid Updates") int64 GetFluidEditMeshCacheBytes() const;
    	/** Number of idle terrain and fluid procedural mesh components retained for reuse at their original chunk coordinates. Does not count active chunk components. */
    	UFUNCTION(BlueprintPure,Category="World|Rendering|Streaming Pool") int32 GetStreamingMeshPoolCount() const {return PooledTerrainMeshes.Num()+PooledFluidMeshes.Num();}
    	/** Accounted CPU geometry bytes in the idle component pool. Does not include GPU buffers, physics allocations or active chunk meshes. */
    	UFUNCTION(BlueprintPure,Category="World|Rendering|Streaming Pool") int64 GetStreamingMeshPoolBytes() const {return StreamingMeshPoolBytes;}
    #if WITH_EDITOR
    	/** Refresh editor generation/preview state after authoring property changes. */
    	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
    	/** Refresh generated preview state after editor undo/redo. */
    	virtual void PostEditUndo() override;
    #endif
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Terrain",meta=(DisplayName="Minimum World Voxel Z",ToolTip="Inclusive world depth limit in voxel coordinates, relative to this actor. Terrain and fluids below this height are omitted; chunk loading is clipped to this bound.")) int32 MinVoxelZ=-32;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Terrain",meta=(DisplayName="Maximum World Voxel Z",ToolTip="Inclusive world height limit in voxel coordinates, relative to this actor. Terrain heights and fluids are capped here; chunk loading is clipped to this bound.")) int32 MaxVoxelZ=63;
    	/** Thickness in voxels of the surface/subsurface palette layer above deeper terrain. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Terrain",meta=(ClampMin="1")) int32 SurfaceDepth=3;
    	/** Default block definition used for the terrain's top surface when no distribution overrides it. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Blocks") TObjectPtr<UVWVBlockDefinition> SurfaceBlock;
    	/** Default block definition used beneath the top surface within the configured surface depth. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Blocks") TObjectPtr<UVWVBlockDefinition> SubsurfaceBlock;
    	/** Fallback block definition used for deeper solid terrain. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Blocks") TObjectPtr<UVWVBlockDefinition> DeepBlock;
    	/** Extra placeable blocks not produced by terrain generation, such as manufactured bricks/glass. Configure identically on server/clients before generation. Appended after generated/reaction palettes; existing indices keep their order. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Blocks") TArray<TObjectPtr<UVWVBlockDefinition>> AdditionalBlockDefinitions;
    	/** Fallback surface/grass material used by the world's default block palette. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Terrain") TObjectPtr<UMaterialInterface> GrassMaterial;
    	/** Fallback subsurface/dirt material used by the world's default block palette. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Terrain") TObjectPtr<UMaterialInterface> DirtMaterial;
    	/** Fallback deep/stone material used by the world's default block palette. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Terrain") TObjectPtr<UMaterialInterface> StoneMaterial;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Mesh Decorations",meta=(ToolTip="Render block/biome mesh decoration presets using HISM components. No Nanite or per-instance actors. Regenerate after changing.")) bool bEnableMeshDecorations=true;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Mesh Decorations",meta=(ClampMin="0",ClampMax="65536",ToolTip="Hard instance budget per 3D chunk. Zero disables decorations. Lower preset density or candidates if this cap is reached.")) int32 MaxDecorationInstancesPerChunk=2048;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Mesh Decorations",meta=(ClampMin="1",ClampMax="8",ToolTip="Maximum chunks of decoration components committed per frame. Placement transforms are generated by existing background mesh jobs.")) int32 DecorationBuildsPerTick=1;
    	/** Count mesh-decoration instances currently held by this world actor across its loaded HISM components. Does not include voxel structure blocks. */
    	UFUNCTION(BlueprintPure,Category="World|Debug") int32 GetMeshDecorationInstanceCount() const;
    	/** Start world generation/streaming automatically when gameplay begins. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Generation") bool bGenerateOnBeginPlay=true;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Startup Preload",meta=(ToolTip="Load the startup region before normal streaming, then broadcast On Terrain Preload Completed. Requires runtime streaming. Does not spawn or suppress the GameMode's default pawn.")) bool bPreloadTerrainOnBeginPlay=false;
    	UPROPERTY(EditInstanceOnly,BlueprintReadWrite,Category="World|Startup Preload",meta=(ToolTip="Optional startup location anchor, usually a Player Start. Otherwise uses an existing pawn, then the first Player Start by name, then this actor's location.")) TObjectPtr<AActor> PreloadAnchor;
    	/** Start Terrain Preload finds dry terrain before broadcasting the spawn position. Explicit Start Terrain Preload At Location requests retain their exact position. Authority only. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Startup Preload") bool bFindDryStartupLocation=true;
    	/** Maximum dry-start search distance in voxels from the startup anchor. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Startup Preload",meta=(ClampMin="0")) int32 StartupLandSearchRadius=2048;
    	/** Candidate grid spacing in voxels; smaller values find smaller islands at increased sampling cost. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Startup Preload",meta=(ClampMin="1")) int32 StartupLandSearchStep=32;
    	/** Maximum ready land candidates examined per tick. Pending shared terrain data pauses this search. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Startup Preload",meta=(ClampMin="1")) int32 StartupLandCandidatesPerTick=16;
    	/** Total candidate budget before preload reports failure instead of spawning underwater. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Startup Preload",meta=(ClampMin="1")) int32 StartupLandMaximumCandidates=16384;
    	/** Returned spawn position's clearance above the dry terrain in world units. Set for the pawn capsule used by the GameMode. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Startup Preload",meta=(ClampMin="0")) float StartupSpawnClearance=200;
    	/** Horizontal radius in chunks that the startup preload gate loads before reporting completion. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Startup Preload",meta=(ClampMin="0",ClampMax="32")) int32 PreloadHorizontalRadius=2;
    	/** Vertical chunk layers above the startup anchor included in the preload gate. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Startup Preload",meta=(ClampMin="0")) int32 PreloadVerticalRadiusAbove=0;
    	/** Vertical chunk layers below the startup anchor included in the preload gate. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Startup Preload",meta=(ClampMin="0")) int32 PreloadVerticalRadiusBelow=1;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Startup Preload",meta=(ToolTip="Make collision available before completion. Startup-region commits finish collision cooking synchronously; ordinary gameplay streaming retains async collision cooking.")) bool bPreloadCollision=true;
    	/** Require configured decoration work for the startup region to finish before preload completion. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Startup Preload") bool bWaitForPreloadDecorations=true;
    	/** Also wait for cave-water classification. Disabled by default so deep water searches cannot prevent a dry-land character spawn. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Startup Preload") bool bWaitForPreloadCaveWater=false;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Startup Preload",meta=(ClampMin="0",ToolTip="Seconds allowed for a request. Zero disables the timeout.")) float PreloadTimeoutSeconds=120;
    	/** Raised when the startup region's required data, meshes and configured collision/decorations are ready. */
    	UPROPERTY(BlueprintAssignable,Category="World|Startup Preload") FVWVTerrainPreloadCompleted OnTerrainPreloadCompleted;
    	/** Raised when a startup preload cannot complete; inspect the reason before releasing a game-specific loading gate. */
    	UPROPERTY(BlueprintAssignable,Category="World|Startup Preload") FVWVTerrainPreloadFailed OnTerrainPreloadFailed;
    	/** Current startup terrain-preload gate state, such as loading, ready, failed or cancelled. */
    	UPROPERTY(VisibleInstanceOnly,BlueprintReadOnly,Transient,Category="World|Startup Preload") EVWVTerrainPreloadState TerrainPreloadState=EVWVTerrainPreloadState::Idle;
    	/** World-space anchor position of the current/latest startup preload request. */
    	UPROPERTY(VisibleInstanceOnly,BlueprintReadOnly,Transient,Category="World|Startup Preload") FVector PreloadWorldLocation=FVector::ZeroVector;
    	/** Number of required startup preload chunks currently ready under the configured gate requirements. */
    	UPROPERTY(VisibleInstanceOnly,BlueprintReadOnly,Transient,Category="World|Startup Preload") int32 PreloadReadyChunks=0;
    	/** Total chunks required by the current startup preload request. */
    	UPROPERTY(VisibleInstanceOnly,BlueprintReadOnly,Transient,Category="World|Startup Preload") int32 PreloadTotalChunks=0;
    	/** Explanation of the latest startup-preload failure; empty when no failure is recorded. */
    	UPROPERTY(VisibleInstanceOnly,BlueprintReadOnly,Transient,Category="World|Startup Preload") FString PreloadFailureReason;
    	UFUNCTION(BlueprintCallable,Category="World|Startup Preload",meta=(ToolTip="Begin or replace a startup preload request using its anchor/pawn/Player Start. Bind completion before calling. No pawn is required.")) bool StartTerrainPreload();
    	UFUNCTION(BlueprintCallable,Category="World|Startup Preload",meta=(ToolTip="Preload a nearby region around an explicit world-space position. Completion means voxel data and meshes are committed, including required collision and optional decorations.")) bool StartTerrainPreloadAtLocation(FVector WorldLocation);
    	UFUNCTION(BlueprintCallable,Category="World|Startup Preload",meta=(ToolTip="Cancel the loading gate and resume normal streaming. Does not erase terrain or saved edits.")) void CancelTerrainPreload();
    	/** Fraction of requested startup chunks ready, from zero to one. Remains below one until the stable readiness sweep completes; consult TerrainPreloadState for idle, failure or cancellation. */
    	UFUNCTION(BlueprintPure,Category="World|Startup Preload") float GetTerrainPreloadProgress() const {return TerrainPreloadState==EVWVTerrainPreloadState::Ready?1.f:(PreloadTotalChunks>0?FMath::Min(.99f,float(PreloadReadyChunks)/float(PreloadTotalChunks)):0.f);}
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Visualization",meta=(ToolTip="Overrides block materials and colors chunk meshes by their dominant biome Preview Color.")) bool bShowBiomeColorView=false;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Visualization",meta=(ToolTip="Render-only cutaway. Voxels on the positive side of the plane are hidden and the cut face is meshed. Does not remove terrain data or player edits. Regenerate after changing.")) bool bEnableWorldCutaway=false;
    	/** World voxel axis used by the render-only cutaway plane. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Visualization",meta=(EditCondition="bEnableWorldCutaway")) EVWVCutawayAxis CutawayAxis=EVWVCutawayAxis::Y;
    	/** Voxel coordinate of the cutaway plane along the selected axis; does not delete voxel data or player edits. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Visualization",meta=(EditCondition="bEnableWorldCutaway")) int32 CutawayVoxelCoordinate=0;
    	/** Rebuild immutable generation snapshots and queue a new runtime streaming region or fixed editor preview. Clears generated data/meshes while retaining persistent block/fluid overrides; completion is asynchronous. */
    	UFUNCTION(CallInEditor,BlueprintCallable,Category="World") void RegenerateWorld();
    	/** Cancel outstanding generation epochs and remove generated chunk data, meshes, decorations and reuse caches. Persistent block/fluid overrides and dirty save records remain available. */
    	UFUNCTION(CallInEditor,BlueprintCallable,Category="World") void ClearGeneratedWorld();
        /** Lifecycle/persistence manager for interactive actors authored in feature variations. */
        UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="World|Feature Actors") TObjectPtr<UVWVFeatureActorComponent> FeatureActors;
        /** Explicit synchronous convenience save of sparse world changes, including actor tombstones. */
        UFUNCTION(BlueprintCallable,Category="World|Saving") bool SaveWorldChangesToSlot(const FString& SlotName,int32 UserIndex,FString& Error);
        /** Restore a complete sparse save before releasing the actor-spawn gate. */
        UFUNCTION(BlueprintCallable,Category="World|Saving") bool LoadWorldChangesFromSlot(const FString& SlotName,int32 UserIndex,FString& Error);
        /** Complete opaque sparse checkpoint for a host-owned combined save. Does not write disk or acknowledge dirty revisions. */
        bool CaptureCheckpointData(TArray<uint8>& Data,FString& Error,int32 MaximumChanges);
        /** Startup-only validation: identity/seed/definitions must match and this world must have no existing persistent edits or actor records. */
        bool ValidateCheckpointData(const TArray<uint8>& Data,FString& Error);
        /** Apply a validated complete checkpoint to a pristine startup world; terrain mesh/collision generation remains asynchronous. */
        bool RestoreCheckpointData(const TArray<uint8>& Data,FString& Error);
        /** Acknowledge matching captured revisions only after a host checkpoint has committed durably. */
        void AcknowledgeCheckpointData(const TArray<uint8>& Data);
        /** Loaded and meshed chunk/collision readiness at a world-space point for host spawn/loading gates. Does not generate terrain. */
        bool IsCheckpointCollisionReady(FVector WorldLocation) const;
    	/** Save backend/slot label. Keep stable for this actor's world and its existing overrides. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="World|Saving") FName SaveWorldId=TEXT("World");
    	/** Prepare an idle startup world for an external complete checkpoint. Does not generate terrain; preload after restoration. */
    	bool PrepareCheckpointWorld(FName WorldId,int32 Seed,FString& Error);
    	/** Query derived procedural elevation once shared column data is ready; false means unresolved, not a dry/empty column. */
    	bool TryGetTerrainSurfaceHeight(FIntPoint Column,int32& Height);
    	UPROPERTY(BlueprintAssignable,Category="World|Saving",meta=(ToolTip="A stable batch of modified voxels ready for your save backend. Upsert by WorldVoxel, then acknowledge this RequestId only after writing succeeds. Does not write a file automatically.")) FVWVWorldSaveRequested OnWorldSaveRequested;
    	/** Raised when the host acknowledges completion/failure of an issued world-save batch. */
    	UPROPERTY(BlueprintAssignable,Category="World|Saving") FVWVWorldSaveCompleted OnWorldSaveCompleted;
    	/** Number of distinct modified voxel coordinates still awaiting successful save acknowledgement, including records in the active batch and edits made while that batch is in flight. */
    	UFUNCTION(BlueprintPure,Category="World|Saving") int32 GetPendingWorldSaveCount() const {return PendingVoxelSaveRevisions.Num()+(FeatureActors?FeatureActors->GetPendingActorSaveCount():0);}
    	/** True while one save batch is awaiting completion through Complete World Changes Save. The host game owns disk/database I/O. */
    	UFUNCTION(BlueprintPure,Category="World|Saving") bool IsWorldSaveInProgress() const {return ActiveWorldSaveId.IsValid();}
    	/** GUID of the currently outstanding save batch, or an invalid GUID when no batch is active. Acknowledge this exact ID after persistence succeeds or fails. */
    	UFUNCTION(BlueprintPure,Category="World|Saving") FGuid GetActiveWorldSaveRequestId() const {return ActiveWorldSaveId;}
    	UFUNCTION(BlueprintCallable,Category="World|Saving",meta=(ToolTip="Emit up to MaxVoxels pending positions through OnWorldSaveRequested. False when empty, already saving, no handler, or during a fluid transaction. Only one batch is in flight per actor. No disk write or generation occurs.")) bool RequestWorldChangesSave(int32 MaxVoxels=4096);
    	UFUNCTION(BlueprintCallable,Category="World|Saving",meta=(ToolTip="Acknowledge the matching request after your backend finishes. Success clears only unchanged captured revisions from the pending queue. Failure retains them. Persistent voxel overrides remain. Call on the game thread.")) bool CompleteWorldChangesSave(FGuid RequestId,bool bSucceeded);
    	UFUNCTION(BlueprintCallable,Category="World|Saving",meta=(ToolTip="Explicitly queue all existing overrides for a new save destination, including authored/legacy/restored edits. Walks modified voxels only; can be expensive for large edited worlds. Already pending entries retain their revisions.")) int32 QueueExistingWorldChangesForSave();
    	UFUNCTION(BlueprintCallable,Category="World|Saving",meta=(ToolTip="Validate then merge saved voxel overrides without marking them dirty. World ID/seed/version must match. Rejects unknown definitions, active save requests and overlapping unsaved edits. Regenerate=true rebuilds once after import; false requires generation already stopped/cleared, then regenerate or preload after all batches.")) bool ApplySavedWorldChanges(const FVWVWorldSaveBatch& Batch,FString& Error,bool bRegenerate=true);
    	UFUNCTION(BlueprintCallable,Category="World|Runtime Streaming",meta=(ToolTip="Refresh desired chunks immediately after a teleport or streaming-setting change. Keeps cached data and saved edits.")) void RefreshStreaming();
    	/** True when solid voxel data for this FIntVector chunk coordinate is resident. Does not imply a mesh, collision body or resolved neighbor data is ready. */
    	UFUNCTION(BlueprintPure,Category="World|Runtime Streaming") bool IsChunkDataLoaded(FIntVector Chunk) const { return ChunkVoxelData.Contains(Chunk); }
    	UFUNCTION(CallInEditor,BlueprintCallable,Category="World|Visualization",meta=(ToolTip="Toggle biome-color rendering and regenerate the current preview.")) void ToggleBiomeColorView();
    	/** Apply a block override at an integer world-voxel coordinate on authority. Uses a registered stable BlockId; Air removes a block. Returns false on invalid/rejected edits and queues affected mesh/save/network work on success. Clients should use a player block-edit component. */
    	UFUNCTION(BlueprintCallable,Category="World|Blocks") bool SetVoxelBlockAt(FIntVector WorldVoxel,FName BlockId);
    	/** Reject explicit block placement where another actor blocks the configured collision channel. Applied on authority by direct setters and server edit requests; does not change procedural generation, saved edits, removal or fluid reactions. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Blocks|Placement") bool bCheckBlockPlacementActorOverlaps=true;
    	/** Other actors must Block this channel and have query collision enabled to prevent placement. The voxel world's own components are ignored; the placing pawn is not ignored. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Blocks|Placement",meta=(EditCondition="bCheckBlockPlacementActorOverlaps")) TEnumAsByte<ECollisionChannel> BlockPlacementCollisionChannel=ECC_Visibility;
    	/** Shrink each side of the voxel's world-space overlap box by this many centimeters, preventing adjacent contact from rejecting placement. Clamped below the smallest half extent so the query remains nonempty. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Blocks|Placement",meta=(ClampMin="0",EditCondition="bCheckBlockPlacementActorOverlaps",Units="cm")) float BlockPlacementCollisionInset=1.f;
    	/** Query complex collision where supported by the other component's collision configuration. Simple collision is faster and recommended for gameplay blockers. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Blocks|Placement",meta=(EditCondition="bCheckBlockPlacementActorOverlaps")) bool bBlockPlacementTraceComplex=false;
    	/** Preview the actor-overlap rule using this world's current collision scene. Does not edit cells or validate reach, permissions, voxel occupancy or authority. Server placement always repeats this check. Air removal and a disabled rule return true. Requires a valid registered block after generation snapshots are initialized. */
    	UFUNCTION(BlueprintCallable,BlueprintPure=false,Category="World|Blocks|Placement") bool IsBlockPlacementClear(FIntVector WorldVoxel,FName BlockId,FString& Reason) const;
    	/** Trace loaded voxel cells, including non-colliding liquids. Returns the first occupied cell and the preceding placement cell. Stops at unknown data; never generates chunks. Fluid picking uses whole voxel cells, including partially filled cells. */
    	UFUNCTION(BlueprintCallable,BlueprintPure=false,Category="World|Coordinates",meta=(AdvancedDisplay="MaxCells",ToolTip="Pick loaded solid or fluid voxel cells without requiring collision. Returns false at unknown data, world bounds or the MaxCells traversal budget. Partial fluids are picked as full cells.")) bool TraceLoadedVoxelRay(FVector Start,FVector End,FIntVector& HitVoxel,FIntVector& AdjacentVoxel,bool bIncludeFluids=true,int32 MaxCells=4096) const;
    	UPROPERTY(BlueprintAssignable,Category="World|Blocks",meta=(ToolTip="Explicit block edits, including reaction products. Generation does not emit one event per voxel. Mesh/collision updates finish asynchronously.")) FVWVVoxelBlockChanged OnVoxelBlockChanged;
    	/** Native event access through runtime-owned code, so consumers do not embed this member's offset. */
    	FVWVVoxelBlockChanged& GetVoxelBlockChangedEvent();
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Fluid Reactions",meta=(ToolTip="Contact reactions run inside the enabled fluid simulation step, including static/source fluids. Regenerate after changing rules or initial activation settings.")) bool bEnableFluidReactions=true;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Fluid Reactions",meta=(ToolTip="Reusable fluid-pair rules. Results and referenced fluids are registered automatically. Higher priority wins; equal priority follows this order. Regenerate after editing.")) TArray<TObjectPtr<UVWVFluidReactionRule>> FluidReactionRules;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Fluid Reactions",meta=(ClampMin="0",ClampMax="128",ToolTip="Maximum contact transactions per fluid step, sharing its time/update budget. Zero pauses reactions; matching cells wait rather than bypassing the rule.")) int32 MaxFluidReactionsPerStep=8;
    	UPROPERTY(BlueprintAssignable,Category="World|Fluid Reactions",meta=(ToolTip="Broadcast once after both reaction cells are updated. Bind optional particles, audio or gameplay here; no effects or Actors are spawned by the fluid system.")) FVWVFluidReactionCompleted OnFluidReaction;
    	/** Advance the bounded local fluid simulation around relevant gameplay regions. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow") bool bEnableFluidSimulation=true;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ToolTip="Opt in to flowing water in the fixed editor voxel preview. Flow edits are retained like other voxel edits. PIE simulates independently of this option.")) bool bSimulateFluidsInEditor=false;
    	/** Seconds between fluid simulation steps. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ClampMin="0.02")) float FluidStepInterval=0.1f;
    	/** Maximum queued fluid-cell updates processed by one simulation step. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ClampMin="1")) int32 MaxFluidUpdatesPerStep=128;
    	/** Soft CPU time budget in milliseconds for one fluid simulation update. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ClampMin="0.05")) float FluidSimulationBudgetMs=0.5f;
    	/** Maximum pending fluid-cell wake/update entries retained by the simulation queue. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ClampMin="64")) int32 MaxQueuedFluidCells=16384;
    	/** Horizontal simulation radius in chunk coordinates around relevant player/world interests. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ClampMin="0",ClampMax="32")) int32 FluidSimulationRadius=4;
    	/** Vertical simulation reach in chunk layers above and below the relevant center. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ClampMin="0",ClampMax="32")) int32 FluidSimulationVerticalRadius=1;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ToolTip="Wake generated water only at open downward/side contacts near the active player region. Uses a bounded incremental scan, not a full ocean simulation.")) bool bActivateGeneratedWaterFlow=true;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ToolTip="Resolve static ocean water through graph-defined cave connections in all three axes. Pending water may finish after terrain publication. Sealed cavities are not automatically flooded. Independent cave pools beneath ocean columns are suppressed. Player edits retain precedence; later edits use the bounded flow system. Regenerate after changing.")) bool bOceanCavesUseOceanWater=true;
    	/** Retained vertical seabed-opening results per generation snapshot. Zero disables caching; geometry/fluid results are unchanged. Bounds memory and avoids rescanning the same columns for vertical chunks. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ClampMin="0")) int32 OceanOpeningCacheColumns=16384;
    	/** Completed native 16-cubed ocean/cave topology tiles retained per snapshot; active worker searches may temporarily pin additional tiles. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ClampMin="1")) int32 OceanCaveRetainedTiles=512;
    	/** Maximum topology regions/components visited to prove one ocean connection. Budget-limited water stays unresolved and backs off; increase this budget and regenerate to retry with a larger bound. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ClampMin="1")) int32 OceanCaveSearchBudget=4096;
    	/** Soft worker time slice for cave-water classification per chunk job. Unfinished cells remain explicitly unresolved and receive bounded fluid-only follow-up jobs. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ClampMin="0.05")) float OceanCavePlanningBudgetMs=2.f;
    	/** Minimum seconds between cave-water follow-ups for one chunk. Progress resumes promptly; stalled searches back off. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ClampMin="0.001",Units="s")) float OceanCaveRetryInterval=0.25f;
    	/** Maximum seconds between stalled cave-water retries. Pending water remains unknown; changing graph/seed settings and regenerating resets retry state. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Water Flow",meta=(ClampMin="0.001",Units="s")) float OceanCaveMaxRetryInterval=30.f;
    	/** Resident voxel-data chunks with unresolved static ocean/cave classification; independent of terrain/collision readiness. Includes retained data outside the active streaming radius. */
    	UFUNCTION(BlueprintPure,Category="World|Debug") int32 GetPendingOceanChunkCount() const {return PendingOceanChunks.Num();}
    	/** On authority, place a full source of the registered FluidId at an air voxel, or clear fluid with None. Returns false for invalid/blocked/rejected placement. Does not speculatively replace another fluid type; clients use network fluid edit requests. */
    	UFUNCTION(BlueprintCallable,Category="World|Water") bool SetVoxelFluidAt(FIntVector WorldVoxel,FName FluidId);
    	UFUNCTION(BlueprintCallable,Category="World|Water",meta=(ToolTip="Set a source or flowing cell. Level is 1..15; zero/None clears it. Source cells are full-height reservoirs.")) bool SetVoxelFluidStateAt(FIntVector WorldVoxel,FName FluidId,int32 Level=15,bool bSource=false);
    	/** Return the resolved compact fluid cell at an integer world-voxel coordinate. FluidId zero is empty; nonzero IDs belong to this world runtime palette. Use Get Fluid Id At for a stable name. */
    	UFUNCTION(BlueprintPure,Category="World|Water") FVWVFluidVoxelData GetVoxelFluidState(FIntVector WorldVoxel);
    	/** Loaded data only: never generates chunks, evaluates terrain graphs or changes fluid cells. */
    	UFUNCTION(BlueprintPure,Category="World|Fluid Interaction",meta=(ReturnDisplayName="Data Available",ToolTip="Sample a world-space point using loaded voxel cells and the rendered fluid surface triangles. Unknown data returns false, distinct from known dry air. Optional upward search (0..64 cells) finds the top of the same contiguous fluid column. Unresolved depth is a known lower bound, not an invented sea level.")) bool SampleFluidAtWorldLocation(FVector WorldLocation,FVWVFluidPointSample& Sample,int32 MaxSurfaceSearchCells=0) const;
    	/** Return the packed fluid fill level, zero for an empty cell and 1..15 for fluid. This is a cell-state level, not world-space surface height or immersion depth. */
    	UFUNCTION(BlueprintPure,Category="World|Water") int32 GetVoxelFluidLevel(FIntVector WorldVoxel) {return GetVoxelFluidState(WorldVoxel).GetLevel();}
    	/** True when the resolved fluid cell has its source flag set; returns false for an empty cell. */
    	UFUNCTION(BlueprintPure,Category="World|Water") bool IsVoxelFluidSource(FIntVector WorldVoxel) {return GetVoxelFluidState(WorldVoxel).IsSource();}
    	UFUNCTION(BlueprintCallable,Category="World|Water Flow",meta=(ToolTip="Wake a cell and its neighbors without loading new voxel chunks.")) void WakeFluidAt(FIntVector WorldVoxel);
    	/** Number of distinct fluid cells currently queued for simulation/reaction processing. Does not count every fluid voxel in loaded chunks. */
    	UFUNCTION(BlueprintPure,Category="World|Water Flow") int32 GetActiveFluidCellCount() const {return FluidQueuedCells.Num();}
    	UFUNCTION(BlueprintPure,Category="World|Water Flow",meta=(ToolTip="On-demand native edit-container statistics. Walks saved pages, not voxels; avoid calling every frame in a large world. Does not include UObject/global name-table or mesh memory.")) FVWVFluidEditStorageStats GetFluidEditStorageStats() const;
    	UFUNCTION(BlueprintCallable,Category="World|Blocks",meta=(ToolTip="Removes the voxel at integer world-voxel coordinates.")) bool RemoveVoxelBlockAt(FIntVector WorldVoxel);
    	/** Converts a hit on this actor into grid coordinates; adjacent selects the placement side of the hit face. */
    	UFUNCTION(BlueprintPure,Category="World|Coordinates",meta=(DisplayName="Hit Result To Voxel",ReturnDisplayName="Valid",ToolTip="Convert a blocking hit on this VWV World into voxel Int Vector coordinates using its transform and Voxel Size. Adjacent=true selects the neighboring placement cell; false selects the hit cell. Check Valid before using World Voxel; invalid hits return zero coordinates.")) bool HitResultToVoxel(const FHitResult& Hit,FIntVector& WorldVoxel,bool bAdjacent=true) const;
    	/** Applies a block edit from a trace against this world. Use Air to remove the hit block; any other ID is placed in the adjacent cell. */
    	UFUNCTION(BlueprintCallable,Category="World|Blocks",meta=(ToolTip="Uses the hit location and face normal to remove the hit voxel when BlockId is Air, or place BlockId in the adjacent voxel.")) bool ModifyBlockAtHit(const FHitResult& Hit,FName BlockId);
    	UFUNCTION(BlueprintCallable,Category="World|Blocks",meta=(ToolTip="Removes the voxel hit by a trace against this world.")) bool RemoveBlockAtHit(const FHitResult& Hit);
    	/** Number of chunks marked complete by the streaming pipeline, including retained data-only chunks that intentionally have no render mesh. */
    	UFUNCTION(BlueprintPure,Category="World|Debug") int32 GetGeneratedChunkCount() const { return CompletedChunkCoordinates.Num(); }
    	/** Number of chunk-data coordinates waiting for worker admission. Excludes active generation jobs and completed results awaiting integration. */
    	UFUNCTION(BlueprintPure,Category="World|Debug") int32 GetQueuedGenerationCount() const { return ChunkGenerationQueue.Num(); }
    	/** Number of in-flight chunk-data generation jobs. Mesh workers and completed integration/commit queues have separate counters. */
    	UFUNCTION(BlueprintPure,Category="World|Debug") int32 GetActiveGenerationCount() const { return InFlightChunkData.Num(); }
    	/** Return cumulative generation, mesh, streaming, cache and commit diagnostics for this world since its most recent regeneration/reset. Worker CPU totals are not elapsed frame times. */
    	UFUNCTION(BlueprintPure,Category="World|Debug") FVWVGenerationStats GetGenerationStats() const { return GenerationStats; }
    	/** Number of 3D chunk coordinates in the current requested runtime/preview region, whether queued, generating or already loaded. */
    	UFUNCTION(BlueprintPure,Category="World|Debug") int32 GetDesiredChunkCount() const { return RuntimeDesiredChunks.Num(); }
    	/** Number of chunk solid-data arrays currently resident. Meshes, collision and decoration readiness are tracked separately. */
    	UFUNCTION(BlueprintPure,Category="World|Debug") int32 GetLoadedVoxelChunkCount() const { return ChunkVoxelData.Num(); }
    	/** Number of chunk coordinates waiting to dispatch terrain mesh work. Excludes in-flight mesh workers, pending mesh commits and the separate dirty-fluid queue. */
    	UFUNCTION(BlueprintPure,Category="World|Debug") int32 GetReadyMeshCount() const { return ReadyToMeshChunks.Num(); }
    	/** Number of completed worker mesh results waiting to be applied on the game thread. */
    	UFUNCTION(BlueprintPure,Category="World|Debug") int32 GetPendingMeshCommitCount() const { return PendingMeshResults.Num(); }
    	/** Number of completed chunk-data results waiting for budgeted game-thread integration. */
    	UFUNCTION(BlueprintPure,Category="World|Debug") int32 GetPendingDataIntegrationCount() const { return PendingDataResults.Num(); }
    	/** Accounted bytes retained by the shared native cave-field page cache, or zero without an underground snapshot. Active job references can retain additional memory. */
    	UFUNCTION(BlueprintPure,Category="World|Debug") int64 GetUndergroundFieldCacheBytes() const;
    	UFUNCTION(BlueprintPure,Category="World|Water",meta=(ToolTip="Return the stable fluid definition ID at a voxel, including water, lava and custom fluids, or None when no resolved fluid is present.")) FName GetFluidIdAt(FIntVector WorldVoxel);
    	UFUNCTION(BlueprintPure,Category="World|Water",meta=(ToolTip="True when this voxel contains any resolved fluid, including flowing fluid, lava and custom liquids. Use Get Fluid Id At to distinguish types; this is a voxel-state query, not a point-immersion test.")) bool IsVoxelUnderwater(FIntVector WorldVoxel);
    	UFUNCTION(BlueprintPure,Category="World|Water",meta=(ToolTip="Return the base liquid-biome/regional-lake surface in voxel Z at voxel XY, or INDEX_NONE without a resolved surface. Does not measure edited/flowing fluid surfaces; use Sample Fluid At World Location for loaded-cell immersion.")) int32 GetWaterSurfaceAt(int32 WorldX,int32 WorldY);
    	/** Count all nonempty fluid cells in loaded chunk fluid arrays, including non-water fluids. Scans resident arrays on demand; avoid calling every frame in large worlds. */
    	UFUNCTION(BlueprintPure,Category="World|Debug") int32 GetLoadedWaterVoxelCount() const;
    	UFUNCTION(BlueprintCallable,Category="World|Blocks",meta=(ToolTip="Returns the resolved block ID; Air for an empty voxel. Unloaded queries require ready shared terrain data.")) FName GetVoxelBlockId(FIntVector WorldVoxel);
    	UFUNCTION(BlueprintCallable,Category="World|Underground",meta=(ToolTip="Samples independent underground biome selection without requiring underground chunks. Returns None if shared surface terrain data is pending or no biome is eligible.")) FName GetUndergroundBiomeAt(FIntVector WorldVoxel);
    	/** Voxel coordinate at the center of cave-feature candidate debugging. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Underground Debug") FIntVector CaveFeatureDebugCenter=FIntVector(0,0,-32);
    	/** Radius in voxels of the bounded region drawn by cave-feature debugging. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="World|Underground Debug",meta=(ClampMin="1",ClampMax="32")) int32 CaveFeatureDebugRadius=16;
    	UFUNCTION(CallInEditor,BlueprintCallable,Category="World|Underground Debug",meta=(ToolTip="Asynchronously draw cave feature candidates: green accepted, red rejected, with rejection reasons. Does not change voxels.")) void ShowCaveFeatureCandidates();
    	UFUNCTION(BlueprintCallable,Category="World|Map",meta=(ToolTip="Nonblocking base-generation map sample in voxel XY. False means data is queued/pending. Reuses shared terrain and liquid-biome data without generating voxel meshes. Does not include player block edits or the legacy separate lake generator.")) bool TryGetWorldMapSample(FIntPoint WorldVoxelXY,FVWVWorldMapSample& Sample);
    	UFUNCTION(BlueprintCallable,Category="World|Map",meta=(ToolTip="Request one 32x32 world-data tile in the background. Tile coordinates use floor division, including negative coordinates. No meshes or actors are created.")) void RequestWorldMapTile(FIntPoint TileCoordinate);
    	/** Number of terrain tile entries in the shared world-data cache. Entries can still be building rather than fully ready; no voxel chunks are allocated by this query. */
    	UFUNCTION(BlueprintPure,Category="World|Debug") int32 GetCachedWorldDataTileCount() const;
    	/** Number of connected-water searches that reached their safety bound without proving wet/dry connectivity. Unresolved regions remain pending rather than inventing a dry shoreline. */
    	UFUNCTION(BlueprintPure,Category="World|Debug") int32 GetUnresolvedWaterRegionCount() const;
    	UFUNCTION(BlueprintPure,Category="World|Map",meta=(ToolTip="Changes whenever generation snapshots are rebuilt. Map views should discard stale base textures when this revision changes; moving or unloading chunks does not change it.")) int32 GetWorldMapDataRevision() const { return WorldMapDataRevision; }
    protected:
    	/** Initialize seed, immutable snapshots and requested startup preload/runtime streaming. */
    	virtual void BeginPlay() override;
    	/** Process bounded streaming, fluid, integration, mesh and decoration work on the game thread. */
    	virtual void Tick(float DeltaSeconds) override;
    	/** Cancel native generation/water caches before UObject destruction. */
    	virtual void BeginDestroy() override;
    	/** Allow budgeted previews and generation callbacks to advance in editor viewports without Play. */
    	virtual bool ShouldTickIfViewportsOnly() const override { return true; }
    /** Cancel runtime epochs and network/preload work and release idle mesh components. */
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
    private:
        friend struct FSGPVoxelIntegrationWorldFixture;
        /** Native transaction/reentrancy guards for staging a block edit and deferring its game-facing event until peer commit succeeds. */
        bool bGameplayBlockCommit=false,bApplyingGameplayBlockCommit=false,bDeferGameplayBlockEvent=false;
        /** World-voxel coordinate of the currently staged trusted native transaction. */
        FIntVector GameplayCommitCell=FIntVector::ZeroValue;
        /** Stable pre/post block names emitted after a staged native transaction commits. */
        FName GameplayCommitBefore,GameplayCommitAfter;
    	friend struct FVWVStreamingOptimizationProbe;
    	friend struct FVWVOceanFlowTestAccess;
    	friend struct FVWVMeshCommitProbe;
    	/** Strong references to idle terrain components, keyed by their original chunk coordinate so asynchronous collision ownership is never relocated. */
    	UPROPERTY(Transient) TMap<FIntVector,TObjectPtr<UProceduralMeshComponent>> PooledTerrainMeshes;
    	/** Strong references to idle fluid components retained for reuse only at their original chunk coordinate. */
    	UPROPERTY(Transient) TMap<FIntVector,TObjectPtr<UProceduralMeshComponent>> PooledFluidMeshes;
    	/** Idle component LRU order; pair bool selects fluid versus terrain pool. */
    	TArray<TPair<FIntVector,bool>> StreamingMeshPoolOrder;
    	/** Accounted CPU geometry bytes in idle pooled components; excludes GPU/physics allocations. */
    	int64 StreamingMeshPoolBytes=0;
    	/** Remove an active component and retain it for the same chunk coordinate within pool limits, or destroy it when not retainable. */
    	void RetireStreamingMesh(FIntVector Chunk,bool bFluid);
    	/** Take a pooled component only for its original chunk coordinate; return null on a miss. */
    	UProceduralMeshComponent* AcquireStreamingMesh(FIntVector Chunk,bool bFluid);
    	/** Destroy idle pooled components and clear accounted CPU geometry bytes/order. */
    	void ClearStreamingMeshPool();
    	friend struct FVWVNetworkPerformanceProbe;
    	friend class UVWVBlockEditComponent;
    	friend class UVWVMinimapComponent;
    	/** Handle a replicated seed/generation identity on the game thread, rejecting old-generation state and restarting compatible client generation/synchronization. */
    	UFUNCTION() void OnRep_NetworkWorldState();
    	/** Network initialization/lifecycle guards; readiness requires the matching authoritative generation. */
    	bool bNetworkWorldReady=false,bNetworkBeginPlay=false;
    	/** Generation identity most recently adopted by this actor. */
    	FGuid AppliedNetworkGeneration;
    	/** Server resolved edit records, indexed separately from save acknowledgements. */
    	TArray<FVWVNetworkBlockState> NetworkBlockStates;
    	/** World voxel to its current server edit-record index. */
    	TMap<FIntVector,int32> NetworkBlockStateIndices;
    	/** Edited-record indices grouped by 3D chunk for spatial network relevancy. */
    	TMap<FIntVector,TArray<int32>> NetworkChunkSlots;
    	/** Deterministic growing index of chunks containing authoritative edit records. */
    	TArray<FIntVector> NetworkEditedChunkKeys;
    	/** Latest authoritative edit watermark per chunk for incremental subscription delivery. */
    	TMap<FIntVector,int64> NetworkChunkRevisions;
    	/** Bounded chronological edit journal used after initial synchronization snapshots. */
    	TArray<FVWVNetworkJournalEntry> NetworkBlockJournal;
    	/** Monotonic server network ordering within this generation; independent of disk-save revisions. */
    	int64 NetworkBlockRevision=0;
    	/** Maximum retained network journal records before older entries require resynchronization. */
    	static constexpr int32 NetworkJournalCapacity=8192;
    	/** Latest accepted authoritative revision per client cell, rejecting older corrections. */
    	TMap<FIntVector,int64> ClientBlockRevisions;
    	/** Unconfirmed client block previews layered over authoritative state. */
    	TMap<FIntVector,FVWVClientBlockPrediction> ClientBlockPredictions;
    	/** Establish authoritative generation identity or adopt the replicated seed before local generation. */
    	void InitializeNetworkFoundation();
    	/** Capture persistent overrides into server edit records for initial client synchronization. */
    	void PublishExistingNetworkEdits();
    	/** Clear network correction/prediction/journal state when generation changes; optionally clear fluids. */
    	void ResetNetworkOverrides(bool bClearFluids);
    	/** Publish one resolved authoritative cell to the per-chunk edit index and bounded network journal. */
    	void PublishNetworkBlockEdit(FIntVector P);
    	/** Capture a resolved cell and override-presence flags for networking; false means required data is unavailable. */
    	bool CaptureNetworkBlockState(FIntVector P,FVWVNetworkBlockState& State,bool bRequireLoaded);
    	/** Apply an authoritative batch for the matching generation, rejecting stale revisions and reporting failure in Error. */
    	bool ApplyClientBlockStates(const TArray<FVWVNetworkBlockState>& States,FGuid GenerationId,FString& Error);
    	/** Stage a local block preview without changing authoritative persistent overrides. */
    	bool BeginClientBlockPrediction(FIntVector P,FName BlockId,int32 RequestId);
    	/** Remove the matching request prediction and reveal the latest authoritative state. */
    	void EndClientBlockPrediction(FIntVector P,int32 RequestId);
    	/** Update loaded voxel data and affected meshes after prediction/correction reconciliation. */
    	void RefreshClientBlockVoxel(FIntVector P,FName EffectiveBlock);
    	/** Resolve a snapshot-local block index to a stable network/save name, including Air. */
    	FName NetworkBlockName(uint8 Index) const;
    	/** Validate player, data, reach, visibility, support and gameplay policy before a block/fluid edit; report rejection in Reason. */
    	bool ValidatePlayerBlockEdit(APawn* Player,FIntVector P,FName BlockId,float Reach,bool bCheckVisibility,bool bRequireSupport,FString& Reason,bool bFluid=false);
    	/** Test whether a horizontal cached column remains inside retained streaming regions. */
    	bool IsStreamingColumnRetained(FIntPoint C) const;
    	/** Pinned startup chunk coordinates required before the completion delegate fires. */
    	TArray<FIntVector> PreloadTargets;
    	/** Startup preload center retained until the requested region becomes stable. */
    	FIntVector PreloadCenterChunk=FIntVector::ZeroValue;
    	/** Incremental automatic startup search; explicit-location preloads never relocate their target. */
    	bool bFindingDryStartupLocation=false;
    	FIntPoint StartupSearchOrigin=FIntPoint::ZeroValue;
    	int32 StartupSearchIndex=0;
    	/** Captured horizontal and above/below vertical chunk extents of the current preload request. */
    	int32 ActivePreloadRadius=0,ActivePreloadAbove=0,ActivePreloadBelow=0;
    	/** Readiness scan cursor/count plus captured data/mesh counters used to detect a stable completed sweep. */
    	int32 PreloadScanIndex=0,PreloadScanReady=0,PreloadSweepData=0,PreloadSweepMeshes=0;
    	/** Captured preload collision/decoration requirements and fixed-center hold policy. */
    	bool bActivePreloadCollision=false,bActivePreloadDecorations=false,bHoldPreloadCenter=false;
    	/** Whether startup temporarily changed pause ticking and the original setting to restore. */
    	bool bPreloadTickOverrideActive=false,bPreloadSavedTickWhenPaused=false;
    	/** Monotonic start time in seconds for the active preload timeout. */
    	double PreloadStartedSeconds=0;
    	/** Test membership of the pinned startup preload region. */
    	bool IsPreloadChunk(FIntVector Chunk) const;
    	/** Nonblockingly check data, mesh, requested decorations and collision; report explicit collision failure separately. */
    	bool IsPreloadChunkReady(FIntVector Chunk,bool& bCollisionFailed) const;
    	/** Advance the budgeted stable-readiness sweep and publish requested startup-region completion/failure. */
    	void UpdateTerrainPreload();
    	/** Automatic starts find dry ground before dispatching voxel jobs; explicit targets keep their position. */
    	bool StartTerrainPreloadInternal(FVector WorldLocation,bool bFindDryGround);
    	/** Admit one fluid-only follow-up using the existing generation worker/result budgets. */
    	void ScheduleOceanWaterRefresh();
    	/** Mark preload failed, report its reason and restore normal tick policy. */
    	void FailTerrainPreload(const FString& Reason);
    	/** Restore tick-while-paused policy temporarily overridden by startup preload. */
    	void RestorePreloadTickPolicy();
    	/** Cumulative per-generation runtime diagnostics, returned by GetGenerationStats. */
    	FVWVGenerationStats GenerationStats;
    	/** Strong references to active terrain procedural mesh components indexed by 3D chunk coordinate. */
    	UPROPERTY(Transient) TMap<FIntVector,TObjectPtr<UProceduralMeshComponent>> ChunkMeshes;
    	/** Strong references to active fluid render/collision components indexed by 3D chunk coordinate; fluids are not one Actor per cell. */
    	UPROPERTY(Transient) TMap<FIntVector,TObjectPtr<UProceduralMeshComponent>> FluidChunkMeshes;
    	/** Temporary local block-placement preview components keyed by edited voxel, removed once the corresponding generated chunk mesh is committed. */
    	UPROPERTY(Transient) TMap<FIntVector,TObjectPtr<UProceduralMeshComponent>> PendingEditPreviewMeshes;
    	/** Game-thread strong mesh/material references and render settings resolved for immutable decoration snapshots. Worker plans use resource indices, not these UObjects. */
    	UPROPERTY(Transient) TArray<FVWVDecorationMeshResource> DecorationResources;
    	/** Strong references to each loaded chunk HISM decoration components; reconciliation updates instances without replacing unrelated chunks. */
    	UPROPERTY(Transient) TMap<FIntVector,FVWVChunkDecorationComponents> ChunkDecorations;
    	/** Per-chunk/resource stable keys mapped to current HISM swap-removal order. */
    	TMap<FIntVector,TMap<int32,FVWVDecorationComponentState>> DecorationStates;
    	/** Immutable worker decoration rules; UObject resources are retained separately. */
    	TSharedPtr<const FVWVDecorationSnapshot,ESPMode::ThreadSafe> CachedDecorations;
    	/** Accepted native placement batches waiting for budgeted HISM reconciliation. */
    	TMap<FIntVector,TArray<FVWVChunkDecorationBatch>> PendingDecorations;
    	/** Deduplicated chunk order for pending decoration commits. */
    	TArray<FIntVector> ReadyDecorationChunks;
    	/** Resolve authored presets/resources into immutable worker decoration data. */
    	void RebuildDecorationSnapshot();
    	/** Remove one chunk decoration components, pending batches and reconciliation state. */
    	void ClearChunkDecorations(FIntVector Chunk);
    	/** Invalidate candidates around an edited voxel while retaining unaffected instances. */
    	void InvalidateDecorationsAt(FIntVector EditedVoxel,FIntVector Chunk);
    	/** Stage worker-built batches for budgeted game-thread instance reconciliation. */
    	void QueueChunkDecorations(FIntVector Chunk,TArray<FVWVChunkDecorationBatch>&& Batches);
    	/** Apply pending HISM instance changes within the decoration commit budget. */
    	void BuildReadyDecorations();
    	/** Resident dense solid block arrays indexed by signed 3D chunk coordinate. */
    	TMap<FIntVector,TArray<uint8>> ChunkVoxelData;
    	/** Resident chunk-local feature/protection indices used to preserve generation precedence. */
    	TMap<FIntVector,TSet<int32>> CaveFeatureCells;
    	/** Allocated only for chunks containing fluid; each cell is a compact two-byte ID/state pair. */
    	TMap<FIntVector,TArray<FVWVFluidVoxelData>> ChunkFluidData;
    	/** Chunks settled for their current rendering policy, including intentional data-only chunks. */
    	TSet<FIntVector> CompletedChunkCoordinates;
    	/** Chunks whose current terrain mesh has been accepted/committed. */
    	TSet<FIntVector> MeshedChunkCoordinates;
    	/** Collision eligibility used by the last committed chunk mesh, detecting radius-policy changes. */
    	TMap<FIntVector,bool> ChunkCollisionState;
    	/** Primary current player/preview chunk used for distance priorities and fallback interest. */
    	FIntVector StreamingCenterChunk=FIntVector::ZeroValue;
    	/** Current authoritative player-interest centers; clients use their local interest. */
    	TArray<FIntVector> StreamingCenters;
    	/** Test render eligibility under preload, fixed-preview and runtime mesh-radius rules. */
    	bool ShouldMeshChunk(FIntVector C) const;
    	/** Test collision eligibility under preload, fixed-preview and runtime collision-radius rules. */
    	bool ShouldCollideChunk(FIntVector C) const;
    	/** Union of requested 3D data regions; membership drives admission and stale-result rejection. */
    	TSet<FIntVector> RuntimeDesiredChunks;
    	/** Chunk data worker admission slots, held until accepted game-thread integration. */
    	TSet<FIntVector> InFlightChunkData;
    	/** Bounded by resident voxel data. Fluid-only follow-ups share existing worker admission. */
    	TSet<FIntVector> PendingOceanChunks,OceanRefreshRequests;
    	TMap<FIntVector,uint64> OceanRefreshLastRun;
    	/** Snapshot-local, resident-chunk retry deadlines; removed with voxel data or generation reset. */
    	TMap<FIntVector,FVWVOceanRefreshRetry> OceanRefreshRetries;
    	uint64 OceanRefreshClock=0;
    	/** Chunk mesh admission slots, including completed results awaiting commit. */
    	TSet<FIntVector> InFlightChunkMeshes;
    	/** Completed worker mesh results waiting for game-thread publication. */
    	TMap<FIntVector,FVWVChunkMeshResult> PendingMeshResults;
    	/** Game-thread bounded LRU of immutable terrain-plane snapshots near interests. */
    	TSharedPtr<FVWVTerrainEditMeshStore> TerrainEditMeshStore;
    	/** Game-thread bounded LRU of immutable fluid-band snapshots near interests. */
    	TSharedPtr<FVWVFluidEditMeshStore> FluidEditMeshStore;
    	// Completed data retains its admission slot until the bounded integration stage.
    	TMap<FIntVector,FVWVChunkGenerationResult> PendingDataResults;
    	/** Chunks edited after an in-flight snapshot was taken; reject and rebuild those results. */
    	TSet<FIntVector> DirtyChunkMeshes;
    	/** Prioritized chunk coordinates awaiting background data admission. */
    	TArray<FIntVector> ChunkGenerationQueue;
    	/** Prioritized data-ready terrain chunks awaiting mesh snapshot/admission. */
    	TArray<FIntVector> ReadyToMeshChunks;
    	/** Generation/lifecycle token captured by every asynchronous data/mesh job. */
    	uint32 StreamEpoch=0;
    	/** World-time deadline for the next normal player-interest refresh. */
    	double NextStreamUpdateTime=0.0;
    	/** Monotonic soft per-tick and mesh-commit deadlines; zero disables an active budget scope. */
    	double StreamingTickDeadline=0.0,StreamingMeshDeadline=0.0;
    	/** True before the current soft streaming deadline, or outside a budgeted tick. */
    	bool HasStreamingTime() const;
    	/** True once cached streaming region/settings can be reused on stationary updates. */
    	bool bStreamingRegionValid=false;
    	/** Last region-defining settings compared to avoid rebuilding unchanged desired sets. */
    	TArray<int32> LastStreamingSettings;
    	/** Actor transform used to build the cached streaming region. */
    	FTransform LastStreamingTransform;
    	/** Last camera/view-forward vector used for directional work priority. */
    	FVector LastStreamingForward=FVector::ZeroVector;
    	/** Previous scheduling strength and voxel scale for detecting priority/region changes. */
    	float LastStreamingPriorityStrength=-1,LastStreamingVoxelSize=0;
    	/** Primary inclusive retention bounds used by maintenance before precise multi-interest checks. */
    	FIntVector StreamingRetainMin=FIntVector::ZeroValue,StreamingRetainMax=FIntVector::ZeroValue;
    	/** Chunk candidates awaiting budgeted unload/mesh retirement checks. */
    	TSet<FIntVector> PendingChunkRetirements;
    	/** Horizontal chunk keys with derived XY column data available for retirement. */
    	TSet<FIntPoint> CachedColumnChunks;
    	/** Horizontal cached-column candidates queued for budgeted retirement. */
    	TSet<FIntPoint> PendingColumnRetirements;
    	/** Test 3D chunk membership in runtime retention regions including unload hysteresis. */
    	bool IsChunkRetained(FIntVector C) const;
    	/** Index a cached XY column for spatially local retirement. */
    	void TrackCachedColumn(FIntPoint P);
    	/** Retire obsolete chunks/columns/components within budget while preserving persistent edits. */
    	void ProcessStreamingMaintenance();
    	/** Whether the asynchronous runtime/fixed-preview pipeline is currently advancing. */
    	bool bRuntimeStreamingActive=false;
    	/** Use the fixed requested editor region rather than moving runtime player interests. */
    	bool bFixedPreview=false;
    	/** World-space voxel overrides. Serialized with the actor so authored/runtime edits survive saving the level. */
    	UPROPERTY(SaveGame) TMap<FIntVector,FName> BlockEdits;
    	/** Dirty revisions only; values are read from the persistent overrides when a batch is captured. */
    	UPROPERTY(SaveGame) TMap<FIntVector,int64> PendingVoxelSaveRevisions;
    	/** Monotonic local edit-history revision assigned to dirty voxel records. Save acknowledgement removes only matching revisions; independent of network ordering. */
    	UPROPERTY(SaveGame) int64 WorldSaveRevision=0;
    	/** Stable dirty-cell traversal with a consumed prefix; edits are deduplicated by revision map. */
    	TArray<FIntVector> PendingVoxelSaveOrder;
    	/** Next candidate offset in the dirty-cell save traversal array. */
    	int32 PendingVoxelSaveHead=0;
    	/** Whether dirty traversal has been rebuilt from serialized pending revisions. */
    	bool bSaveOrderInitialized=false;
    	/** Outstanding save-batch acknowledgement identity; invalid means no active request. */
    	FGuid ActiveWorldSaveId;
    	/** Exact cell/revision pairs captured by the active save so later edits remain dirty. */
    	TArray<TPair<FIntVector,int64>> ActiveWorldSaveVersions;
        TArray<TPair<FGuid,int64>> ActiveActorSaveVersions;
    	/** Suppress new dirty-save bookkeeping while explicitly restoring persisted changes. */
    	bool bApplyingSavedWorldChanges=false;
    	/** Reentrancy guard preventing an unbounded recursive save-drain during delegate acknowledgement. */
    	bool bBroadcastingWorldSave=false;
    	/** Assign a new local revision and enqueue an overridden cell for a future save batch. */
    	void MarkVoxelPendingSave(FIntVector WorldVoxel);
    	/** Rebuild dirty-cell traversal order from serialized pending revisions after loading. */
    	void EnsureWorldSaveOrder();
    	/** Capture stable block/fluid overrides for one dirty cell/revision; false means no representable override. */
    	bool MakeVoxelSaveRecord(FIntVector WorldVoxel,int64 Revision,FVWVVoxelSaveRecord& Record) const;
    	/** Return the actor override seed or assigned profile seed identifying procedural save content. */
    	int32 GetEffectiveSaveSeed() const;
    	/** Fluid overrides are independent of blocks; None records explicit displacement and prevents liquid-biome refilling. */
    	UPROPERTY(SaveGame) TMap<FIntVector,FName> FluidEdits;
    	/** Legacy saved per-voxel stable fluid IDs and packed states. Migrated into PackedFluidEdits on snapshot rebuild; retained for loading existing authored/saved data. */
    	UPROPERTY(SaveGame) TMap<FIntVector,FVWVSavedFluidCell> FluidStateEdits;
    	/** Current save representation. Legacy maps above are migrated and released on snapshot rebuild. */
    	UPROPERTY(SaveGame) TArray<FName> SavedFluidNames;
    	/** Current persistent fluid overrides in fixed 16-cubed voxel pages, independent of streaming chunk dimensions. Explicit empty entries suppress procedural refilling. */
    	UPROPERTY(SaveGame) TMap<FIntVector,FVWVFluidEditPage> PackedFluidEdits;
    	/** Runtime-fluid index to stable saved-name palette encoding for packed writes. */
    	TArray<uint32> CachedSavedFluidIds;
    	/** Saved-name palette index to current runtime fluid ID for decoding overrides. */
    	TArray<uint8> CachedSavedToFluid;
    	/** Loaded chunk-local override indices, avoiding full packed-page scans during mesh queries. */
    	TMap<FIntVector,TArray<int32>> LoadedFluidEditIndices;
    	/** Alternating fluid/terrain admission preference when only one worker slot is available. */
    	bool bPreferFluidMeshSlot=true;
    	/** Migrate legacy fluid overrides to packed pages and rebuild stable/runtime palette mappings. */
    	void RebuildFluidEditStorage();
    	/** Write an explicit fluid override, including empty, into packed persistent pages and loaded edit indices. */
    	void StoreFluidEdit(FIntVector P,FVWVFluidVoxelData Value);
    	/** Find a packed override; false means untouched, distinct from an explicit zero/empty value. */
    	bool FindFluidEdit(FIntVector P,uint32& Value) const;
    	/** Resolve a packed saved-name palette value into the current compact runtime fluid cell. */
    	FVWVFluidVoxelData DecodeFluidEdit(uint32 Value) const;
    	/** Visit only persistent fluid overrides intersecting a streaming chunk, independent of packed-page dimensions. */
    	void ForEachFluidEditInChunk(FIntVector C,TFunctionRef<void(int32,uint32)> Visit) const;
    	/** Fluid state-bearing chunks, queued cells, unloaded-boundary waiters, dirty fluid meshes and decoration-refresh chunks respectively. */
    	TSet<FIntVector> FluidStateChunks,FluidQueuedCells,FluidBoundaryWaiting,DirtyFluidChunks,FluidDecorationRefresh;
    	/** Last monotonic fluid-only dispatch seconds per chunk for visual-update coalescing. */
    	TMap<FIntVector,double> FluidMeshDispatchTimes;
    	/** Bounded ordered fluid-cell work queue; membership is deduplicated separately. */
    	TArray<FIntVector> FluidCellQueue;
    	/** Current loaded chunks inside bounded simulation/reaction interest. */
    	TSet<FIntVector> FluidActiveChunks;
    	/** Consumed-prefix cursor in the fluid work queue. */
    	int32 FluidQueueHead=0;
    	/** Per-chunk next voxel index for incremental wake scans. */
    	TMap<FIntVector,int32> FluidWakeCursors;
    	/** Generation-supplied eligible indices used to avoid full wake scans on first load. */
    	TMap<FIntVector,TArray<int32>> ChunkFluidWakeCandidates;
    	/** Chunks requesting another wake pass while a previous pass is still active. */
    	TSet<FIntVector> FluidRescanRequested;
    	/** Last horizontal/vertical simulation radii used to determine active-region reuse. */
    	FIntPoint LastFluidRadius=FIntPoint(-1,-1);
    	/** Last multi-player and primary simulation interest centers; changes rebuild active chunk eligibility. */
    	TArray<FIntVector> LastFluidCenters; FIntVector LastFluidCenter=FIntVector(MAX_int32);
    	/** Accumulated simulation seconds awaiting the configured fixed fluid step. */
    	float FluidStepAccumulator=0;
    	/** Runtime-fluid-indexed flow eligibility and horizontal level-loss settings. */
    	TArray<uint8> CachedFluidFlowEnabled,CachedFluidLevelLoss;
    	/** Immutable native reaction conditions/results resolved from authored definitions. */
    	TArray<FVWVFluidReactionRuntimeRule> CachedFluidReactions;
    	/** Ordered fluid-pair lookup to prioritized runtime reaction rule indices. */
    	TMap<uint16,TArray<int32>> FluidReactionRulesByPair;
    	/** Palette-indexed quick mask skipping fluids without any contact rules. */
    	TArray<uint8> CachedReactiveFluids;
    	/** Reentrancy guard while applying both sides of a chosen fluid reaction. */
    	bool bApplyingFluidReaction=false;
    	/** Check loaded face neighbors for an eligible reactive pair without changing cells. */
    	bool HasFluidReactionContact(FIntVector P,FVWVFluidVoxelData Current) const;
    	/** Select and optionally apply the highest-priority eligible contact rule; bApplied reports an actual change. */
    	bool TryFluidReaction(FIntVector P,FVWVFluidVoxelData Current,bool bCanApply,bool& bApplied);
    	/** Test loaded/desired membership and the bounded simulation region around player interests. */
    	bool IsFluidChunkActive(FIntVector C) const;
    	/** Read loaded block/fluid arrays without procedural generation; false means unknown data. Configured world Z bounds are closed. */
    	bool ReadLoadedFluidCell(FIntVector W,uint8& Block,FVWVFluidVoxelData& Fluid) const;
    	/** Deduplicate/admit an eligible loaded cell for processing, requesting rescans when the queue is full. */
    	void QueueFluidCell(FIntVector W);
    	/** Schedule an incremental active-chunk wake scan without scanning the entire array immediately. */
    	void RequestFluidWake(FIntVector Chunk);
    	/** Process loaded fluid/reaction work within configured step, cell-count and time budgets. */
    	void TickFluidSimulation(float DeltaSeconds);
    	/** Dispatch dirty fluid-only meshes with neighbor grouping, worker fairness and per-chunk update intervals. */
    	void BuildReadyFluidMeshes();
    	/** Persist a changed fluid cell, update loaded arrays, publish save/network revisions and dirty affected surfaces. */
    	void WriteFluidCell(FIntVector W,FVWVFluidVoxelData Cell);
    	/** Dirty the owning chunk and affected fluid halos, optionally requesting decoration refresh. */
    	void MarkFluidMeshesDirty(FIntVector W,bool bRefreshDecorations);
    	/** Invalidate neighboring fluid geometry and wake work waiting for loaded boundary data. */
    	void OnFluidChunkLoaded(FIntVector Chunk);
    	/** Persistent stable block overrides grouped as local indices per streaming chunk. */
    	TMap<FIntVector,TArray<TPair<int32,FName>>> BlockEditsByChunk;
    	/** Record a stable-name source/empty override through current persistent fluid storage. */
    	void RecordFluidEdit(FIntVector WorldVoxel,FName FluidId);
    	/** Accepted final XY generation columns shared by vertical chunks and derived queries. */
    	TMap<FIntPoint,FVWVGeneratedColumnTile> GeneratedColumnTiles;
    	/** Find a resident immutable XY tile/local column index; return null on a cache miss. */
    	const FVWVGeneratedColumnTile* FindGeneratedColumns(FIntPoint P,int32& Index) const;
    	/** Read generated/cached surface elevation at voxel XY without requesting generation. */
    	const int32* FindCachedSurface(FIntPoint P) const;
    	/** Read a cached dominant surface-biome index without requesting generation. */
    	const int32* FindCachedBiome(FIntPoint P) const;
    	/** Read an existing derived regional-lake column; false means not cached. */
    	bool FindCachedLake(FIntPoint P,FVWVLakeColumnInfo& Out) const;
    	/** Derived on-demand terrain/lake surface elevations by voxel XY. */
    	TMap<FIntPoint,int32> HeightCache;
    	/** Resolved local wet/dry shoreline distance estimates by voxel XY; pending estimates are not retained. */
    	TMap<FIntPoint,float> ShoreDistanceCache;
    	/** Estimate local connected-liquid wet/dry distance in voxel XY; pending/no nearby shore uses the large-distance sentinel. */
    	float DistanceToLiquidShore(int32 X,int32 Y);
    	/** Snapshot-owned bounded regional connectivity solver, independent of loaded voxel chunks. */
    	TSharedPtr<VWVWaterGeneration::FConnectedWater,ESPMode::ThreadSafe> ConnectedWater;
    	/** Shared immutable XY terrain/biome tiles reused by vertical generation, water and maps. */
    	TSharedPtr<FVWVWorldDataCache,ESPMode::ThreadSafe> WorldData;
    	/** Local snapshot revision invalidating map textures after regeneration; not a persistent disk-cache key. */
    	int32 WorldMapDataRevision=0;
    	/** Nonblockingly request chunk border terrain/water inputs; true means all required immutable data is ready. */
    	bool PrepareWorldData(FIntVector Chunk);
    	/** Return a connected liquid-biome source, INDEX_NONE for dry, or pending/unresolved sentinel; enqueue misses without blocking. */
    	int32 LiquidSourceAt(int32 X,int32 Y);
    	/** Derived dominant surface-biome indices by voxel XY. */
    	TMap<FIntPoint,int32> BiomeIndexCache;
    	/** Derived optional regional-lake basin/surface results by voxel XY. */
    	TMap<FIntPoint,FVWVLakeColumnInfo> LakeColumnCache;
    	/** Flattened biome-pair terrain transition widths, indexed A * biome count + B. */
    	TArray<float> CachedBiomeTransitionWidths;
    	/** Flattened pair-specific surface-block transition widths in voxels. */
    	TArray<float> CachedBiomeSurfaceBlockBlendWidths;
    	/** Flattened pair-specific minimum region shares before minority surface blocks are eligible. */
    	TArray<float> CachedBiomeMinimumSurfaceBlockShares;
    	/** Flattened pair-specific deterministic surface-block patch sizes in voxel XY. */
    	TArray<int32> CachedBiomeSurfaceBlockPatchSizes;
    	/** Native surface biome programs/palettes/feature rules copied before worker dispatch. */
    	TArray<FVWVBiomeRuntimeData> CachedBiomeRuntime;
    	/** Immutable compiled cave layers shared by generation and previews. */
    	TSharedPtr<const FVWVCaveSnapshot,ESPMode::ThreadSafe> CachedCaves;
    	/** Immutable underground biome, cave, ore, basin and generic feature rules. */
    	TSharedPtr<const FVWVUndergroundSnapshot,ESPMode::ThreadSafe> CachedUnderground;
    	/** Snapshot-local graph-only ocean opening results shared by vertical generation jobs. */
    	TSharedPtr<FVWVOceanOpeningCache,ESPMode::ThreadSafe> CachedOceanOpenings;
    	/** Graph-only 3D connectivity shared by generation jobs and unloaded-neighbor mesh queries. */
    	TSharedPtr<FVWVOceanCaveConnectivity,ESPMode::ThreadSafe> CachedOceanCaveConnectivity;
    	/** Game-thread strong references defining the current runtime block palette. Palette indices are snapshot-local and are not stable save IDs. */
    	UPROPERTY(Transient) TArray<TObjectPtr<UVWVBlockDefinition>> CachedBlockDefinitions;
    	/** Game-thread strong references defining the current compact runtime fluid palette; zero is empty and nonzero indices resolve stable fluid names here. */
    	UPROPERTY(Transient) TArray<TObjectPtr<UVWVFluidDefinition>> CachedFluidDefinitions;
    	/** Game-thread material references for the compiled terrain section layout. Workers use native section indices and never dereference these materials. */
    	UPROPERTY(Transient) TArray<TObjectPtr<UMaterialInterface>> CachedTerrainSectionMaterials;
    	/** Immutable material/collision section-index routing used by meshing workers. */
    	TSharedPtr<const FVWVTerrainSectionLayout,ESPMode::ThreadSafe> CachedTerrainSections;
    	/** Resolve exact material/collision-compatible native section routing and strong material references. */
    	void RebuildTerrainSectionLayout();
    	/** Compiled scalar programs for optional regional lake footprint and local water level. */
    	TArray<FVWVGraphInstruction> CachedLakeRegionProgram,CachedLakeLevelProgram;
    	/** Captured lake graph outputs and voxel-space region/radius/depth/shore/inset/seed parameters for the current snapshot. */
    	int32 CachedLakeRegionOutput=INDEX_NONE,CachedLakeLevelOutput=INDEX_NONE,CachedLakeCellSize=256,CachedLakeMinimumRadius=12,CachedLakeMaximumRadius=48,CachedLakeMaximumDepth=12,CachedLakeShorelineWidth=6,CachedLakeSurfaceInset=2,CachedLakeSeedOffset=1741;
    	/** Captured normalized regional lake candidate frequency. */
    	float CachedLakeFrequency=0.2f;
    	/** Captured global liquid level and minimum source-column depth in voxels. */
    	int32 CachedSeaLevel=0,CachedOceanMinimumDepth=1;
    	/** Current compact fluid palette ID for the optional regional-lake generator. */
    	uint8 CachedLakeFluidIndex=0;
    	/** Stable surface biome whitelist for optional regional lakes; empty permits all eligible biomes. */
    	TArray<FName> CachedLakeAllowedBiomeIds;
    	/** Snapshot flags enabling liquid biomes, optional regional lakes and expensive shoreline context only when required. */
    	bool bCachedOceansEnabled=false,bCachedLakesEnabled=false,bCachedNeedsShoreDistance=false;
    	/** Copy authored configuration to immutable native snapshots and invalidate prior generation/map caches. */
    	void RebuildGenerationSnapshots();
    	/** Validate voxel scale, chunk dimensions and safe allocation/coordinate ranges before generation. */
    	bool ValidateGenerationBounds() const;
    	/** Resolve a stable registered block name to the current palette index; zero represents empty/unavailable. */
    	uint8 FindBlockIndexById(FName BlockId) const;
    	/** Resolve a stable fluid name to the current compact palette; zero represents empty/unavailable. */
    	uint8 FindFluidIndexById(FName FluidId) const;
    	/** Use mathematical floor for signed voxel coordinates divided by a positive chunk dimension. */
    	int32 FloorDiv(int32 Value,int32 Divisor) const;
    	/** Return cached derived terrain/lake elevation; queue missing shared data and return MinVoxelZ until ready. */
    	int32 SurfaceHeight(int32 X,int32 Y);
    	/** Evaluate the optional regional basin/local water level using immutable graph/biome settings. */
    	FVWVLakeColumnInfo CalculateLakeColumn(int32 X,int32 Y,int32 OriginalSurface,const TArray<float>& Scores);
    	/** Resolve persistent, predicted and procedural block state; optional job-local cave sampling avoids repeated work. */
    	uint8 BlockAt(int32 X,int32 Y,int32 Z,FVWVUndergroundSampler* QuerySampler=nullptr);
    	/** Resolve persistent/generated fluid. bKnownAir avoids a repeated solid query when the caller already proved air. */
    	FVWVFluidVoxelData FluidAt(int32 X,int32 Y,int32 Z,bool bKnownAir=false);
    	/** Snapshot a chunk/halo and dispatch native meshing; fluid-only work preserves unrelated terrain mesh/collision. */
    	void BuildChunk(FIntVector ChunkCoordinate,bool bFluidOnly=false);
    	/** Publish coherent terrain/fluid sections and decoration batches on the game thread with component reuse and safe fresh collision cooking. */
    	void CommitChunkMesh(FIntVector ChunkCoordinate,TArray<FVWVChunkMeshSection>&& Sections,TArray<FVWVChunkMeshSection>&& FluidSections,TArray<FVWVChunkDecorationBatch>&& Decorations={},bool bFluidOnly=false,bool bUpdateDecorations=true);
    	/** Create or replace a temporary block-placement preview until the chunk mesh incorporates the edit. */
    	void CreateEditPreview(const FIntVector& WorldVoxel, FName BlockId);
    	/** Remove temporary block previews belonging to a newly committed chunk. */
    	void ClearEditPreviewsForChunk(const FIntVector& ChunkCoordinate);
    	/** Refresh prioritized desired/retained 3D regions from player interests and settings; bForce bypasses stationary-region reuse. */
    	void UpdateRuntimeStream(bool bForce=false);
    	/** Admit prioritized native data jobs within worker/count/preparation budgets. */
    	void DispatchChunkDataTasks();
    	/** Dispatch terrain meshes whose chunk/neighbor inputs are ready within worker/streaming budgets. */
    	void BuildReadyMeshes();
    	/** Apply accepted results within time/count/collision limits; preserve deferred work and reject stale/dirty results. */
    	void CommitReadyMeshes();
    	/** Accept a current-epoch worker data result and stage it for game-thread integration. */
    	void OnChunkDataReady(FVWVChunkGenerationResult&& Result);
    	/** Integrate completed native arrays within per-tick count/time budgets. */
    	void IntegrateReadyChunkData();
    	/** Install accepted voxel/column arrays, wake candidates and mesh invalidations on the game thread. */
    	void ApplyChunkDataResult(FVWVChunkGenerationResult&& Result);
    	/** Queue a desired chunk without duplicating resident or in-flight data work. */
    	void EnqueueChunk(FIntVector Coordinate);
    };
    
    ```
