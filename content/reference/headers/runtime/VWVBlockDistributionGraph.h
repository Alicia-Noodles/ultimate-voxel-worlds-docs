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
