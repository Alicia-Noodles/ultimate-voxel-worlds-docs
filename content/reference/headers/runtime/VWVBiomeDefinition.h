// Copyright 2026 ParallelBeamStudio. All Rights Reserved.
#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "VWVBlockDistributionGraph.h"
#include "VWVFluidDefinition.h"
#include "VWVWorldGraph.h"
#include "VWVFeatureShapeAsset.h"
#include "VWVCaveGeneration.h"
#include "VWVMeshDecoration.h"
#include "VWVBiomeDefinition.generated.h"

class UVWVBlockDefinition;
class UVWVUndergroundBiomeDefinition;

UENUM(BlueprintType)
enum class EVWVFeaturePlacementRuleMode : uint8
{
	Requirements UMETA(DisplayName="Climate, Elevation and Coast Requirements"),
	BiomePreference UMETA(DisplayName="Biome Preference"),
	Both UMETA(DisplayName="Both")
};

USTRUCT(BlueprintType)
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVBiomeFeaturePlacement
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Feature", meta=(ToolTip="Reusable Data Asset containing independently varied trunk, top/canopy, and other shape parts.")) TObjectPtr<UVWVFeatureShapeAsset> Shape = nullptr;
	/** Chance from zero to one that an eligible feature placement cell produces this feature. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Feature", meta=(ClampMin="0", ClampMax="1")) float Density = 0.1f;
	/** Spacing of deterministic feature-placement cells in voxel XY; larger cells produce fewer placement opportunities. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Feature", meta=(ClampMin="1")) int32 PlacementCellSize = 12;
	/** Margin in voxels inside each placement cell before choosing its anchor. Set at least a structure's XY radius to keep neighboring cells' structures separate. Clamped below half the cell size; zero preserves unrestricted tree jitter. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Surface Placement", meta=(ClampMin="0")) int32 PlacementCellInset = 0;
	/** Maximum terrain-height difference in voxels beneath the selected shape's lowest layer. Accepted shapes anchor above the highest supporting column. -1 disables this surface-only check and preserves the anchor-column height; zero requires a flat base. Checked across unloaded chunks before placement. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Surface Placement", meta=(ClampMin="-1")) int32 MaximumSurfaceRelief = -1;
	/** Require every lowest-layer support column to select the anchor biome. Useful for settlements that must fit inside one land biome; false preserves ordinary tree placement. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Surface Placement") bool bRequireMatchingSurfaceBiome = false;
	/** Fraction of lowest-layer support columns that must survive cave carving. One requires every support (the tree default). Lower values let connected building foundations bridge small cave openings; zero skips this check. Does not carve terrain or flood caves. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Surface Placement", meta=(ClampMin="0",ClampMax="1")) float MinimumSurfaceSupportFraction = 1.0f;
	/** Select whether placement uses explicit environmental requirements, biome preference, or both. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Placement") EVWVFeaturePlacementRuleMode RuleMode = EVWVFeaturePlacementRuleMode::Both;
	/** Eligible normalized climate-temperature interval for this generation rule, not degrees Celsius. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Placement", meta=(ClampMin="-1", ClampMax="1")) FVector2D TemperatureRange = FVector2D(-1.0f, 1.0f);
	/** Eligible normalized climate-moisture interval for this generation rule. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Placement", meta=(ClampMin="-1", ClampMax="1")) FVector2D MoistureRange = FVector2D(-1.0f, 1.0f);
	/** Inclusive eligible world voxel-Z interval, relative to the voxel world's coordinate system. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Placement") FVector2D ElevationRange = FVector2D(-32.0f, 128.0f);
	/** Eligible distance interval from the generated coast/shore, measured in voxels. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Placement", meta=(ClampMin="0")) FVector2D CoastDistanceRange = FVector2D(0.0f, 1000000.0f);
	/** Surface or cave attachment type used to find a valid anchor and orient/place this feature. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Cave Placement") EVWVFeatureAttachment Attachment=EVWVFeatureAttachment::Surface;
	/** Maximum number of voxels searched from the candidate to locate its requested cave attachment surface. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Cave Placement",meta=(ClampMin="0",ClampMax="64")) int32 AttachmentSearchDistance=12;
	/** Inclusive eligible depth interval measured in voxels below the local terrain surface. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Cave Placement") FVector2D DepthRange=FVector2D(0,1000000);
	/** Minimum empty clearance in voxels needed around a cave feature's attachment position. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Cave Placement",meta=(ClampMin="1",ClampMax="128")) int32 MinimumClearance=1;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Cave Placement",meta=(ClampMin="0",ClampMax="32",ToolTip="Radius of the required square supporting floor. Used by floor/chamber attachments.")) int32 MinimumFloorRadius=0;
	/** Eligible Z component of the attachment surface normal, from minus one to one; restricts floor, wall or ceiling orientation. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Cave Placement") FVector2D SurfaceNormalZRange=FVector2D(-1,1);
	/** Allowed block definitions beneath/behind the attachment. An empty list does not impose a supporting-block whitelist. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Cave Placement") TArray<TObjectPtr<UVWVBlockDefinition>> SupportingBlocks;
	/** Required underground biome ID at the candidate/probe. None disables this specific biome requirement. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Cave Placement") FName RequiredUndergroundBiome=NAME_None;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Placement Masks",meta=(ClampMin="0",ToolTip="Depth used by surface features that require an underground biome. Queries the native selection field, without loaded underground chunks.")) int32 UndergroundProbeDepth=32;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Cave Placement",meta=(ToolTip="Zero disables water proximity restrictions. Searches a bounded cube, at most 16 voxels." ,ClampMin="0",ClampMax="16")) int32 RequireWaterWithin=0;
	/** Reject the candidate when water is found within this bounded voxel radius; zero disables avoidance. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Cave Placement",meta=(ClampMin="0",ClampMax="16")) int32 AvoidWaterWithin=0;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Cave Placement",meta=(ToolTip="Extra empty box dimensions required around the anchor for a chamber/large structure; zero disables each axis.")) FIntVector MinimumChamberDimensions=FIntVector::ZeroValue;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Cave Placement",meta=(ToolTip="Extra reserved space around the authored shape for deterministic exclusion of other cave features.")) FIntVector ReservationPadding=FIntVector::ZeroValue;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Placement Masks",meta=(ToolTip="Positive graph mask multiplies density. Surface indicators can reuse an underground region mask without loading cave chunks.")) TObjectPtr<UVWVWorldGraph> PlacementMask=nullptr;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Placement Masks",meta=(ToolTip="Positive values reject cave candidates. Use for protected regions and structure exclusions.")) TObjectPtr<UVWVWorldGraph> ProtectedRegionMask=nullptr;
};

struct FVWVFeatureRuntimeData
{
	/** Stable block identity retained for single-block feature authoring/debugging; placement uses the resolved palette index. */
	FName BlockId;
	/** Snapshot-local block ID for a single-block feature fallback. */
	uint8 BlockIndex = 0;
	/** Candidate acceptance probability after the deterministic placement hash. */
	float Density = 0.1f;
	/** Voxel XY cell size used to distribute repeatable feature candidates. */
	int32 PlacementCellSize = 12;
	/** Safe interior margin for deterministic surface anchor jitter. */
	int32 PlacementCellInset = 0;
	/** Copied surface base-height tolerance; -1 disables footprint relief validation. */
	int32 MaximumSurfaceRelief = -1;
	/** Reject a surface footprint extending into another dominant biome. */
	bool bRequireMatchingSurfaceBiome = false;
	/** Required surviving cave-support fraction for surface features; copied/clamped to zero through one. */
	float MinimumSurfaceSupportFraction = 1.0f;
	/** Minimum successfully placed counted parts copied from the selected shape. */
	int32 MinimumAcceptedSurfaceParts=0;
	/** Request support columns only beneath the authored lowest shape layer. */
	bool bFillGroundGaps = false;
	/** Choose biome preference, explicit environmental requirements, or their combined test. */
	EVWVFeaturePlacementRuleMode RuleMode = EVWVFeaturePlacementRuleMode::Both;
	/** Eligible normalized temperature interval for this copied feature rule. */
	FVector2D TemperatureRange = FVector2D(-1.0f, 1.0f);
	/** Eligible normalized moisture interval for this copied feature rule. */
	FVector2D MoistureRange = FVector2D(-1.0f, 1.0f);
	/** Inclusive voxel-Z interval for this copied feature rule. */
	FVector2D ElevationRange = FVector2D(-32.0f, 128.0f);
	/** Eligible shoreline distance interval in voxels for this copied feature rule. */
	FVector2D CoastDistanceRange = FVector2D(0.0f, 1000000.0f);
	/** Native independently varied structure parts reused for surface and cave features. */
	TArray<FVWVFeatureShapeRuntimePart> Parts;
	/** Surface/floor/ceiling/wall/chamber anchor policy. */
	EVWVFeatureAttachment Attachment=EVWVFeatureAttachment::Surface;
	/** Bounded attachment search, minimum clearance, floor support radius and required/avoided water distances in voxels. */
	int32 SearchDistance=12,MinimumClearance=1,FloorRadius=0,RequireWater=0,AvoidWater=0;
	/** Voxel depth of the deterministic underground-region probe used by correlated surface features. */
	int32 UndergroundProbeDepth=32;
	/** Eligible below-surface voxel depth and sampled surface normal-Z ranges respectively. */
	FVector2D DepthRange=FVector2D(0,1000000),NormalZRange=FVector2D(-1,1);
	/** Stable required underground biome name plus allowed supporting block palette IDs. */
	FName RequiredUndergroundBiome;TArray<uint8> Supports;
	/** Minimum chamber XYZ clearance and added reserved-bound padding in voxels. */
	FIntVector ChamberDimensions=FIntVector::ZeroValue,ReservationPadding=FIntVector::ZeroValue;
	/** Compiled placement/protection scalar masks and their output indices; no UObject reads on workers. */
	TArray<FVWVGraphInstruction> PlacementProgram,ProtectedProgram;int32 PlacementOutput=INDEX_NONE,ProtectedOutput=INDEX_NONE;
};

