# VWVSurfaceSpawnSearch

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVSurfaceSpawnSearch.h`

[Download exact header](../headers/runtime/VWVSurfaceSpawnSearch.h)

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
    
    namespace VWVSurfaceSpawn
    {
    /** Deterministic bounded-search ordering; every signed XY grid offset occurs once. */
    inline FIntPoint Offset(int32 Index)
    {
     if(Index<=0)return FIntPoint::ZeroValue;
     const int32 R=FMath::CeilToInt((FMath::Sqrt(double(Index)+1.)-1.)*.5);
     const int64 Inner=int64(2*R-1)*(2*R-1);const int32 K=int32(int64(Index)-Inner),Side=2*R;
     if(K<Side)return {-R+K,-R};
     if(K<2*Side)return {R,-R+K-Side};
     if(K<3*Side)return {R-(K-2*Side),R};
     return {-R,R-(K-3*Side)};
    }
    }
    ```
