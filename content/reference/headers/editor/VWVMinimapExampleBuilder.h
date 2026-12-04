// Copyright 2026 ParallelBeamStudio. All Rights Reserved.
#pragma once
#include "Kismet/BlueprintFunctionLibrary.h"
#include "VWVMinimapExampleBuilder.generated.h"
/** Editor authoring only. Creates a Blueprint UI asset and never replaces an existing widget. */
UCLASS()
class ULTIMATEVOXELWORLDSEDITOR_API UVWVMinimapExampleBuilder : public UBlueprintFunctionLibrary
{
 GENERATED_BODY()
public:
 /** Create and save the CommonUserWidget Blueprint sample at /UltimateVoxelWorlds/Samples/Minimap/WBP_VWVMinimap. Existing assets are loaded rather than overwritten. Returns false when authoring, compilation or saving fails. */
 UFUNCTION(BlueprintCallable,Category="Voxel World|Examples") static bool CreateMinimapExample();
};
