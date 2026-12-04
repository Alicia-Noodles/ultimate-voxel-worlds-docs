# VWVFeatureCandidateCache

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVFeatureCandidateCache.h`

[Download exact header](../headers/runtime/VWVFeatureCandidateCache.h)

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
    
    struct FVWVCaveFeaturePlan;
    struct FVWVFeatureCandidateKey
    {
    	/** Deterministic 3D candidate planning cell and snapshot-local biome/feature indices forming the cache key. */
    	FIntVector Cell;int32 Biome=0,Feature=0;
    	bool operator==(const FVWVFeatureCandidateKey& B) const {return Cell==B.Cell&&Biome==B.Biome&&Feature==B.Feature;}
    	/** Hash the complete native identity/cache key consistently with its equality operator. */
    	friend uint32 GetTypeHash(const FVWVFeatureCandidateKey& K){return HashCombineFast(GetTypeHash(K.Cell),HashCombineFast(GetTypeHash(K.Biome),GetTypeHash(K.Feature)));}
    };
    
    /** Snapshot-owned deterministic candidate memoization. Never waits for another worker.
     * Concurrent cold misses may compute twice; publication is atomic. Includes rejected
     * candidates, but never caches chunk-dependent overlap resolution or player edits. */
    class ULTIMATEVOXELWORLDSRUNTIME_API FVWVFeatureCandidateCache
    {
    public:
    	/** Return an immutable accepted/rejected candidate for this snapshot key; null is a cold miss and never waits. */
    	TSharedPtr<const FVWVCaveFeaturePlan,ESPMode::ThreadSafe> Find(const FVWVFeatureCandidateKey& Key);
    	/** Publish a deterministic candidate within cache bounds; never cache player edits or chunk-dependent overlap resolution. */
    	void Store(const FVWVFeatureCandidateKey& Key,TSharedPtr<const FVWVCaveFeaturePlan,ESPMode::ThreadSafe> Plan);
    private:
    	/** Protect publication and eviction only; candidate generation never runs under the cache lock. */
    	FCriticalSection Mutex;
    	/** Immutable accepted/rejected candidate plans keyed within one generation snapshot. */
    	TMap<FVWVFeatureCandidateKey,TSharedPtr<const FVWVCaveFeaturePlan,ESPMode::ThreadSafe>> Entries;
    	/** Bounded eviction traversal, consumed prefix cursor and accounted retained native bytes. */
    	TArray<FVWVFeatureCandidateKey> Order;int32 Head=0;uint64 Bytes=0;
    };
    ```
