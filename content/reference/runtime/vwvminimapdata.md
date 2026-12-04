# VWVMinimapData

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVMinimapData.h`

[Download exact header](../headers/runtime/VWVMinimapData.h)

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
    #include "VWVWorldDataCache.h"
    #include "VWVConnectedWater.h"
    
    /** UObject-free palette snapshot and bounded raster cache for client-local surface-map views. */
    struct FVWVMapPalette
    {
     /** Parallel biome-indexed land preview and source-fluid colors copied on the game thread. */
     TArray<FLinearColor> Biomes,Liquids;
     /** Whether generated liquid regions participate, global fluid level and maximum voxel Z in the captured snapshot. */
     bool Water=false;int32 SeaLevel=0,MaxZ=0;
     /** Color for unavailable terrain or unresolved water; never silently substitutes dry land. */
     FLinearColor Unknown=FLinearColor(.025f,.035f,.05f,1);
     /** Linear terrain-elevation tint strength relative to sea level, clamped by the rasterizer. */
     float HeightShading=.002f;
    };
    struct FVWVMapRasterTile
    {
     /** Row-major 32x32 colors, resolution status, raster/request retry deadlines in monotonic seconds and LRU sequence respectively. */
     TArray<FColor> Pixels;bool Ready=false;double RetryAt=0,RequestAt=0;uint64 Used=0;
    };
    struct FVWVMapRasterCache
    {
     /** Bounded raster cache indexed by signed 32x32 terrain tile coordinate. */
     TMap<FIntPoint,FVWVMapRasterTile> Tiles;
     /** LRU sequence plus cumulative raster-attempt and request-group diagnostics. */
     uint64 Clock=0;int32 Built=0,Requests=0;
     /** Previous composed view used to suppress identical texture uploads. */
     TArray<FColor> LastPixels;
     /** Cancellation token read by native workers after component/source invalidation. */
     TAtomic<bool> Cancelled{false};
     /** Evict least-recently-used color tiles to satisfy the retained tile count; terrain caches remain separate. */
     ULTIMATEVOXELWORLDSRUNTIME_API void Trim(int32 MaxTiles);
    };
    namespace VWVMinimap
    {
     /** Return the signed voxel XY sampled at a view pixel center. +X north points up and +Y east points right; Scale is voxels per pixel. */
     ULTIMATEVOXELWORLDSRUNTIME_API FIntPoint PixelVoxel(FIntPoint Center,int32 Resolution,int32 Scale,int32 X,int32 Y);
     /** Convert voxel XY to north-up normalized coordinates; values outside 0..1 are off-map. */
     ULTIMATEVOXELWORLDSRUNTIME_API FVector2D NormalizedPosition(FVector2D Voxel,FIntPoint Center,int32 Resolution,int32 Scale);
     /** Color one immutable terrain tile using cache-only water answers; false indicates pending pixels and no generation is requested. */
     ULTIMATEVOXELWORLDSRUNTIME_API bool RasterTile(FIntPoint Key,const FVWVWorldDataCache::FTile& Terrain,const FVWVMapPalette& Palette,
      TSharedPtr<VWVWaterGeneration::FConnectedWater,ESPMode::ThreadSafe> Water,TArray<FColor>& Out);
     /** Return center-prioritized view tile keys within the configured central tile-window limit. */
     ULTIMATEVOXELWORLDSRUNTIME_API TArray<FIntPoint> ViewTiles(FIntPoint Center,int32 Resolution,int32 Scale,int32 MaxTiles=1024);
    }
    ```
