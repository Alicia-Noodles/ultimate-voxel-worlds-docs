// Copyright 2026 ParallelBeamStudio. All Rights Reserved.
#pragma once
#include "Kismet/BlueprintFunctionLibrary.h"
#include "VWVShareDemoBuilder.generated.h"

/** Authors a Blueprint-only flying pawn for the portable voxel demonstration. */
UCLASS()
class ULTIMATEVOXELWORLDSEDITOR_API UVWVShareDemoBuilder : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	/** Create /Game/VWVShareDemo/BP_VoxelDemoPawn. 1/2/3 place water/lava/grass; left click removes solids or fluids. Refuses to overwrite an existing asset. Uses the supplied registered IDs and a configurable Blueprint EditReach variable. */
	UFUNCTION(BlueprintCallable,Category="Voxel World|Examples")
	static bool CreateDemoPawn(FName WaterId,FName LavaId,FName GrassId);
	/** Relink staged plugin content using a Saved-folder JSON manifest containing remaps/assets/missing_packages. Only saves UltimateVoxelWorlds packages; source assets are never deleted or overwritten. Intended for backed-up release preparation in a fresh editor process. */
	UFUNCTION(BlueprintCallable,Category="Voxel World|Examples")
	static FString RelinkReleaseContent(const FString& ManifestFile);
};
