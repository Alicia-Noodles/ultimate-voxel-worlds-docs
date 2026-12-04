# VWVFluidEditMeshCache

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVFluidEditMeshCache.h`

[Download exact header](../headers/runtime/VWVFluidEditMeshCache.h)

Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.

## Native helpers

This header exposes native helpers rather than reflected Blueprint members. The full declaration below is authoritative.

## Header declarations

The complete source includes native helpers and implementation details. Private declarations are not supported public API.

??? info "Expand source header"

    ```cpp
    // Copyright 2026 ParallelBeamStudio. All Rights Reserved.
    #pragma once
    #include "VWVWorldActor.h"
    #include "VWVChunkMesher.h"
    struct FVWVFluidMeshBand
    {
     /** Immutable geometry grouped into the original fluid material sections for one vertical band. */
     TArray<FVWVChunkMeshSection> Sections;
     /** Exposed face/quad totals for this immutable fluid band. */
     VWVChunkMesher::FFluidMeshStats Stats;
     /** Accounted native allocated storage for the immutable band/cache. */
     uint64 Bytes=0;
    };
    struct FVWVFluidEditMeshCache
    {
     /** Chunk voxel dimensions and exact meshing/configuration signature used to validate reuse. */
     FIntVector Size=FIntVector::ZeroValue;float VoxelSize=0;int32 BandHeight=0,SectionCount=0;
     /** Padded solid snapshot and runtime-fluid-indexed greedy merge policy. */
     TArray<uint8> Blocks,Mergeable;TArray<FVWVFluidVoxelData> Fluids;TArray<FColor> Colors;
     /** Immutable vertical bands; unchanged entries remain shared across accepted edit results. */
     TArray<TSharedPtr<const FVWVFluidMeshBand,ESPMode::ThreadSafe>> Bands;
     /** Accounted native allocated storage for the immutable band/cache. */
     uint64 Bytes=0;
    };
    /** Game-thread LRU; worker jobs pin immutable entries until they finish. */
    class FVWVFluidEditMeshStore
    {
     /** One retained immutable cache pointer and its latest LRU sequence. */
     struct FEntry {TSharedPtr<const FVWVFluidEditMeshCache,ESPMode::ThreadSafe> Data;uint64 Used=0;};
     /** Retained chunk snapshots keyed by signed 3D coordinates. */
     TMap<FIntVector,FEntry> Entries;
     /** LRU access sequence and accounted retained bytes. */
     uint64 Clock=0,Bytes=0;
    public:
     /** Look up and touch an immutable fluid-band entry in the game-thread LRU. */
     TSharedPtr<const FVWVFluidEditMeshCache,ESPMode::ThreadSafe> Find(FIntVector P)
     {if(auto* E=Entries.Find(P)){E->Used=++Clock;return E->Data;}return {};}
     /** Release one retained entry and subtract accounted bytes; active workers can still pin immutable data. */
     void Remove(FIntVector P){if(auto* E=Entries.Find(P)){Bytes-=E->Data->Bytes;Entries.Remove(P);}}
     /** Publish an accepted fluid-band entry within the byte budget, evicting LRU entries; oversized entries are not retained. */
     void Put(FIntVector P,TSharedPtr<const FVWVFluidEditMeshCache,ESPMode::ThreadSafe> Data,uint64 Budget)
     {
      Remove(P);if(!Data||Data->Bytes>Budget)return;
      while(!Entries.IsEmpty()&&Bytes+Data->Bytes>Budget)
      {FIntVector Oldest=Entries.CreateConstIterator().Key();uint64 Age=MAX_uint64;for(const auto& E:Entries)if(E.Value.Used<Age){Age=E.Value.Used;Oldest=E.Key;}Remove(Oldest);}
      Bytes+=Data->Bytes;Entries.Add(P,{MoveTemp(Data),++Clock});
     }
     /** Return retained native bytes, excluding GPU/physics allocations and extra worker-pinned snapshots. */
     uint64 GetBytes() const {return Bytes;}
    };
    
    namespace VWVChunkMesher
    {
     /** Diff padded block/fluid snapshots, rebuild affected vertical bands, reuse unchanged bands and assemble original fluid sections; report built/reused counts. */
     ULTIMATEVOXELWORLDSRUNTIME_API TSharedPtr<const FVWVFluidEditMeshCache,ESPMode::ThreadSafe> BuildCachedFluidMesh(
     FIntVector Size,const TArray<uint8>& Blocks,const TArray<FVWVFluidVoxelData>& Fluids,float VoxelSize,const TArray<FColor>& Colors,const TArray<uint8>& Mergeable,
     TArray<FVWVChunkMeshSection>& Sections,int32 BandHeight,TSharedPtr<const FVWVFluidEditMeshCache,ESPMode::ThreadSafe> Previous,FFluidMeshStats& Stats,int32& Built,int32& Reused);
    }
    ```
