# VWVWorldGraphFactory

**Module:** `UltimateVoxelWorldsEditor` · **Header:** `VWVWorldGraphFactory.h`

[Download exact header](../headers/editor/VWVWorldGraphFactory.h)

Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.

## EVWVSampleTerrainPreset { #evwvsampleterrainpreset }

`ENUM` · source line 9

No source description is supplied. Consult the declaration and implementation before use.

```cpp
enum class EVWVSampleTerrainPreset : uint8
{
	DefaultHills,
	FlatWorld,
	RollingHills,
	MountainWorld,
	WarpedTerrain,
	BiomeRegions
};
```

??? info "Unreal metadata"

    ```cpp
    UENUM(BlueprintType)
    ```

## UVWVCaveGraphFactory { #uvwvcavegraphfactory }

`CLASS` · source line 20

No source description is supplied. Consult the declaration and implementation before use.

```cpp
class ULTIMATEVOXELWORLDSEDITOR_API UVWVCaveGraphFactory : public UFactory;
```

??? info "Unreal metadata"

    ```cpp
    UCLASS()
    ```

## UVWVWorldGraphFactory { #uvwvworldgraphfactory }

`CLASS` · source line 31

No source description is supplied. Consult the declaration and implementation before use.

```cpp
class ULTIMATEVOXELWORLDSEDITOR_API UVWVWorldGraphFactory : public UFactory;
```

??? info "Unreal metadata"

    ```cpp
    UCLASS()
    ```

## UVWVWorldGraphFactory::SamplePreset { #uvwvworldgraphfactory-samplepreset }

`PROPERTY` · source line 37

Chooses the starter terrain graph structure created by this factory.

```cpp
EVWVSampleTerrainPreset SamplePreset = EVWVSampleTerrainPreset::DefaultHills;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, Category="Sample", meta=(ToolTip="Chooses the starter terrain graph structure created by this factory."))
    ```

## UVWVWorldGraphFactory::SampleBiomes { #uvwvworldgraphfactory-samplebiomes }

`PROPERTY` · source line 38

BiomeRegions preset: first biome is the fallback; additional biomes are nested noise-masked branches.

```cpp
TArray<TObjectPtr<class UVWVBiomeDefinition>> SampleBiomes;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,Category="Sample",meta=(ToolTip="BiomeRegions preset: first biome is the fallback; additional biomes are nested noise-masked branches."))
    ```

## UVWVWorldGraphFactory::SetSamplePresetIndex { #uvwvworldgraphfactory-setsamplepresetindex }

`FUNCTION` · source line 40

Choose the starter-graph preset by enum index for subsequent factory creation. Out-of-range indices are clamped to the available preset range; does not alter existing graph assets.

```cpp
void SetSamplePresetIndex(int32 PresetIndex);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable, Category="Sample")
    ```

## UVWVWorldGraphFactory::AddBiomeBranches { #uvwvworldgraphfactory-addbiomebranches }

`FUNCTION` · source line 42

Adds the sample biome branches to an existing editable graph, preserving its height network.

```cpp
bool AddBiomeBranches(class UVWVWorldGraph* Asset);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="Sample")
    ```

## UVWVWorldGraphFactory::CompileAuthoredInstructions { #uvwvworldgraphfactory-compileauthoredinstructions }

`FUNCTION` · source line 44

Setup tooling can supply compiled-shaped instructions, then create real editable nodes and validate them.

```cpp
bool CompileAuthoredInstructions(class UVWVWorldGraph* Asset,const TArray<FVWVGraphInstruction>& Instructions,const TArray<UVWVBiomeDefinition*>& Biomes);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="Sample")
    ```

## Header declarations

The complete source includes native helpers and implementation details. Private declarations are not supported public API.

??? info "Expand source header"

    ```cpp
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
    ```
