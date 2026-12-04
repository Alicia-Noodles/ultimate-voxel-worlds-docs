# VWVUndergroundFieldCache

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVUndergroundFieldCache.h`

[Download exact header](../headers/runtime/VWVUndergroundFieldCache.h)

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
    
    struct FVWVUndergroundSample
    {
    	/** Continuous signed cave field and snapshot-local underground biome; large positive/no-biome are defaults. */
    	float Field=MAX_flt;int32 Biome=INDEX_NONE;
    };
    
    /** Lazy 8-cubed native sample pages. Never evaluates under a lock or waits on a
     * producer. Surface context is checked per column; no UObject/edit data is cached. */
    class ULTIMATEVOXELWORLDSRUNTIME_API FVWVUndergroundFieldCache
    {
    public:
    	/** Voxel side of each exact sample page; page addressing uses signed floor division. */
    	static constexpr int32 Side=8;
    	struct FPage
    	{
    		/** Read a published page-local sample; false means not computed yet. */
    		bool Read(int32 Index,float Surface,FName Biome,FVWVUndergroundSample& Out);
    		/** Publish a deterministic exact underground sample under native synchronization. */
    		void Store(int32 Index,float Surface,FName Biome,FVWVUndergroundSample Value);
    	private:
    		/** Protect page sample/context publication without evaluating cave graphs under the lock. */
    		FCriticalSection Mutex;
    		/** Exact field/biome results for each local XYZ sample. */
    		FVWVUndergroundSample Values[Side*Side*Side];
    		/** Surface elevation/biome context per XY column, used to invalidate stale column samples. */
    		float Surfaces[Side*Side]={};FName Biomes[Side*Side];
    		/** Published context bits per XY column and sample readiness per XYZ voxel. */
    		bool ContextValid[Side*Side]={},Valid[Side*Side*Side]={};
    	};
    	/** Initialize snapshot-owned sample pages with a retained native memory budget. */
    	explicit FVWVUndergroundFieldCache(int32 MemoryMB);
    	/** Find/create a page by signed page key and share its lifetime with the worker. Callers floor-divide voxel coordinates by Side. */
    	TSharedPtr<FPage,ESPMode::ThreadSafe> Get(FIntVector Key);
    	/** Return accounted retained native page bytes under the cache lock. */
    	uint64 ResidentBytes() const;
    private:
    	/** Protect retained page lookup, accounting and eviction. */
    	mutable FCriticalSection Mutex;
    	/** Snapshot-owned exact pages, shared/pinned by active sampling jobs. */
    	TMap<FIntVector,TSharedPtr<FPage,ESPMode::ThreadSafe>> Pages;
    	/** Bounded page eviction order/cursor and retained storage budget in bytes. */
    	TArray<FIntVector> Order;int32 Head=0;uint64 Budget=0;
    };
    ```