USTRUCT(BlueprintType)
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVBiomeNeighborPreference
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Biome Neighbors", meta=(ToolTip="Biome identifier of the neighboring biome this rule refers to.")) FName BiomeId;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Biome Neighbors", meta=(ClampMin="-1", ClampMax="1", ToolTip="Positive values make this biome prefer being near the selected biome; negative values make it avoid that neighbor.")) float Affinity = 0.5f;
};

USTRUCT(BlueprintType)
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVBiomeTransitionRule
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Biome Transition", meta=(ToolTip="First biome ID in this transition pair.")) FName BiomeA = NAME_None;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Biome Transition", meta=(ToolTip="Second biome ID in this transition pair.")) FName BiomeB = NAME_None;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Biome Transition", meta=(ClampMin="0", ToolTip="Approximate full width in voxel XY of the terrain blend band around this pair's boundary. Interiors keep their own terrain graph. Zero gives a hard border. Pairs without a rule use Default Transition Width.")) float TransitionWidth = 8.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Surface Blocks", meta=(ClampMin="0", ToolTip="World-space voxel width of the surface-block blend band around this pair's biome boundary. Zero disables block mixing; larger values make a wider band.")) float SurfaceBlockBlendWidth = 8.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Surface Blocks", meta=(ClampMin="0", ClampMax="0.5", ToolTip="Minimum share of the less-suitable biome's surface blocks while both biomes are in the transition zone.")) float MinimumSecondaryBlockShare = 0.15f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Surface Blocks", meta=(ClampMin="1", ToolTip="Size in voxels of each deterministic surface-block patch. Larger values make broader patches.")) int32 SurfaceBlockPatchSize = 4;
};

