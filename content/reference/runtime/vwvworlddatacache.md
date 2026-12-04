# VWVWorldDataCache

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVWorldDataCache.h`

[Download exact header](../headers/runtime/VWVWorldDataCache.h)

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
    
    /** Native, immutable generation data shared by terrain, water, previews and future maps.
     * One instance represents one settings/seed snapshot. No voxel meshes or UObjects.
     */
    class ULTIMATEVOXELWORLDSRUNTIME_API FVWVWorldDataCache : public TSharedFromThis<FVWVWorldDataCache,ESPMode::ThreadSafe>
    {
    public:
    	/** Side length in voxel columns of one immutable XY terrain tile; shared with connectivity/map addressing. */
    	static constexpr int32 TileSize=32;
    	/** One column: Height is voxel Z, Biome is snapshot-local dominant index, Scores are graph selection weights. */
    	struct FColumn { int32 Height=0, Biome=INDEX_NONE; TArray<float> Scores; };
    	/** Row-major TileSize-squared columns; Bytes accounts native column storage and nested score arrays. */
    	struct FTile { TArray<FColumn> Columns; SIZE_T Bytes() const; };
    	/** Entry/queued/active counts and accounted bytes, produced tiles, cache reads and producer waits respectively. */
    	struct FStats { int32 Tiles=0,Queued=0,Active=0; uint64 Bytes=0,Builds=0,Hits=0,Waits=0; };
    	/** Worker-only producer callback filling all row-major columns for one signed tile key. */
    	using FSampler=TFunction<void(FIntPoint,TArray<FColumn>&)>;
    	/** Initialize native XY tiles with a shared producer per tile and bounded retained storage. */
    	FVWVWorldDataCache(FSampler InSampler,int32 MemoryMB=128);
    	/** Release native entries/completion events after outstanding shared readers finish. */
    	~FVWVWorldDataCache();
    	/** Worker-only blocking read; all callers share one producer per tile. */
    	TSharedPtr<const FTile,ESPMode::ThreadSafe> GetTile(FIntPoint Key);
    	/** Read/touch an already completed immutable tile without enqueueing or waiting. */
    	TSharedPtr<const FTile,ESPMode::ThreadSafe> FindTile(FIntPoint Key);
    	/** Never evaluates terrain or waits on the caller's thread. */
    	bool TryGetColumn(int32 X,int32 Y,FColumn& Out);
    	/** Check readiness without blocking and enqueue missing data. */
    	bool IsReady(FIntPoint Key);
    	/** Deduplicate/enqueue a tile within queue/concurrency bounds; false means cancellation or queue full. */
    	bool Request(FIntPoint Key);
    	/** Cancel queued work; active producers finish without publishing to the cancelled snapshot. */
    	void Cancel();
    	/** Return synchronized entry, queue, job, byte and hit/build/wait diagnostics. */
    	FStats GetStats() const;
    	/** Convert signed voxel coordinate into a 32-voxel tile using mathematical floor. */
    	static int32 TileCoordinate(int32 V) { return V/TileSize-(V%TileSize<0?1:0); }
    	/** Return the signed 32x32 tile containing voxel XY. */
    	static FIntPoint KeyAt(int32 X,int32 Y) { return {TileCoordinate(X),TileCoordinate(Y)}; }
    private:
    	struct FEntry
    	{
    		/** Acquire a pooled completion event for one producer and worker-only waiters. */
    		FEntry();~FEntry();
    		/** Pooled completion event and single-producer in-flight flag for this terrain tile. */
    		FEvent* Done=nullptr;bool Building=false;
    		/** Last LRU sequence and published immutable data pointer for this shared entry. */
    		uint64 Used=0;TSharedPtr<const FTile,ESPMode::ThreadSafe> Data;
    	};
    	/** Admit queued tile jobs up to bounded native background concurrency. */
    	void Pump();void Trim(FIntPoint Keep);
    	/** Immutable native producer callback captured with this generation snapshot. */
    	FSampler Sampler;
    	/** Protect entry/publication/LRU/queue counters; never evaluate terrain while holding it. */
    	mutable FCriticalSection Mutex;
    	/** Snapshot-local shared producers and completed tiles keyed by signed XY tile coordinates. */
    	TMap<FIntPoint,TSharedPtr<FEntry,ESPMode::ThreadSafe>> Entries;
    	/** Ordered admission queue plus deduplication membership. */
    	TArray<FIntPoint> Queue;TSet<FIntPoint> Queued;
    	/** Retained-byte budget/current bytes, LRU sequence and cumulative producer/read/wait diagnostics. */
    	uint64 Budget=0,ResidentBytes=0,Clock=0,Builds=0,Hits=0,Waits=0;
    	/** Admitted background tile tasks and permanent cancellation state for this snapshot. */
    	int32 Active=0;bool Canceled=false;
    };
    ```
