# VWVUndergroundWater

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVUndergroundWater.h`

[Download exact header](../headers/runtime/VWVUndergroundWater.h)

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
    
    /** Immutable regional static basin result; no UObject, mesh or simulation state. */
    struct FVWVUndergroundWaterRegion
    {
    	/** World-voxel origin and XYZ dimensions of the immutable bounded basin array. */
    	FIntVector Origin=FIntVector::ZeroValue,Size=FIntVector::ZeroValue;
    	/** Basin voxel water level and dense local palette IDs; zero cells are not filled. */
    	int32 Level=0;TArray<uint8> Cells;
    	/** Return the fluid palette ID at world voxel P; zero outside this immutable bounded basin. */
    	uint8 At(FIntVector P) const {const auto L=P-Origin;return L.X<0||L.Y<0||L.Z<0||L.X>=Size.X||L.Y>=Size.Y||L.Z>=Size.Z?0:Cells[(L.Z*Size.Y+L.Y)*Size.X+L.X];}
    };
    
    /** Shared bounded native cache, with one producer per region and worker-only waits. */
    class ULTIMATEVOXELWORLDSRUNTIME_API FVWVUndergroundWaterCache
    {
    public:
    	/** Maximum recently used completed native basin regions retained by a snapshot. */
    	static constexpr int32 MaxRetainedRegions=64;
    	/** Read completed region data without building/waiting; null means absent/in-flight. */
    	TSharedPtr<const FVWVUndergroundWaterRegion,ESPMode::ThreadSafe> Find(FIntVector Key);
    	/** Share one producer and build/wait on a worker; not a nonblocking game-thread preview API. */
    	TSharedPtr<const FVWVUndergroundWaterRegion,ESPMode::ThreadSafe> Get(FIntVector Key,TFunction<TSharedPtr<const FVWVUndergroundWaterRegion,ESPMode::ThreadSafe>()> Build);
    private:
    	struct FEntry;
    	/** Protect shared producer/publication state and advance LRU usage. */
    	FCriticalSection Mutex;uint64 Clock=0;
    	/** One producer/completion record per deterministic 3D basin key. */
    	TMap<FIntVector,TSharedPtr<FEntry,ESPMode::ThreadSafe>> Entries;
    };
    ```
