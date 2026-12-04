# VWVChunkWorkScheduler

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVChunkWorkScheduler.h`

[Download exact header](../headers/runtime/VWVChunkWorkScheduler.h)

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
    class AVWVWorldActor;
    
    namespace VWVChunkWorkScheduler
    {
     struct FWorkerLimits
     {
      int32 Total;
      int32 MeshSlots;
      int32 BackgroundData;
     };
    
     inline FWorkerLimits AdaptiveLimits(int32 PhysicalCores,int32 LogicalThreads,int32 PoolThreads)
     {
      const int32 Logical=FMath::Max(1,LogicalThreads);
      const int32 Reserve=FMath::Max(1,Logical/4);
      const int32 HardwareBudget=FMath::Min(FMath::Max(1,PhysicalCores),FMath::Max(1,Logical-Reserve));
      const int32 Total=FMath::Clamp(FMath::Min(HardwareBudget,PoolThreads),1,32);
      const int32 MeshSlots=FMath::DivideAndRoundUp(Total,4);
      const int32 BackgroundData=FMath::Max(1,((Total-MeshSlots)*2)/3);
      return {Total,MeshSlots,BackgroundData};
     }
    
     /** Preview and manually configured worlds retain their authored caps. */
     ULTIMATEVOXELWORLDSRUNTIME_API FWorkerLimits GetWorkerLimits(const AVWVWorldActor& Actor,bool bAllowAdaptive);
    
     /** Compute data admission while reserving worker capacity for waiting meshes; existing jobs are not cancelled. */
     inline int32 DataLimit(int32 Total,int32 MeshSlots,bool Responsive,bool MeshesWaiting,int32 PendingLimit)
     {
      Total=FMath::Clamp(Total,1,32);
      const int32 Ordinary=FMath::Max(1,Total-FMath::Min(FMath::Max(1,MeshSlots),Total-1));
      return Responsive&&MeshesWaiting?FMath::Min(Ordinary,FMath::Max(1,PendingLimit)):Ordinary;
     }
    }
    ```
