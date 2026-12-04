// Copyright 2026 ParallelBeamStudio. All Rights Reserved.
#pragma once
#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "VWVPlayerEditPolicy.generated.h"
class APawn;
class AVWVWorldActor;

/** Optional game-specific permission providers on a player or its components.
 * Every provider must allow an edit. Core voxel code knows no inventory system. */
UINTERFACE(BlueprintType)
class ULTIMATEVOXELWORLDSRUNTIME_API UVWVPlayerEditPolicy : public UInterface { GENERATED_BODY() };
class ULTIMATEVOXELWORLDSRUNTIME_API IVWVPlayerEditPolicy
{
    GENERATED_BODY()
public:
    /** Game-specific permission hook on the player or its components. Every provider must allow the edit. NewId is a stable block/fluid name (bFluid selects the kind); reject with false and set Reason. Core validation/application remain in the voxel plugin. */
    UFUNCTION(BlueprintNativeEvent,BlueprintCallable,Category="Voxel|Permissions")
    bool AllowPlayerVoxelEdit(AVWVWorldActor* World,APawn* Player,FIntVector Cell,FName NewId,bool bFluid,FString& Reason) const;
};
