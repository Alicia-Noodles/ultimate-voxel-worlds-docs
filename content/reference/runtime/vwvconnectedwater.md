# VWVConnectedWater

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVConnectedWater.h`

[Download exact header](../headers/runtime/VWVConnectedWater.h)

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
    
    namespace VWVWaterGeneration
    {
    	struct FColumn
    	{
    		/** Terrain surface elevation in voxel Z for one connectivity input column. */
    		int32 Surface=0;
    		/** Index of a graph-selected liquid biome, or INDEX_NONE for land. */
    		int32 LiquidBiome=INDEX_NONE;
    	};
    
    	/** Connectivity of exact below-sea-level components and their cross-tile portals.
    	 * No distance cutoff is interpreted as dry terrain. Unknown regions remain pending.
    	 */
    	class ULTIMATEVOXELWORLDSRUNTIME_API FConnectedWater : public TSharedFromThis<FConnectedWater,ESPMode::ThreadSafe>
    	{
    	public:
    		/** Nonblocking source-query sentinel while connectivity is still being computed. */
    		static constexpr int32 Pending=-2;
    		/** Source-query sentinel when bounded search cannot prove wet/dry connectivity. */
    		static constexpr int32 Unresolved=-3;
    		/** 32-column tile side, matching the immutable terrain cache. */
    		static constexpr int32 TileSize=32;
    		/** Worker-safe callback filling row-major terrain elevations and source-biome indices. */
    		using FTileSampler=TFunction<void(FIntPoint,TArray<FColumn>&)>;
    		/** Initialize sea level, source minimum depth and optional connected liquid-region extension. */
    		FConnectedWater(int32 InSeaLevel,int32 InMinimumDepth,bool bInExtend=true);
    		/** Explicit blocking evaluator for tests and manual profile previews only. */
    		int32 Resolve(int32 X,int32 Y,TFunctionRef<FColumn(int32,int32)> Sample);
    		/** Install a worker-safe native terrain/source callback before asynchronous requests begin. */
    		void SetTileSampler(FTileSampler InSampler);
    		/** Supply a representative source when eligible source biomes share one fluid, enabling shared wet answers. */
    		void SetUniformFluidSource(int32 Source) { UniformSource=Source; }
    		/** Nonblocking cached source query: INDEX_NONE is proven dry; false means pending/unresolved. bRequestMissing=false prevents enqueueing. */
    		bool TryResolve(int32 X,int32 Y,int32& OutSource,bool bRequestMissing=true);
    		/** Nonblockingly check complete connectivity and enqueue missing work; safety-limited unresolved data is not ready/dry. */
    		bool IsReady(FIntPoint Key);
    		/** Deduplicate/enqueue one 32x32 topology tile within bounded native background work; no voxel chunks are loaded. */
    		void Request(FIntPoint Key);
    		/** Cancel queued searches so active steps stop publishing results for the old snapshot. */
    		void Cancel();
    		/** Return searches unable to prove connectivity within the safety bound. */
    		int32 GetUnresolvedRegionCount() const;
    	private:
    		/** One cross-tile wet-component connection: neighbor tile offset and local border-cell index. */
    		struct FPortal { FIntPoint TileOffset; int32 Local=0; };
    		/** Connected below-sea tile component with a source seed index and neighboring portals. */
    		struct FComponent { int32 Seed=INDEX_NONE;TArray<FPortal> Portals; };
    		/** Immutable topology plus synchronized cached source answers/direct sources and LRU sequence. */
    		struct FTile { TArray<int32> Labels,Sources,DirectSources;TArray<FComponent> Components;uint64 Used=0; };
    		/** Shared producer entry, completion event and native topology storage for one tile. */
    		struct FEntry { FEntry();~FEntry();FEvent* Done;bool Building=false;TSharedPtr<FTile,ESPMode::ThreadSafe> Data; };
    		struct FNode
    		{
    			/** Search-node identity: signed topology tile and local wet component. */
    			FIntPoint Key;int32 Component=0;
    			bool operator==(const FNode& O)const{return Key==O.Key&&Component==O.Component;}
    			/** Hash the complete native identity/cache key consistently with its equality operator. */
    			friend uint32 GetTypeHash(const FNode& N){return HashCombine(GetTypeHash(N.Key),GetTypeHash(N.Component));}
    		};
    		struct FSearch
    		{
    			/** Root tile/key pinned by a bounded resumable connectivity search. */
    			FIntPoint Key;TSharedPtr<FTile,ESPMode::ThreadSafe> Root;
    			/** Component range/cursor plus breadth-first frontier and visited set retained across search steps. */
    			int32 Component=0,EndComponent=MAX_int32,Head=0;TArray<FNode> Queue;TSet<FNode> Seen;
    		};
    		/** Share one native tile-label/portal producer; may wait on workers and must not be used as a nonblocking game-thread query. */
    		TSharedPtr<FTile,ESPMode::ThreadSafe> GetTile(FIntPoint Key,TFunctionRef<void(FIntPoint,TArray<FColumn>&)> Sample);
    		/** Advance a search by at most Budget component expansions, retaining incomplete state. */
    		bool Step(FSearch& Search,TFunctionRef<void(FIntPoint,TArray<FColumn>&)> Sample,int32 Budget);
    		/** Admit queued search steps up to the bounded background concurrency. */
    		/** Admit queued search steps and execute one resumable bounded native search respectively. */
    	void Pump();void Run(TSharedPtr<FSearch,ESPMode::ThreadSafe> Search);
    		/** Voxel liquid level, minimum source depth, optional representative fluid source, extension and snapshot cancellation policy. */
    		int32 SeaLevel,MinimumDepth,UniformSource=INDEX_NONE;bool Extend=true,Canceled=false;
    		/** Serialize topology/publication/queue bookkeeping; heavy sampling runs outside the lock. */
    		mutable FCriticalSection Mutex;
    		/** Native terrain/source producer bound before asynchronous solver use. */
    		FTileSampler Sampler;
    		/** Shared tile producers and retained topology/source results. */
    		TMap<FIntPoint,TSharedPtr<FEntry,ESPMode::ThreadSafe>> Tiles;
    		/** Resumable pending searches and tile-level request deduplication. */
    		TArray<TSharedPtr<FSearch,ESPMode::ThreadSafe>> Jobs;TSet<FIntPoint> Requested;
    		/** Active step count, safety-limited searches and topology LRU sequence. */
    		int32 Active=0,UnresolvedRegions=0;uint64 Clock=0;
    	};
    }
    ```
