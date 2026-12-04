// Copyright 2026 ParallelBeamStudio. All Rights Reserved.
#pragma once
#include "GameFramework/SaveGame.h"
#include "VWVWorldSaveTypes.h"
#include "VWVWorldChangesSaveGame.generated.h"
/** Optional standard SaveGame container for sparse voxel and generated actor changes. */
UCLASS(BlueprintType)
class ULTIMATEVOXELWORLDSRUNTIME_API UVWVWorldChangesSaveGame : public USaveGame
{
    GENERATED_BODY()
public:
    /** Complete sparse voxel/fluid overrides and actor records for this world identity and seed. */
    UPROPERTY(BlueprintReadWrite,SaveGame,Category="World") FVWVWorldSaveBatch Data;
};
