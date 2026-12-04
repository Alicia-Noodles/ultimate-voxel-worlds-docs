// Copyright 2026 ParallelBeamStudio. All Rights Reserved.
#pragma once
#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "GameFramework/SaveGame.h"
#include "VWVFeatureActorPersistence.generated.h"

/** Optional adapter for bed/chest/custom actor state; no dependency on any gameplay plugin. */
UINTERFACE(BlueprintType)
class ULTIMATEVOXELWORLDSRUNTIME_API UVWVFeatureActorPersistence : public UInterface {GENERATED_BODY()};
class ULTIMATEVOXELWORLDSRUNTIME_API IVWVFeatureActorPersistence
{
    GENERATED_BODY()
public:
    /** Return a game-owned SaveGame object holding contents/ownership/etc. Null means no custom state. */
    UFUNCTION(BlueprintNativeEvent,BlueprintCallable,Category="Voxel Feature|Saving") USaveGame* CaptureFeatureState();
    virtual USaveGame* CaptureFeatureState_Implementation();
    /** Restore the captured object after spawn; called on the authority only. */
    UFUNCTION(BlueprintNativeEvent,BlueprintCallable,Category="Voxel Feature|Saving") void RestoreFeatureState(USaveGame* State);
    virtual void RestoreFeatureState_Implementation(USaveGame* State);
};
