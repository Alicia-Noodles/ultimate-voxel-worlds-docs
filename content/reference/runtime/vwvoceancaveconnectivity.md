# VWVOceanCaveConnectivity

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVOceanCaveConnectivity.h`

[Download exact header](../headers/runtime/VWVOceanCaveConnectivity.h)

Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.

## Native helpers

This header exposes native helpers rather than reflected Blueprint members. The full declaration below is authoritative.

## Header declarations

The complete source includes native helpers and implementation details. Private declarations are not supported public API.

??? info "Expand source header"

    ```cpp
    // Copyright 2026 ParallelBeamStudio. All Rights Reserved.
    #pragma once
    #include "CoreMinimal.h"
    #include "HAL/CriticalSection.h"
    #include "HAL/Event.h"
    
    /** Snapshot-local 3D ocean connectivity. Fixed native tiles are independent of streaming chunk size/order.
     * Only graph-defined air below sea level participates. Unknown/budget-limited components are never called dry. */
    class ULTIMATEVOXELWORLDSRUNTIME_API FVWVOceanCaveConnectivity
    {
    public:
     static constexpr int32 Side=16;
     static constexpr int32 Volume=Side*Side*Side;
     /** Native procedural air and direct ocean seed. Known=false defers publication for pending shared fields. */
     struct FCell {bool Air=false;uint8 Ocean=0;bool Known=true;};
     using FSampler=TFunctionRef<FCell(FIntVector)>;
     /** Immutable resolved fluid IDs for one fixed tile; solids/proven dry cells contain zero. */
     struct FRegion
     {
      FIntVector Key;TArray<uint8> Fluids;
      /** Empty for a completed region; partial read snapshots mark each proven cell. */
      TBitArray<> Known;
      int32 Index(FIntVector P)const{const auto L=P-Key*Side;return (L.Z*Side+L.Y)*Side+L.X;}
      uint8 At(FIntVector P)const{return Fluids[Index(P)];}
      bool IsKnown(FIntVector P)const{return Known.IsEmpty()||Known[Index(P)];}
     };
     /** Scheduling hints only; none of these states assigns fluid to an unproven cell. */
     struct FProgress {bool Advanced=false,WaitingForFields=false,BudgetLimited=false;};
     /** Fluid priority is deterministic snapshot palette order when two ocean types reach the same cave. */
     FVWVOceanCaveConnectivity(TArray<uint8> OceanFluids,int32 RetainedTiles,int32 SearchBudget);
     ~FVWVOceanCaveConnectivity();
     /** Mathematical floor addressing, including negative XYZ. */
     static FIntVector KeyAt(FIntVector P);
     /** Worker-only topology/portal resolution. Null means pending/unresolved; never invent a dry boundary. */
     TSharedPtr<const FRegion,ESPMode::ThreadSafe> Resolve(FIntVector Key,FSampler Sample,FProgress* Progress=nullptr);
     /** Read completed native data without sampling or waiting, for unloaded-neighbor mesh queries. */
     TSharedPtr<const FRegion,ESPMode::ThreadSafe> Find(FIntVector Key);
     /** Copy already proven cells under one lock, avoiding a mutex lookup for every pending voxel. Never samples or waits. */
     TSharedPtr<const FRegion,ESPMode::ThreadSafe> ReadKnown(FIntVector Key);
     /** Query already proven component connectivity without allocating a full resolved tile. */
     bool FindFluid(FIntVector P,uint8& Fluid);
    private:
     struct FPortal {FIntVector Key;uint16 Local=0;};
     struct FComponent {TArray<uint8> Sources;TArray<FPortal> Portals;TMap<uint8,bool> Answers;};
     struct FTile {FIntVector Key;TArray<uint16> Labels;TArray<FComponent> Components;};
     struct FEntry {FEntry();~FEntry();FEvent* Done;bool Building=true,Unresolved=false;uint64 Used=0;TSharedPtr<FTile,ESPMode::ThreadSafe> Tile;TSharedPtr<const FRegion,ESPMode::ThreadSafe> Result;};
     struct FNode {FIntVector Key;uint16 Component=0;bool operator==(const FNode& O)const{return Key==O.Key&&Component==O.Component;}friend uint32 GetTypeHash(const FNode& N){return HashCombine(GetTypeHash(N.Key),N.Component);}};
     struct FSearchKey {FNode Root;uint8 Fluid=0;bool operator==(const FSearchKey& O)const{return Root==O.Root&&Fluid==O.Fluid;}friend uint32 GetTypeHash(const FSearchKey& K){return HashCombine(GetTypeHash(K.Root),K.Fluid);}};
     /** Resumable frontier stores stable topology identities, not pinned voxel tiles. */
     struct FSearch {FCriticalSection Mutex;TArray<FNode> Queue;TSet<FNode> Seen;int32 Head=0,Portal=0;};
     TSharedPtr<FTile,ESPMode::ThreadSafe> GetTile(FIntVector Key,FSampler Sample);
     bool Connected(TSharedPtr<FTile,ESPMode::ThreadSafe> Root,uint16 Component,uint8 Fluid,FSampler Sample,bool& Wet,bool& Limited,FProgress* Progress);
     void Trim();
     FCriticalSection Mutex;uint64 Clock=0;
     int32 Capacity,Budget;TArray<uint8> Fluids;
     TMap<FIntVector,TSharedPtr<FEntry,ESPMode::ThreadSafe>> Entries;
     /** At most Capacity pending searches; each frontier is bounded by Budget. */
     TMap<FSearchKey,TSharedPtr<FSearch,ESPMode::ThreadSafe>> Searches;
    };
    ```
