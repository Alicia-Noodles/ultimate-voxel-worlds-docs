# VWVTerrainEditMeshCache

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVTerrainEditMeshCache.h`

[Download exact header](../headers/runtime/VWVTerrainEditMeshCache.h)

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
    
    /** Immutable native geometry. No per-plane components, materials or UObjects. */
    struct FVWVTerrainMeshPlane
    {
     /** Padded sample indices read by this greedy face plane for exact change detection. */
     TArray<int32> Indices;
     /** Immutable plane geometry grouped by the original material/collision section layout. */
     TArray<FVWVChunkMeshSection> Sections;
     /** Accounted native allocated storage retained by the plane/cache. */
     uint64 Bytes=0;
    };
    struct FVWVTerrainEditMeshCache
    {
     /** Chunk dimensions whose face planes this snapshot describes. */
     FIntVector Size=FIntVector::ZeroValue;
     /** Centimeters per voxel used to build cached vertex positions. */
     float VoxelSize=0;
     /** Number of material/collision sections in this cache compatibility signature. */
     int32 SectionCount=0;
     /** Exact padded solid blocks and palette-indexed greedy merge eligibility. */
     TArray<uint8> Blocks,Mergeable;
     /** Per-column biome/debug tint signature used to invalidate incompatible cached geometry. */
     TArray<FColor> Colors;
     /** Block/orientation-to-section signature, preserving exact material/collision routing. */
     TArray<int32> SectionMap;
     /** Immutable greedy face planes shared across compatible accepted edit results. */
     TArray<TSharedPtr<const FVWVTerrainMeshPlane,ESPMode::ThreadSafe>> Planes;
     /** Accounted native allocated storage retained by the plane/cache. */
     uint64 Bytes=0;
    };
    
    /** Game-thread LRU; worker jobs pin immutable entries until they finish. */
    class FVWVTerrainEditMeshStore
    {
     /** One retained immutable snapshot and its latest LRU access sequence. */
     struct FEntry {TSharedPtr<const FVWVTerrainEditMeshCache,ESPMode::ThreadSafe> Data;uint64 Used=0;};
     /** Retained chunk snapshots keyed by signed 3D coordinates. */
     TMap<FIntVector,FEntry> Entries;
     /** LRU sequence and accounted retained native bytes. */
     uint64 Clock=0,Bytes=0;
    public:
     /** Look up and touch an immutable terrain-plane entry in the game-thread LRU. */
     TSharedPtr<const FVWVTerrainEditMeshCache,ESPMode::ThreadSafe> Find(FIntVector P)
     {if(auto* E=Entries.Find(P)){E->Used=++Clock;return E->Data;}return {};}
     /** Release one retained entry and subtract accounted bytes; active workers can still pin immutable data. */
     void Remove(FIntVector P){if(auto* E=Entries.Find(P)){Bytes-=E->Data->Bytes;Entries.Remove(P);}}
     /** Publish an accepted terrain-plane entry within the byte budget, evicting LRU entries; oversized entries are not retained. */
     void Put(FIntVector P,TSharedPtr<const FVWVTerrainEditMeshCache,ESPMode::ThreadSafe> Data,uint64 Budget)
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
     /** Compare exact padded blocks (including changed neighbors), rebuild only
      * affected face planes, then retain the original material section/draw layout. */
     ULTIMATEVOXELWORLDSRUNTIME_API TSharedPtr<const FVWVTerrainEditMeshCache,ESPMode::ThreadSafe> BuildCachedGreedySolid(
      FIntVector Size,const TArray<uint8>& Padded,float VoxelSize,const TArray<FColor>& Colors,const TArray<uint8>& Mergeable,
      TArray<FVWVChunkMeshSection>& Sections,TConstArrayView<int32> SectionMap,
      TSharedPtr<const FVWVTerrainEditMeshCache,ESPMode::ThreadSafe> Previous,int32& Built,int32& Reused);
    }
    ```
