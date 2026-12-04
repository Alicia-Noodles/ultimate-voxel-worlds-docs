// Copyright 2026 ParallelBeamStudio. All Rights Reserved.
#pragma once
#include "Kismet/BlueprintFunctionLibrary.h"
#include "VWVPlaygroundExampleBuilder.generated.h"
class UVWVBlockDefinition;
class UVWVFluidDefinition;

/** Editor authoring utility. Creates editable Blueprint pawn/UI assets; no runtime UI or pawn subclass. */
UCLASS()
class ULTIMATEVOXELWORLDSEDITOR_API UVWVPlaygroundExampleBuilder : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()
public:
    /** Create a flying Blueprint pawn, CommonUserWidget palette and GameMode inside Samples/Playground. Refuses to overwrite existing examples. Blocks supplied here must be registered by the demo world; fluids must match its palette. */
    UFUNCTION(BlueprintCallable,Category="Voxel World|Examples")
    static bool CreatePlaygroundExample(const TArray<UVWVBlockDefinition*>& Blocks,const TArray<UVWVFluidDefinition*>& Fluids);

    /** Refresh the bundled playground widget's title and button sizing without replacing its Blueprint input/selection graphs. Edits only Samples/Playground/WBP_VWVPlayground. */
    UFUNCTION(BlueprintCallable,Category="Voxel World|Examples")
    static bool RefreshPlaygroundPresentation();
};
