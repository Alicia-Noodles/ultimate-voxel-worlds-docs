# VWVChunkCoordinates

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVChunkCoordinates.h`

[Download exact header](../headers/runtime/VWVChunkCoordinates.h)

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
    
    /** Integer coordinate helpers shared by chunk loading, editing, and tests. */
    namespace VWVChunkCoordinates
    {
    	/** The mesh snapshot includes a one-cell border; all voxel arrays use int32 indices. */
    	inline bool CanAllocateChunk(const FIntVector& Dimensions)
    	{
    		int64 Count = 1;
    		for (const int32 Axis : { Dimensions.X, Dimensions.Y, Dimensions.Z })
    		{
    			if (Axis <= 0) return false;
    			const int64 PaddedAxis = int64(Axis) + 2;
    			if (PaddedAxis > MAX_int32 / Count) return false;
    			Count *= PaddedAxis;
    		}
    		return true;
    	}
    
    	/** Compute mathematical floor division for a signed coordinate and positive divisor, including negative chunks. */
    	inline int32 FloorDiv(int32 Value, int32 Divisor)
    	{
    		check(Divisor > 0);
    		const int32 Quotient = Value / Divisor;
    		const int32 Remainder = Value % Divisor;
    	return Quotient - (Remainder < 0 ? 1 : 0);
    	}
    
    	/** Convert signed world voxels to chunk/local coordinates for positive dimensions; false indicates invalid dimensions. */
    	inline bool ToChunkAndLocal(const FIntVector& Voxel, const FIntVector& Dimensions,
    		FIntVector& OutChunk, FIntVector& OutLocal)
    	{
    		if (Dimensions.X <= 0 || Dimensions.Y <= 0 || Dimensions.Z <= 0) return false;
    		OutChunk = FIntVector(FloorDiv(Voxel.X, Dimensions.X), FloorDiv(Voxel.Y, Dimensions.Y), FloorDiv(Voxel.Z, Dimensions.Z));
    		OutLocal = FIntVector(Voxel.X - OutChunk.X * Dimensions.X, Voxel.Y - OutChunk.Y * Dimensions.Y, Voxel.Z - OutChunk.Z * Dimensions.Z);
    		return true;
    	}
    }
    ```