/** Shared immutable biome-selection program; contains no UObject references. */
struct FVWVBiomeSelectionProgram
{
	/** Compiled biome-selection instructions shared by all runtime biome entries. */
	TArray<FVWVGraphInstruction> Instructions;
	/** Compiled referenced-biome index to world runtime-biome index mapping. */
	TArray<int32> RuntimeIndices;
	/** Compiled biome-weight output supplying this native selection program. */
	int32 OutputIndex=INDEX_NONE;
	/** Runtime biome index used when authored graph branches contribute no positive weight. */
	int32 FallbackIndex=INDEX_NONE;
};

/** UObject-free settings copied before async chunk generation. */
struct FVWVBiomeRuntimeData
{
	/** Immutable graph selection program shared by this runtime biome snapshot. */
	TSharedPtr<const FVWVBiomeSelectionProgram,ESPMode::ThreadSafe> Selection;
	/** Stable surface biome identity, independent of runtime array order. */
	FName BiomeId;
	/** Authored biome color for maps/debug views; does not replace block materials during normal rendering. */
	FLinearColor PreviewColor=FLinearColor::White;
	/** Compatibility copy of authored neighbor preference records; graph selection remains authoritative. */
	TArray<FVWVBiomeNeighborPreference> NeighborPreferences;
	/** Generic structure/single-block feature placement rules for this surface biome. */
	TArray<FVWVFeatureRuntimeData> Features;
	/** Weighted native block entries used at eligible dry surface voxels. */
	TArray<FVWVBlockDistributionRuntimeEntry> SurfaceBlockDistribution;
	/** Weighted native floor entries used beneath generated liquid regions. */
	TArray<FVWVBlockDistributionRuntimeEntry> UnderLiquidSurfaceBlockDistribution;
	/** Weighted native entries used below the surface within SurfaceDepth. */
	TArray<FVWVBlockDistributionRuntimeEntry> SubsurfaceBlockDistribution;
	/** Weighted native entries used for deeper solid terrain. */
	TArray<FVWVBlockDistributionRuntimeEntry> DeepBlockDistribution;
	/** Legacy copied climate preferences/tolerances retained for native compatibility; current graph selection and feature preference weights do not read them. */
	float Temperature=0,TemperatureTolerance=1,Moisture=0,MoistureTolerance=1,Continentalness=0,ContinentalnessTolerance=1;
	/** Legacy selection compatibility values plus terrain height offset/multiplier; graph masks remain authoritative for biome choice. */
	float Weight=1,RegionScale=12000,Distortion=0,HeightOffset=0,HeightMultiplier=1;
	/** Use this graph-selected biome as a source of generated liquid up to sea level. */
	bool bIsLiquidBiome=false;
	/** Compact generated fluid ID and fallback underwater floor block ID for this liquid biome. */
	uint8 LiquidFluidIndex=0,UnderLiquidSurfaceBlockIndex=0;
	/** Stable surface/subsurface/deep fallback names retained independently of palette indices. */
	FName SurfaceBlockId,SubsurfaceBlockId,DeepBlockId;
	/** Resolved surface/subsurface/deep fallback block indices in the world palette. */
	uint8 SurfaceBlockIndex=1,SubsurfaceBlockIndex=2,DeepBlockIndex=3;
	/** Fallback surface/subsurface/deep solid flags used for terrain/support generation. */
	bool bSurfaceSolid=true,bSubsurfaceSolid=true,bDeepSolid=true;
	/** Voxel thickness of the subsurface palette layer below the top surface. */
	int32 SurfaceDepth=3;
	/** Compiled biome-specific base height program. */
	TArray<FVWVGraphInstruction> TerrainProgram;
	/** Height output index in TerrainProgram, or INDEX_NONE without a compiled graph. */
	int32 TerrainOutputIndex=INDEX_NONE;
	/** Compiled local terrain-height modifier program applied after biome base height. */
	TArray<FVWVGraphInstruction> TerrainModifierProgram;
	/** Output index in TerrainModifierProgram, or INDEX_NONE when no modifier is available. */
	int32 TerrainModifierOutputIndex=INDEX_NONE;
};

