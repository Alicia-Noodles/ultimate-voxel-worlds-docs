// Copyright 2026 ParallelBeamStudio. All Rights Reserved.
#pragma once

#include "CoreMinimal.h"
#include "Factories/Factory.h"
#include "VWVWorldGraph.h"
#include "VWVWorldGraphFactory.generated.h"

UENUM(BlueprintType)
enum class EVWVSampleTerrainPreset : uint8
{
	DefaultHills,
	FlatWorld,
	RollingHills,
	MountainWorld,
	WarpedTerrain,
	BiomeRegions
};

UCLASS()
class ULTIMATEVOXELWORLDSEDITOR_API UVWVCaveGraphFactory : public UFactory
{
	GENERATED_BODY()
/** Configure cave-domain asset creation through the existing voxel graph editor. */
public:
	UVWVCaveGraphFactory();
	/** Create a new graph asset and editable/compiled starter nodes using this factory configuration; existing assets are not replaced. */
	virtual UObject* FactoryCreateNew(UClass* Class,UObject* InParent,FName Name,EObjectFlags Flags,UObject* Context,FFeedbackContext* Warn) override;
};

UCLASS()
class ULTIMATEVOXELWORLDSEDITOR_API UVWVWorldGraphFactory : public UFactory
{
	GENERATED_BODY()
/** Configure cave-domain asset creation through the existing voxel graph editor. */
public:
	UPROPERTY(EditAnywhere, Category="Sample", meta=(ToolTip="Chooses the starter terrain graph structure created by this factory.")) EVWVSampleTerrainPreset SamplePreset = EVWVSampleTerrainPreset::DefaultHills;
	UPROPERTY(EditAnywhere,Category="Sample",meta=(ToolTip="BiomeRegions preset: first biome is the fallback; additional biomes are nested noise-masked branches.")) TArray<TObjectPtr<class UVWVBiomeDefinition>> SampleBiomes;
	/** Choose the starter-graph preset by enum index for subsequent factory creation. Out-of-range indices are clamped to the available preset range; does not alter existing graph assets. */
	UFUNCTION(BlueprintCallable, Category="Sample") void SetSamplePresetIndex(int32 PresetIndex);
	/** Adds the sample biome branches to an existing editable graph, preserving its height network. */
	UFUNCTION(BlueprintCallable,Category="Sample") bool AddBiomeBranches(class UVWVWorldGraph* Asset);
	/** Setup tooling can supply compiled-shaped instructions, then create real editable nodes and validate them. */
	UFUNCTION(BlueprintCallable,Category="Sample") bool CompileAuthoredInstructions(class UVWVWorldGraph* Asset,const TArray<FVWVGraphInstruction>& Instructions,const TArray<UVWVBiomeDefinition*>& Biomes);
	UVWVWorldGraphFactory();
	/** Create a new graph asset and editable/compiled starter nodes using this factory configuration; existing assets are not replaced. */
	virtual UObject* FactoryCreateNew(UClass* Class,UObject* InParent,FName Name,EObjectFlags Flags,UObject* Context,FFeedbackContext* Warn) override;
};
