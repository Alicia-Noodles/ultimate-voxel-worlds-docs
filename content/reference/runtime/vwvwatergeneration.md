# VWVWaterGeneration

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVWaterGeneration.h`

[Download exact header](../headers/runtime/VWVWaterGeneration.h)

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
    #include "VWVWorldGraph.h"
    struct FVWVBiomeRuntimeData;
    namespace VWVWaterGeneration { class FConnectedWater; }
    
    struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVLakeRegionSample
    {
    	/** Whether voxel XY lies inside the selected deterministic lake footprint. */
    	bool bInside=false;
    	/** Selected lake center in voxel XY and its signed regional planning-cell coordinates. */
    	int32 CenterX=0,CenterY=0,CellX=0,CellY=0;
    	/** Normalized basin radius, footprint/carve mask and approximate voxel distance to the basin edge. */
    	float NormalizedDistance=1.0f,Mask=0.0f,DistanceToEdge=0.0f;
    };
    
    struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVLakeColumnInfo
    {
    	/** True when this optional lake column has a surface above its carved floor. */
    	bool bActive=false;
    	/** Deterministic footprint/edge result shared by lake carving and filling. */
    	FVWVLakeRegionSample Region;
    	/** Regional lake surface in voxel Z, or INDEX_NONE without a chosen level. */
    	int32 WaterSurface=INDEX_NONE;
    	/** Final basin floor elevation after carving, in voxel Z. */
    	int32 CarvedSurface=0;
    };
    
    /** Deterministic, column-local static water rules shared by chunk generation and queries. */
    namespace UVWVWaterGeneration
    {
    	using FWaterColumnCache=TMap<FIntPoint,bool>;
    	/** Bounded, local estimate in voxel XY. No loaded chunks, flood fill or fluid simulation required. */
    	ULTIMATEVOXELWORLDSRUNTIME_API float FindShoreDistance(int32 X,int32 Y,int32 SearchRadius,TFunctionRef<bool(int32,int32)> IsWetAt);
    	/** Uses graph-selected liquid biomes and final terrain, ignoring borders between two wet regions. */
    	ULTIMATEVOXELWORLDSRUNTIME_API float EstimateLiquidBiomeShoreDistance(
    		const TArray<FVWVBiomeRuntimeData>& Biomes,int32 X,int32 Y,int32 Seed,bool bEnabled,int32 SeaLevel,int32 MinimumDepth,
    		TFunctionRef<int32(int32,int32)> TerrainSurfaceAt,FWaterColumnCache* Cache=nullptr,VWVWaterGeneration::FConnectedWater* Connectivity=nullptr);
    	/** Evaluate a water scalar program with terrain/sea context; uses the legacy threshold fallback without a compiled output. */
    	ULTIMATEVOXELWORLDSRUNTIME_API float EvaluateRegionMask(const TArray<FVWVGraphInstruction>& Program,int32 OutputIndex,
    		int32 X,int32 Y,int32 Seed,float ContinentalnessThreshold,float BoundaryNoiseScale=0.0f,float BoundaryNoiseStrength=0.0f,
    		float TerrainHeight=0.0f,float SeaLevel=0.0f);
    	/** Test enabled mask permission and minimum terrain-to-sea depth; does not flood caves or solve connectivity. */
    	ULTIMATEVOXELWORLDSRUNTIME_API bool IsOceanColumn(bool bEnabled,int32 SurfaceHeight,int32 SeaLevel,int32 MinimumWaterDepth,float RegionMask);
    	/** Test Z above terrain, at/below sea and within world bounds for an allowed ocean column. */
    	ULTIMATEVOXELWORLDSRUNTIME_API bool IsOceanVoxel(bool bEnabled,int32 WorldZ,int32 SurfaceHeight,int32 SeaLevel,int32 MinVoxelZ,int32 MaxVoxelZ,int32 MinimumWaterDepth,float RegionMask);
    	/** Legacy scalar-mask gradient estimate retained for native callers; current terrain uses connected liquid-biome wet/dry sampling. */
    	ULTIMATEVOXELWORLDSRUNTIME_API float EstimateDistanceToShore(const TArray<FVWVGraphInstruction>& Program,int32 OutputIndex,int32 X,int32 Y,int32 Seed,float ContinentalnessThreshold,float BoundaryNoiseScale=0.0f,float BoundaryNoiseStrength=0.0f,float TerrainHeight=0.0f,float SeaLevel=0.0f);
    	/** Evaluate a deterministic regional lake center, footprint, edge distance and shoreline mask at voxel XY. */
    	ULTIMATEVOXELWORLDSRUNTIME_API FVWVLakeRegionSample FindLakeRegion(const TArray<FVWVGraphInstruction>& RegionProgram,int32 RegionOutput,
    		int32 X,int32 Y,int32 Seed,int32 CellSize,float Frequency,int32 MinimumRadius,int32 MaximumRadius,int32 SeedOffset,int32 ShorelineWidth,
    		float BoundaryNoiseScale=0.0f,float BoundaryNoiseStrength=0.0f,float TerrainHeight=0.0f,float SeaLevel=0.0f);
    	/** Compute basin floor from original terrain, chosen level, maximum depth and regional shoreline mask. */
    	ULTIMATEVOXELWORLDSRUNTIME_API int32 GetLakeBedHeight(int32 OriginalSurface,int32 LakeSurface,int32 MaximumDepth,const FVWVLakeRegionSample& Sample);
    }
    ```