/** Reusable, data-only biome settings. Climate values are sampled deterministically in world space. */
UCLASS(BlueprintType)
class ULTIMATEVOXELWORLDSRUNTIME_API UVWVBiomeDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()
public:
	/** Stable biome name used by generation rules, graph references and saved world identity. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Biome") FName BiomeId = TEXT("Biome");
	/** Human-readable label shown to creators or players; does not change the stable identity used by rules and saves. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Biome") FText DisplayName;
	/** Author-facing explanation of this definition and its intended use. Does not affect gameplay rules. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Biome", meta=(MultiLine=true)) FText Description;
	/** Color used to visualize this biome in previews/debug views; does not replace the biome's normal block materials. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Biome") FLinearColor PreviewColor = FLinearColor::Green;
	/** Gameplay tags carried by this record for classification and tag-query matching. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Biome") TArray<FName> Tags;
	/** Whether this entry participates in the system. Disabling it preserves its authored configuration. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Biome") bool bEnabled = true;
	/** Legacy preferred normalized temperature retained for compatibility. Current surface selection and feature biome-preference weights use the authored biome graph, not this value. */
	UPROPERTY(BlueprintReadOnly, Category="Climate", meta=(ClampMin="-1", ClampMax="1")) float PreferredTemperature = 0.0f;
	/** Legacy temperature preference width retained for compatibility; current graph-driven selection and feature preference weights ignore it. Use explicit feature Temperature Range for climate restrictions. */
	UPROPERTY(BlueprintReadOnly, Category="Climate", meta=(ClampMin="0.01", ClampMax="2")) float TemperatureTolerance = 0.8f;
	/** Legacy preferred normalized moisture retained for compatibility. Current biome regions and feature preference weights come from graph masks. */
	UPROPERTY(BlueprintReadOnly, Category="Climate", meta=(ClampMin="-1", ClampMax="1")) float PreferredMoisture = 0.0f;
	/** Legacy moisture preference width retained for compatibility; use explicit feature Moisture Range for active climate restrictions. */
	UPROPERTY(BlueprintReadOnly, Category="Climate", meta=(ClampMin="0.01", ClampMax="2")) float MoistureTolerance = 0.8f;
	/** Legacy preferred continentalness retained for serialized compatibility. Surface biome selection, including liquid biomes, is controlled by the authored biome graph. */
	UPROPERTY(BlueprintReadOnly, Category="Climate", meta=(ClampMin="-1", ClampMax="1")) float PreferredContinentalness = 0.0f;
	/** Legacy continentalness tolerance retained for compatibility; changing it does not replace the authored biome-selection graph. */
	UPROPERTY(BlueprintReadOnly, Category="Climate", meta=(ClampMin="0.01", ClampMax="2")) float ContinentalnessTolerance = 1.0f;
	/** Legacy biome selection weight retained for compatibility. Author branch weights in the biome graph to control current surface region selection. */
	UPROPERTY(BlueprintReadOnly, Category="Climate", meta=(ClampMin="0", ClampMax="10")) float SelectionWeight = 1.0f;
	UPROPERTY(BlueprintReadOnly, Category="Biome Neighbors", meta=(ToolTip="Legacy neighbor preferences retained for compatibility. Current graph-driven biome regions do not automatically enforce these affinities; author adjacency through shared graph masks.")) TArray<FVWVBiomeNeighborPreference> NeighborPreferences;
	UPROPERTY(BlueprintReadOnly, Category="Region", meta=(ClampMin="1", ToolTip="Legacy region scale retained for compatibility. Current biome region size is controlled by noise/texture coordinates in the selection graph.")) float RegionScale = 12000.0f;
	/** Legacy region distortion retained for compatibility. Use graph domain warping to distort current biome masks. */
	UPROPERTY(BlueprintReadOnly, Category="Region", meta=(ClampMin="0", ClampMax="1")) float ShapeDistortion = 0.2f;
	/** Offset added to this biome's generated terrain height, in voxel elevation units. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Terrain") float HeightOffset = 0.0f;
	/** Multiplier applied to this biome's sampled terrain height before its offset. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Terrain", meta=(ClampMin="0", ClampMax="4")) float HeightMultiplier = 1.0f;
	/** Authored biome terrain roughness parameter available to generation policy; it does not set material surface roughness. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Terrain", meta=(ClampMin="0", ClampMax="4")) float Roughness = 1.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Terrain", meta=(ToolTip="Compiled height graph for this biome. When unset, the generation profile's base graph is used.")) TObjectPtr<UVWVWorldGraph> TerrainGraph = nullptr;
	/** Optional compiled graph that modifies this biome's terrain result after the base terrain graph is evaluated. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Terrain") TObjectPtr<UVWVWorldGraph> TerrainModifierGraph = nullptr;
	/** Default block definition used for the terrain's top surface when no distribution overrides it. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Blocks") TObjectPtr<UVWVBlockDefinition> SurfaceBlock = nullptr;
	/** Default block definition used beneath the top surface within the configured surface depth. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Blocks") TObjectPtr<UVWVBlockDefinition> SubsurfaceBlock = nullptr;
	/** Fallback block definition used for deeper solid terrain. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Blocks") TObjectPtr<UVWVBlockDefinition> DeepBlock = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Liquid", meta=(ToolTip="Use this biome's selected region as a liquid region filled up to the world profile Sea Level.")) bool bIsLiquidBiome=false;
	/** Fluid definition used by this biome's liquid region; fluids are stored separately from solid block cells. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Liquid", meta=(EditCondition="bIsLiquidBiome")) TObjectPtr<UVWVFluidDefinition> LiquidFluid=nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Liquid", meta=(EditCondition="bIsLiquidBiome", ToolTip="Solid terrain block exposed beneath this biome's liquid, such as sand, volcanic rock, or scorched stone.")) TObjectPtr<UVWVBlockDefinition> UnderLiquidSurfaceBlock=nullptr;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Liquid",meta=(EditCondition="bIsLiquidBiome",ToolTip="Optional underwater floor palette. Weight graphs can use Is Underwater, Water Depth, Water Surface Elevation and Distance to Shore. Falls back to Under Liquid Surface Block when no entry is eligible.")) TObjectPtr<UVWVBlockDistributionGraph> UnderLiquidSurfaceDistributionGraph=nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Block Distribution", meta=(ToolTip="Optional weighted block distribution for surface voxels. If unset or all weights evaluate to zero, Surface Block is used.")) TObjectPtr<UVWVBlockDistributionGraph> SurfaceBlockDistributionGraph=nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Block Distribution", meta=(ToolTip="Optional weighted block distribution for subsurface voxels. If unset or all weights evaluate to zero, Subsurface Block is used.")) TObjectPtr<UVWVBlockDistributionGraph> SubsurfaceBlockDistributionGraph=nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Block Distribution", meta=(ToolTip="Optional weighted block distribution for deep voxels. If unset or all weights evaluate to zero, Deep Block is used.")) TObjectPtr<UVWVBlockDistributionGraph> DeepBlockDistributionGraph=nullptr;
	/** Thickness in voxels of the surface/subsurface palette layer above deeper terrain. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Blocks", meta=(ClampMin="1")) int32 SurfaceDepth = 3;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Features", meta=(TitleProperty="Block", ToolTip="Deterministic surface feature placements. Rule mode selects biome preference, environmental requirements, or both.")) TArray<FVWVBiomeFeaturePlacement> Features;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Features|Mesh Decorations",meta=(TitleProperty="Block",ToolTip="Replace a block's default mesh decoration presets in this surface biome. Empty Presets disables that block's decorations. Voxel structure features are unaffected.")) TArray<FVWVBlockDecorationOverride> BlockDecorationOverrides;

	/** Return the stable primary asset identity used by Unreal asset management; independent of transient voxel palette indices. */
	virtual FPrimaryAssetId GetPrimaryAssetId() const override;
};

