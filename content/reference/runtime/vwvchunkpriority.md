# VWVChunkPriority

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVChunkPriority.h`

[Download exact header](../headers/runtime/VWVChunkPriority.h)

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
    
    /** Scheduling preference only; never changes generated voxel content or the loaded region. */
    namespace VWVChunkPriority
    {
    	/** Compute distance/view-direction scheduling priority without changing requested regions or generated voxels. */
    	inline double Score(const FVector& ChunkOffset, const FVector& WorldOffset,
    		const FVector& ViewForward, const float Strength)
    	{
    		const double DistanceSquared = ChunkOffset.SizeSquared();
    		if (Strength <= 0.0f || DistanceSquared == 0.0) return DistanceSquared;
    		const double ForwardAlignment = FMath::Max(0.0, FVector::DotProduct(WorldOffset.GetSafeNormal(), ViewForward.GetSafeNormal()));
    		// Even the strongest bias retains a distance penalty: a remote forward chunk
    		// cannot indefinitely outrank chunks immediately surrounding the player.
    		return DistanceSquared * (1.0 - 0.75 * FMath::Clamp(Strength, 0.0f, 1.0f) * ForwardAlignment);
    	}
    }
    ```
