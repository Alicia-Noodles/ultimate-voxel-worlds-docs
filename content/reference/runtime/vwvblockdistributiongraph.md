# VWVBlockDistributionGraph

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVBlockDistributionGraph.h`

[Download exact header](../headers/runtime/VWVBlockDistributionGraph.h)

Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.

## EVWVOreShape { #evwvoreshape }

`ENUM` · source line 10

No source description is supplied. Consult the declaration and implementation before use.

```cpp
enum class EVWVOreShape : uint8 { Vein, Cluster };
```

??? info "Unreal metadata"

    ```cpp
    UENUM(BlueprintType)
    ```

## EVWVOreExposure { #evwvoreexposure }

`ENUM` · source line 12

No source description is supplied. Consult the declaration and implementation before use.

```cpp
enum class EVWVOreExposure : uint8 { Any, Exposed, Buried };
```

??? info "Unreal metadata"

    ```cpp
    UENUM(BlueprintType)
    ```

## FVWVOreRule { #fvwvorerule }

`STRUCT` · source line 16

Replacement layer in the existing block distribution system. Negative field values are deposits.

```cpp
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVOreRule;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT(BlueprintType)
    ```

## FVWVOreRule::Block { #fvwvorerule-block }

`PROPERTY` · source line 21

Block definition selected or placed by this rule/shape entry. The runtime converts it to the current world palette.

```cpp
TObjectPtr<UVWVBlockDefinition> Block=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Ore")
    ```

## FVWVOreRule::HostBlocks { #fvwvorerule-hostblocks }

`PROPERTY` · source line 23

Existing block definitions this ore rule may replace. Empty allows eligible non-air hosts under the rule's policy.

```cpp
TArray<TObjectPtr<UVWVBlockDefinition>> HostBlocks;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Ore")
    ```

## FVWVOreRule::ElevationRange { #fvwvorerule-elevationrange }

`PROPERTY` · source line 25

Inclusive eligible world voxel-Z interval, relative to the voxel world's coordinate system.

```cpp
FVector2D ElevationRange=FVector2D(-512,0);
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Ore")
    ```

## FVWVOreRule::DepthRange { #fvwvorerule-depthrange }

`PROPERTY` · source line 27

Inclusive eligible depth interval measured in voxels below the local terrain surface.

```cpp
FVector2D DepthRange=FVector2D(8,1000000);
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Ore")
    ```

## FVWVOreRule::AllowedSurfaceBiomes { #fvwvorerule-allowedsurfacebiomes }

`PROPERTY` · source line 29

Surface biome IDs in which this rule is allowed. Empty does not impose a surface-biome whitelist.

```cpp
TArray<FName> AllowedSurfaceBiomes;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Ore")
    ```

## FVWVOreRule::AllowedUndergroundBiomes { #fvwvorerule-allowedundergroundbiomes }

`PROPERTY` · source line 31

Underground biome IDs in which this ore rule is allowed; empty does not impose that whitelist.

```cpp
TArray<FName> AllowedUndergroundBiomes;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Ore")
    ```

## FVWVOreRule::Exposure { #fvwvorerule-exposure }

`PROPERTY` · source line 33

Restrict ore replacement to exposed, buried or unrestricted host cells according to the selected policy.

```cpp
EVWVOreExposure Exposure=EVWVOreExposure::Any;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Ore")
    ```

## FVWVOreRule::Shape { #fvwvorerule-shape }

`PROPERTY` · source line 35

Parameters of the bounded procedural cave/ore shape used by this graph operation, with distances in voxels.

```cpp
EVWVOreShape Shape=EVWVOreShape::Vein;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Ore")
    ```

## FVWVOreRule::Settings { #fvwvorerule-settings }

`PROPERTY` · source line 37

Bounded procedural shape parameters for this ore rule; lengths are measured in voxels.

```cpp
FVWVGraphShapeSettings Settings;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Ore")
    ```

## FVWVOreRule::SeedOffset { #fvwvorerule-seedoffset }

`PROPERTY` · source line 39

Additional seed salt for this feature. Change it to vary this feature without changing the whole world's seed.

```cpp
int32 SeedOffset=71;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Ore")
    ```

## FVWVOreRule::FieldGraph { #fvwvorerule-fieldgraph }

`PROPERTY` · source line 40

Optional signed deposit field. Values <= 0 replace eligible host blocks. Uses actual XYZ and resolved cave context.

```cpp
TObjectPtr<UVWVWorldGraph> FieldGraph=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Ore",meta=(ToolTip="Optional signed deposit field. Values <= 0 replace eligible host blocks. Uses actual XYZ and resolved cave context."))
    ```

## FVWVOreRule::MaskGraph { #fvwvorerule-maskgraph }

`PROPERTY` · source line 41

Optional positive placement mask, multiplied by Probability.

```cpp
TObjectPtr<UVWVWorldGraph> MaskGraph=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Ore",meta=(ToolTip="Optional positive placement mask, multiplied by Probability."))
    ```

## FVWVOreRule::Probability { #fvwvorerule-probability }

`PROPERTY` · source line 43

Probability from zero to one applied to an otherwise eligible ore replacement candidate/mask.

```cpp
float Probability=1;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Ore",meta=(ClampMin="0",ClampMax="1"))
    ```

## FVWVBlockDistributionEntry { #fvwvblockdistributionentry }

`STRUCT` · source line 60

No source description is supplied. Consult the declaration and implementation before use.

```cpp
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVBlockDistributionEntry;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT(BlueprintType)
    ```

## FVWVBlockDistributionEntry::Block { #fvwvblockdistributionentry-block }

`PROPERTY` · source line 64

Block definition that can be selected by this distribution.

```cpp
TObjectPtr<UVWVBlockDefinition> Block=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Distribution", meta=(ToolTip="Block definition that can be selected by this distribution."))
    ```

## FVWVBlockDistributionEntry::WeightGraph { #fvwvblockdistributionentry-weightgraph }

`PROPERTY` · source line 65

Optional compiled terrain graph whose scalar height output is treated as this block's local weight. Negative values are treated as zero.

```cpp
TObjectPtr<UVWVWorldGraph> WeightGraph=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Distribution", meta=(ToolTip="Optional compiled terrain graph whose scalar height output is treated as this block's local weight. Negative values are treated as zero."))
    ```

## FVWVBlockDistributionEntry::DefaultWeight { #fvwvblockdistributionentry-defaultweight }

`PROPERTY` · source line 66

Weight used when no compiled Weight Graph is assigned.

```cpp
float DefaultWeight=1.0f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Distribution", meta=(ClampMin="0", ToolTip="Weight used when no compiled Weight Graph is assigned."))
    ```

## FVWVBlockDistributionEntry::MinimumHeight { #fvwvblockdistributionentry-minimumheight }

`PROPERTY` · source line 67

Lowest voxel elevation where this block can appear. Uses world-actor local voxel Z; set very low for no lower limit.

```cpp
float MinimumHeight=-1000000.0f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Height Range", meta=(ToolTip="Lowest voxel elevation where this block can appear. Uses world-actor local voxel Z; set very low for no lower limit."))
    ```

## FVWVBlockDistributionEntry::MaximumHeight { #fvwvblockdistributionentry-maximumheight }

`PROPERTY` · source line 68

Highest voxel elevation where this block can appear. Uses world-actor local voxel Z; set very high for no upper limit.

```cpp
float MaximumHeight=1000000.0f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Height Range", meta=(ToolTip="Highest voxel elevation where this block can appear. Uses world-actor local voxel Z; set very high for no upper limit."))
    ```

## FVWVBlockDistributionEntry::HeightTransition { #fvwvblockdistributionentry-heighttransition }

`PROPERTY` · source line 69

Soft transition width around the height limits. Larger values fade this block's weight gradually instead of switching at a hard elevation.

```cpp
float HeightTransition=0.0f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Height Range", meta=(ClampMin="0", ToolTip="Soft transition width around the height limits. Larger values fade this block's weight gradually instead of switching at a hard elevation."))
    ```

## FVWVBlockDistributionEntry::HeightRandomness { #fvwvblockdistributionentry-heightrandomness }

`PROPERTY` · source line 70

Deterministically jitters the height limits by up to this many voxels across X/Y, creating irregular snowlines and other natural transitions.

```cpp
float HeightRandomness=0.0f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Height Range", meta=(ClampMin="0", ToolTip="Deterministically jitters the height limits by up to this many voxels across X/Y, creating irregular snowlines and other natural transitions."))
    ```

## FVWVBlockDistributionRuntimeEntry { #fvwvblockdistributionruntimeentry }

`STRUCT` · source line 73

No source description is supplied. Consult the declaration and implementation before use.

```cpp
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVBlockDistributionRuntimeEntry;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT()
    ```

## UVWVBlockDistributionGraph { #uvwvblockdistributiongraph }

`CLASS` · source line 90

Chooses among block definitions using optional scalar terrain graphs as local weights.

```cpp
class ULTIMATEVOXELWORLDSRUNTIME_API UVWVBlockDistributionGraph : public UPrimaryDataAsset;
```

??? info "Unreal metadata"

    ```cpp
    UCLASS(BlueprintType)
    ```

## UVWVBlockDistributionGraph::BaseBlock { #uvwvblockdistributiongraph-baseblock }

`PROPERTY` · source line 95

Always-available base block that fades into height-limited entries. Assign the biome's usual surface block here to soften its transition to snow, rock, or other elevation layers.

```cpp
TObjectPtr<UVWVBlockDefinition> BaseBlock=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Distribution", meta=(ToolTip="Always-available base block that fades into height-limited entries. Assign the biome's usual surface block here to soften its transition to snow, rock, or other elevation layers."))
    ```

## UVWVBlockDistributionGraph::BaseWeight { #uvwvblockdistributiongraph-baseweight }

`PROPERTY` · source line 96

Baseline weight for Base Block. Height-limited entries compete against this weight during their transition bands.

```cpp
float BaseWeight=1.0f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Distribution", meta=(ClampMin="0", ToolTip="Baseline weight for Base Block. Height-limited entries compete against this weight during their transition bands."))
    ```

## UVWVBlockDistributionGraph::BaseMinimumHeight { #uvwvblockdistributiongraph-baseminimumheight }

`PROPERTY` · source line 97

Lowest voxel elevation where the base block can appear.

```cpp
float BaseMinimumHeight=-1000000.0f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Base Block Height", meta=(ToolTip="Lowest voxel elevation where the base block can appear."))
    ```

## UVWVBlockDistributionGraph::BaseMaximumHeight { #uvwvblockdistributiongraph-basemaximumheight }

`PROPERTY` · source line 98

Highest voxel elevation where the base block can appear. Limit this to let high-elevation entries fully take over.

```cpp
float BaseMaximumHeight=1000000.0f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Base Block Height", meta=(ToolTip="Highest voxel elevation where the base block can appear. Limit this to let high-elevation entries fully take over."))
    ```

## UVWVBlockDistributionGraph::BaseHeightTransition { #uvwvblockdistributiongraph-baseheighttransition }

`PROPERTY` · source line 99

Soft transition width around the base block's height limits.

```cpp
float BaseHeightTransition=0.0f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Base Block Height", meta=(ClampMin="0", ToolTip="Soft transition width around the base block's height limits."))
    ```

## UVWVBlockDistributionGraph::BaseHeightRandomness { #uvwvblockdistributiongraph-baseheightrandomness }

`PROPERTY` · source line 100

Deterministically jitters the base block's height limits by this many voxels across X/Y.

```cpp
float BaseHeightRandomness=0.0f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Base Block Height", meta=(ClampMin="0", ToolTip="Deterministically jitters the base block's height limits by this many voxels across X/Y."))
    ```

## UVWVBlockDistributionGraph::Entries { #uvwvblockdistributiongraph-entries }

`PROPERTY` · source line 102

Ordered/weighted block-distribution entries evaluated with their height eligibility and local graph weights.

```cpp
TArray<FVWVBlockDistributionEntry> Entries;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Distribution", meta=(TitleProperty="Block"))
    ```

## UVWVBlockDistributionGraph::OreRules { #uvwvblockdistributiongraph-orerules }

`PROPERTY` · source line 103

Ordered replacement rules. First matching rule wins. Empty Host Blocks permits any non-air solid.

```cpp
TArray<FVWVOreRule> OreRules;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Ore Replacement",meta=(TitleProperty="Block",ToolTip="Ordered replacement rules. First matching rule wins. Empty Host Blocks permits any non-air solid."))
    ```

## Header declarations

The complete source includes native helpers and implementation details. Private declarations are not supported public API.

??? info "Expand source header"

    ```cpp
    // Copyright 2026 ParallelBeamStudio. All Rights Reserved.
    #pragma once
    
    #include "CoreMinimal.h"
    #include "Engine/DataAsset.h"
    #include "VWVBlockDefinition.h"
    #include "VWVWorldGraph.h"
    #include "VWVBlockDistributionGraph.generated.h"
    
    UENUM(BlueprintType)
    enum class EVWVOreShape : uint8 { Vein, Cluster };
    UENUM(BlueprintType)
    enum class EVWVOreExposure : uint8 { Any, Exposed, Buried };
    
    /** Replacement layer in the existing block distribution system. Negative field values are deposits. */
    USTRUCT(BlueprintType)
    struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVOreRule
    {
    	GENERATED_BODY()
    	/** Block definition selected or placed by this rule/shape entry. The runtime converts it to the current world palette. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Ore") TObjectPtr<UVWVBlockDefinition> Block=nullptr;
    	/** Existing block definitions this ore rule may replace. Empty allows eligible non-air hosts under the rule's policy. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Ore") TArray<TObjectPtr<UVWVBlockDefinition>> HostBlocks;
    	/** Inclusive eligible world voxel-Z interval, relative to the voxel world's coordinate system. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Ore") FVector2D ElevationRange=FVector2D(-512,0);
    	/** Inclusive eligible depth interval measured in voxels below the local terrain surface. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Ore") FVector2D DepthRange=FVector2D(8,1000000);
    	/** Surface biome IDs in which this rule is allowed. Empty does not impose a surface-biome whitelist. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Ore") TArray<FName> AllowedSurfaceBiomes;
    	/** Underground biome IDs in which this ore rule is allowed; empty does not impose that whitelist. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Ore") TArray<FName> AllowedUndergroundBiomes;
    	/** Restrict ore replacement to exposed, buried or unrestricted host cells according to the selected policy. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Ore") EVWVOreExposure Exposure=EVWVOreExposure::Any;
    	/** Parameters of the bounded procedural cave/ore shape used by this graph operation, with distances in voxels. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Ore") EVWVOreShape Shape=EVWVOreShape::Vein;
    	/** Bounded procedural shape parameters for this ore rule; lengths are measured in voxels. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Ore") FVWVGraphShapeSettings Settings;
    	/** Additional seed salt for this feature. Change it to vary this feature without changing the whole world's seed. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Ore") int32 SeedOffset=71;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Ore",meta=(ToolTip="Optional signed deposit field. Values <= 0 replace eligible host blocks. Uses actual XYZ and resolved cave context.")) TObjectPtr<UVWVWorldGraph> FieldGraph=nullptr;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Ore",meta=(ToolTip="Optional positive placement mask, multiplied by Probability.")) TObjectPtr<UVWVWorldGraph> MaskGraph=nullptr;
    	/** Probability from zero to one applied to an otherwise eligible ore replacement candidate/mask. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Ore",meta=(ClampMin="0",ClampMax="1")) float Probability=1;
    };
    
    struct FVWVOreRuntimeRule
    {
    	/** Ore result palette ID and eligible host IDs; empty Hosts permits any non-air solid. */
    	uint8 Block=0;TArray<uint8> Hosts;
    	/** Inclusive elevation/depth ranges and stable allowed surface/underground biome lists for the ore rule. */
    	FVector2D Elevation,Depth;TArray<FName> SurfaceBiomes,UndergroundBiomes;
    	/** Ore exposed/buried filter and deterministic vein/cluster shape mode. */
    	EVWVOreExposure Exposure=EVWVOreExposure::Any;EVWVOreShape Shape=EVWVOreShape::Vein;
    	/** Voxel-space shape parameters, independent seed offset and candidate acceptance probability. */
    	FVWVGraphShapeSettings Settings;int32 SeedOffset=0;float Probability=1;
    	/** Compiled ore shape and eligibility mask programs with their selected outputs. */
    	TArray<FVWVGraphInstruction> Field,Mask;int32 FieldOutput=INDEX_NONE,MaskOutput=INDEX_NONE;
    };
    
    USTRUCT(BlueprintType)
    struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVBlockDistributionEntry
    {
    	GENERATED_BODY()
    	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Distribution", meta=(ToolTip="Block definition that can be selected by this distribution.")) TObjectPtr<UVWVBlockDefinition> Block=nullptr;
    	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Distribution", meta=(ToolTip="Optional compiled terrain graph whose scalar height output is treated as this block's local weight. Negative values are treated as zero.")) TObjectPtr<UVWVWorldGraph> WeightGraph=nullptr;
    	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Distribution", meta=(ClampMin="0", ToolTip="Weight used when no compiled Weight Graph is assigned.")) float DefaultWeight=1.0f;
    	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Height Range", meta=(ToolTip="Lowest voxel elevation where this block can appear. Uses world-actor local voxel Z; set very low for no lower limit.")) float MinimumHeight=-1000000.0f;
    	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Height Range", meta=(ToolTip="Highest voxel elevation where this block can appear. Uses world-actor local voxel Z; set very high for no upper limit.")) float MaximumHeight=1000000.0f;
    	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Height Range", meta=(ClampMin="0", ToolTip="Soft transition width around the height limits. Larger values fade this block's weight gradually instead of switching at a hard elevation.")) float HeightTransition=0.0f;
    	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Height Range", meta=(ClampMin="0", ToolTip="Deterministically jitters the height limits by up to this many voxels across X/Y, creating irregular snowlines and other natural transitions.")) float HeightRandomness=0.0f;
    };
    
    USTRUCT()
    struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVBlockDistributionRuntimeEntry
    {
    	GENERATED_BODY()
    	/** Snapshot-local solid block palette ID chosen by this runtime entry. */
    	uint8 BlockIndex=0;
    	/** Baseline relative entry weight before optional graph and height eligibility. */
    	float DefaultWeight=1.0f;
    	/** Voxel-Z bounds, transition width and deterministic XY threshold jitter for this block entry. */
    	float MinimumHeight=-1000000.0f,MaximumHeight=1000000.0f,HeightTransition=0.0f,HeightRandomness=0.0f;
    	/** Compiled scalar weighting instructions; workers do not access the authored graph UObject. */
    	TArray<FVWVGraphInstruction> WeightProgram;
    	/** Compiled weight output index, or INDEX_NONE to use baseline weighting. */
    	int32 WeightOutputIndex=INDEX_NONE;
    };
    
    /** Chooses among block definitions using optional scalar terrain graphs as local weights. */
    UCLASS(BlueprintType)
    class ULTIMATEVOXELWORLDSRUNTIME_API UVWVBlockDistributionGraph : public UPrimaryDataAsset
    {
    	GENERATED_BODY()
    public:
    	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Distribution", meta=(ToolTip="Always-available base block that fades into height-limited entries. Assign the biome's usual surface block here to soften its transition to snow, rock, or other elevation layers.")) TObjectPtr<UVWVBlockDefinition> BaseBlock=nullptr;
    	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Distribution", meta=(ClampMin="0", ToolTip="Baseline weight for Base Block. Height-limited entries compete against this weight during their transition bands.")) float BaseWeight=1.0f;
    	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Base Block Height", meta=(ToolTip="Lowest voxel elevation where the base block can appear.")) float BaseMinimumHeight=-1000000.0f;
    	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Base Block Height", meta=(ToolTip="Highest voxel elevation where the base block can appear. Limit this to let high-elevation entries fully take over.")) float BaseMaximumHeight=1000000.0f;
    	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Base Block Height", meta=(ClampMin="0", ToolTip="Soft transition width around the base block's height limits.")) float BaseHeightTransition=0.0f;
    	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Base Block Height", meta=(ClampMin="0", ToolTip="Deterministically jitters the base block's height limits by this many voxels across X/Y.")) float BaseHeightRandomness=0.0f;
    	/** Ordered/weighted block-distribution entries evaluated with their height eligibility and local graph weights. */
    	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Distribution", meta=(TitleProperty="Block")) TArray<FVWVBlockDistributionEntry> Entries;
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Ore Replacement",meta=(TitleProperty="Block",ToolTip="Ordered replacement rules. First matching rule wins. Empty Host Blocks permits any non-air solid.")) TArray<FVWVOreRule> OreRules;
    	/** Return the stable primary asset identity used by Unreal asset management; independent of transient voxel palette indices. */
    	virtual FPrimaryAssetId GetPrimaryAssetId() const override;
    	/** Shared snapshot/selection path for surface and underground palettes. */
    	static void CopyRuntime(const UVWVBlockDistributionGraph* Source,const TMap<FName,uint8>& Palette,uint8 Fallback,TArray<FVWVBlockDistributionRuntimeEntry>& Out);
    	/** Choose a deterministic eligible block using voxel position, seed, context and salt; return Fallback when no positive weight is available. */
    	static uint8 SelectRuntime(const TArray<FVWVBlockDistributionRuntimeEntry>& Entries,uint8 Fallback,FIntVector Position,int32 Seed,const FVWVGraphEvaluationContext& Context,uint32 Salt=0);
    	/** Copy authored ore rules into UObject-free palette-local data on the game thread. */
    	static void CopyOres(const UVWVBlockDistributionGraph* Source,const TMap<FName,uint8>& Palette,TArray<FVWVOreRuntimeRule>& Out);
    	/** Apply the first eligible deterministic ore rule to a remaining solid host block; otherwise preserve Base. */
    	static uint8 ReplaceOre(const TArray<FVWVOreRuntimeRule>& Rules,uint8 Base,FIntVector Position,int32 Seed,const FVWVGraphEvaluationContext& Context);
    };
    ```