/** Reusable stack of generation layers assigned to a world actor. */
UCLASS(BlueprintType)
class ULTIMATEVOXELWORLDSRUNTIME_API UVWVWorldGenerationProfile : public UPrimaryDataAsset
{
	GENERATED_BODY()
public:
	/** Graph references are authoritative; the legacy list is an explicit single-biome fallback. */
	TArray<UVWVBiomeDefinition*> GetBiomeDefinitions(const UVWVWorldGraph* ActorGraph=nullptr) const;
	/** Resolve the authoritative profile/actor biome-selection graph without evaluating it. */
	const UVWVWorldGraph* GetSelectionGraph(const UVWVWorldGraph* ActorGraph=nullptr) const;
	/** Bind compiled biome references/output indices into a native snapshot without editing authored assets. */
	void BindBiomeSelection(TArray<FVWVBiomeRuntimeData>& Runtime,const UVWVWorldGraph* ActorGraph=nullptr) const;
	/** Evaluate graph-driven weights at voxel XY. Legacy climate/neighbor parameters cannot override authored graph masks. */
	static void EvaluateBiomeScores(const TArray<FVWVBiomeRuntimeData>& Biomes,int32 X,int32 Y,int32 Seed,TArray<float>& OutScores,float BoundaryNoiseScale=0.0f,float BoundaryNoiseStrength=0.0f,float NeighborRadius=0.0f,float NeighborInfluence=0.0f);
	/** Evaluate deterministic normalized climate fields at voxel XY for explicit climate-dependent rules. */
	static void EvaluateClimate(int32 X,int32 Y,int32 Seed,float& OutTemperature,float& OutMoisture,float& OutContinentalness,float BoundaryNoiseScale=0.0f,float BoundaryNoiseStrength=0.0f);
	/** Return the dominant eligible graph-selected biome index, or INDEX_NONE when none is available. */
	static int32 SelectPrimaryBiome(const TArray<FVWVBiomeRuntimeData>& Biomes,int32 X,int32 Y,int32 Seed,float BoundaryNoiseScale=0.0f,float BoundaryNoiseStrength=0.0f,float NeighborRadius=0.0f,float NeighborInfluence=0.0f);
	/** Seed used to make procedural results repeatable. The effective seed must agree across generation, networking and saves. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Generation") int32 WorldSeed = 1337;
	/** Include the configured cave-generation rules in this profile's terrain generation. */
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Caves") bool bEnableCaves=false;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Biomes",meta=(ToolTip="Independent 3D Biomes Output using Underground Biome Definition references. Uses the existing graph framework.")) TObjectPtr<UVWVWorldGraph> UndergroundBiomeGraph=nullptr;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Caves",meta=(EditCondition="bEnableCaves",ToolTip="Negative continuous fields carve air; enabled layers are combined by union.")) TArray<FVWVCaveLayer> CaveLayers;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Generation", meta=(DisplayName="World Graph",ToolTip="Connect Biomes Output to select regions; its separate Height Output is the fallback for biomes without their own Terrain Graph.")) TObjectPtr<UVWVWorldGraph> BaseTerrainGraph = nullptr;
	/** Biome definitions available to this generation profile; references and graph selection must resolve within the configured catalog. */
	UPROPERTY(BlueprintReadOnly, Category="Generation") TArray<TObjectPtr<UVWVBiomeDefinition>> Biomes;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Transitions", meta=(ToolTip="Optional terrain-height transition widths for specific biome pairs. Rules are symmetric; pairs without a rule use Default Transition Width.")) TArray<FVWVBiomeTransitionRule> BiomeTransitionRules;
	/** Apply biome selection and biome-specific terrain/palette settings during generation. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Generation") bool bEnableBiomeLayer = true;
	/** Default ocean surface elevation in voxel Z, relative to the world actor's voxel coordinate system. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Generation", meta=(ClampMin="0")) int32 SeaLevel = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Water|Liquids", meta=(DisplayName="Generate Liquid Biomes", ToolTip="Fill selected liquid biomes up to Sea Level using each biome's Liquid Fluid.")) bool bGenerateOceans = false;
	/** Minimum voxel depth required by this profile's ocean-generation policy. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Water|Liquids", meta=(DisplayName="Liquid Biome Minimum Depth", EditCondition="bGenerateOceans", ClampMin="1")) int32 OceanMinimumDepth = 1;
	/** Legacy serialized distance. No longer defines a dry water boundary. */
	UPROPERTY() int32 LiquidBiomeSpreadDistance=64;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Water|Liquids",meta=(EditCondition="bGenerateOceans",ToolTip="Fill below-sea-level terrain connected to liquid biome sources. Terrain blocks the path; there is no distance-based shoreline. Unresolved regions wait for background data rather than being treated as dry.")) bool bExtendLiquidBiomesToConnectedTerrain=true;
	/** Generate deterministic bounded lake regions using this profile's lake settings. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Water|Lakes") bool bGenerateLakes = false;
	/** Fluid definition used for generated lake regions. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Water|Lakes", meta=(EditCondition="bGenerateLakes")) TObjectPtr<UVWVFluidDefinition> LakeFluid = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Water|Lakes", meta=(EditCondition="bGenerateLakes", ToolTip="Optional compiled graph returning an additional 0 to 1 lake placement mask.")) TObjectPtr<UVWVWorldGraph> LakeRegionGraph = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Water|Lakes", meta=(EditCondition="bGenerateLakes", ToolTip="Optional compiled graph returning the lake's absolute water elevation in voxel Z. Without it, the level is sampled below the center terrain height.")) TObjectPtr<UVWVWorldGraph> LakeLevelGraph = nullptr;
	/** Size in voxel XY of the seeded candidate regions used to distribute lakes. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Water|Lakes", meta=(EditCondition="bGenerateLakes", ClampMin="32", ClampMax="4096")) int32 LakeCellSize = 256;
	/** Frequency of the seeded lake-placement field; changes the spatial pattern of lake candidates. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Water|Lakes", meta=(EditCondition="bGenerateLakes", ClampMin="0", ClampMax="1")) float LakeFrequency = 0.2f;
	/** Minimum horizontal lake radius in voxels for eligible generated candidates. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Water|Lakes", meta=(EditCondition="bGenerateLakes", ClampMin="4", ClampMax="512")) int32 LakeMinimumRadius = 12;
	/** Maximum horizontal lake radius in voxels; keep at least the minimum radius. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Water|Lakes", meta=(EditCondition="bGenerateLakes", ClampMin="4", ClampMax="512")) int32 LakeMaximumRadius = 48;
	/** Maximum generated lake-basin depth in voxels. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Water|Lakes", meta=(EditCondition="bGenerateLakes", ClampMin="1", ClampMax="256")) int32 LakeMaximumDepth = 12;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Water|Lakes", meta=(EditCondition="bGenerateLakes", ClampMin="1", ClampMax="64", ToolTip="Width of the gradual terrain and placement fade at the lake edge.")) int32 LakeShorelineWidth = 6;
	/** Voxel-height inset of the lake surface below its selected terrain/rim level. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Water|Lakes", meta=(EditCondition="bGenerateLakes", ClampMin="0", ClampMax="64")) int32 LakeSurfaceInset = 2;
	/** Additional seed salt controlling lake placement independently of the base world seed. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Water|Lakes") int32 LakeSeedOffset = 1741;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Water|Lakes", meta=(ToolTip="When populated, lakes are allowed only in columns whose dominant biome ID is in this list.")) TArray<FName> LakeAllowedBiomeIds;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Transitions", meta=(ClampMin="0", ToolTip="Approximate full width in voxel XY of biome terrain boundary bands. Interiors retain their own graph height. Set to zero for hard borders. Per-biome-pair rules override this width.")) float DefaultTransitionWidth = 8.0f;
	UPROPERTY(BlueprintReadOnly, Category="Transitions", meta=(ClampMin="0", ToolTip="Voxel-space scale for legacy climate/water evaluations that explicitly read this setting; it does not warp the authored biome-selection graph.")) float BoundaryNoiseScale = 30000.0f;
	UPROPERTY(BlueprintReadOnly, Category="Transitions", meta=(ClampMin="0", ToolTip="Voxel-space distortion used by legacy climate/water evaluations; graph-driven biome masks use their authored domain-warp nodes.")) float BoundaryNoiseStrength = 8000.0f;
	UPROPERTY(BlueprintReadOnly, Category="Biome Neighbors", meta=(ClampMin="0", ToolTip="Legacy neighbor-probe distance retained for compatibility. Current graph selection does not automatically enforce neighboring biome preferences.")) float NeighborInfluenceRadius = 12000.0f;
	UPROPERTY(BlueprintReadOnly, Category="Biome Neighbors", meta=(ClampMin="0", ClampMax="4", ToolTip="Legacy neighbor influence retained for compatibility; current graph-selected surface regions are controlled by authored graph weights.")) float NeighborInfluenceStrength = 1.0f;
	/** Generation-profile algorithm version used for compatibility. This is reported data, not a normal terrain tuning control. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Generation") int32 AlgorithmVersion = 1;
	/** Return the stable primary asset identity used by Unreal asset management; independent of transient voxel palette indices. */
	virtual FPrimaryAssetId GetPrimaryAssetId() const override;
};
