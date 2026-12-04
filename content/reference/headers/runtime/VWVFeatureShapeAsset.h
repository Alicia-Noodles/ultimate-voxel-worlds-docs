// Copyright 2026 ParallelBeamStudio. All Rights Reserved.
#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "VWVBlockDefinition.h"
#include "VWVFeatureShapeAsset.generated.h"

class AActor;

/** Surface placement of one reusable structure part; cave attachments keep authored offsets. */
UENUM(BlueprintType)
enum class EVWVFeaturePartSurfaceMode : uint8 { Authored, RigidToSurface, ConformColumns };

UENUM(BlueprintType)
enum class EVWVFeatureAttachment : uint8 { Surface, CaveFloor, CaveCeiling, CaveWall, UndergroundChamber };

/** One interactive actor authored alongside voxel blocks; offsets use voxel units. */
USTRUCT(BlueprintType)
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVFeatureShapeActor
{
    GENERATED_BODY()
    /** Persistent identity of this entry. Keep stable when moving or changing its class. */
    UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Actor",meta=(IgnoreForMemberInitializationTest)) FGuid EntryId=FGuid::NewGuid();
    /** Actor Blueprint/class to spawn on the authority. Enable replication on the class for multiplayer. */
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Actor") TSoftClassPtr<AActor> ActorClass;
    /** Translation in voxel units; rotation and scale are relative to the feature attachment. */
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Actor") FTransform LocalTransform;
    /** Half extent in voxels whose chunks must finish terrain/collision before spawning. */
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Actor",meta=(ClampMin="0")) FIntVector TerrainRadius=FIntVector(1);
};

/** Native worker-only actor description. Class paths are not loaded/dereferenced on workers. */
struct FVWVFeatureActorPlan
{
    FGuid ShapeId,EntryId;
    FName BiomeId;
    FIntVector Anchor=FIntVector::ZeroValue;
    FSoftClassPath ActorClass;
    FTransform VoxelTransform;
    FIntVector TerrainRadius=FIntVector(1);
    /** Source shape part for surface-height adjustment; native planning only. */
    int32 PartIndex=INDEX_NONE;
};

USTRUCT(BlueprintType)
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVFeatureShapeVoxel
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Shape", meta=(ToolTip="Offset in voxels from the feature's surface anchor.")) FIntVector Offset = FIntVector::ZeroValue;
	/** Block definition selected or placed by this rule/shape entry. The runtime converts it to the current world palette. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Shape") TObjectPtr<UVWVBlockDefinition> Block = nullptr;
};

USTRUCT(BlueprintType)
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVFeatureShapeVariant
{
	GENERATED_BODY()
	/** Author-facing name of this shape variant; variants compete by their selection weight. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Variant") FName VariantId = NAME_None;
	/** Relative selection weight among eligible alternatives. Higher values increase relative likelihood, not a guaranteed spawn count. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Variant", meta=(ClampMin="0")) float Weight = 1.0f;
	/** Authored relative voxel offsets and block definitions that make up this shape variant. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Variant", meta=(TitleProperty="Offset")) TArray<FVWVFeatureShapeVoxel> Voxels;
    /** Interactive furniture/props selected with this same voxel variation. */
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Variant",meta=(TitleProperty="ActorClass")) TArray<FVWVFeatureShapeActor> Actors;
};

USTRUCT(BlueprintType)
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVFeatureShapePart
{
	GENERATED_BODY()
	/** Name of an independently varied feature-shape part, such as trunk or canopy. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Part") FName PartId = NAME_None;
	/** Authored keeps the shared feature height. Rigid To Surface keeps a building level above its own highest support. Conform Columns follows terrain per XY column, suitable for paths. Surface attachments only. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Surface Placement") EVWVFeaturePartSurfaceMode SurfaceMode=EVWVFeaturePartSurfaceMode::Authored;
	/** Voxel XY offset of the part's ground anchor; used when the part contains actors without voxel supports. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Surface Placement") FIntPoint SurfaceAnchor=FIntPoint::ZeroValue;
	/** Skip this terrain-adaptive part if its local plot fails placement rules, instead of rejecting the entire feature. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Surface Placement") bool bOptionalSurfacePart=false;
	/** Count this accepted part toward the shape's minimum surface-part count, for example one cottage. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Surface Placement") bool bCountForSurfaceMinimum=false;
	/** Allow this surface part to replace procedural blocks, for example a path at voxel Z=-1. Saved player edits still apply afterward. Off preserves air-only placement. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Surface Placement") bool bReplaceTerrain=false;
	/** Weighted alternative shapes/meshes from which this part/preset selects deterministically. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Part", meta=(TitleProperty="VariantId")) TArray<FVWVFeatureShapeVariant> Variants;
};

struct FVWVFeatureShapeRuntimeVoxel
{
	/** Relative voxel offset from the selected structure anchor. */
	FIntVector Offset = FIntVector::ZeroValue;
	/** Snapshot-local block palette ID placed at this shape offset. */
	uint8 BlockIndex = 0;
	/** Original selected part, used to preserve terrain-adaptive transforms and write policy. */
	int32 PartIndex=INDEX_NONE;
};

struct FVWVFeatureShapeRuntimeVariant
{
	/** Nonnegative relative weight for deterministic multipart variant selection. */
	float Weight = 1.0f;
	/** Relative solid voxel entries supplied by this selected variant. */
	TArray<FVWVFeatureShapeRuntimeVoxel> Voxels;
    TArray<FVWVFeatureActorPlan> Actors;
};

struct FVWVFeatureShapeRuntimePart
{
	/** Immutable surface-placement policy copied from the authored part. */
	EVWVFeaturePartSurfaceMode SurfaceMode=EVWVFeaturePartSurfaceMode::Authored;
	FIntPoint SurfaceAnchor=FIntPoint::ZeroValue;
	bool bOptionalSurfacePart=false,bCountForSurfaceMinimum=false,bReplaceTerrain=false;
	/** Weighted alternatives for one independently selected structure part. */
	TArray<FVWVFeatureShapeRuntimeVariant> Variants;
};

UCLASS(BlueprintType)
class ULTIMATEVOXELWORLDSRUNTIME_API UVWVFeatureShapeAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()
public:
	/** Stable name of this reusable multipart feature shape. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Shape") FName ShapeId = NAME_None;
    /** Persistent asset identity used for generated actors. Save the asset after adding actor entries. */
    UPROPERTY(VisibleAnywhere,Category="Shape") FGuid PersistentShapeId=FGuid::NewGuid();
	/** Author-facing explanation of this definition and its intended use. Does not affect gameplay rules. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Shape", meta=(MultiLine=true)) FText Description;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Shape", meta=(ToolTip="Fill empty vertical gaps only beneath blocks in the shape's lowest authored layer, down to the terrain surface. Blocks above this base layer, such as leaves, do not create supports.")) bool bFillGroundGaps = false;
	/** Independently selected feature parts whose chosen voxel variants combine into the final shape. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Parts", meta=(TitleProperty="PartId")) TArray<FVWVFeatureShapePart> Parts;
	/** Reject a surface feature if fewer counted parts fit their local plots. Zero disables the minimum; uncounted paths/props do not satisfy it. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Surface Placement", meta=(ClampMin="0")) int32 MinimumAcceptedSurfaceParts=0;
	/** Return the stable primary asset identity used by Unreal asset management; independent of transient voxel palette indices. */
	virtual FPrimaryAssetId GetPrimaryAssetId() const override;
	/** Shared immutable multipart/variant representation for surface and cave placement. */
	static void CopyRuntime(const UVWVFeatureShapeAsset* Shape,const TMap<FName,uint8>& Palette,TArray<FVWVFeatureShapeRuntimePart>& Out);
	/** Choose deterministic weighted variants for each multipart shape and combine their relative voxels/support flags using Hash. */
	/** Select actor entries with exactly the same random choices as SelectVoxels. */
    static void SelectActors(const TArray<FVWVFeatureShapeRuntimePart>& Parts,uint32 Hash,TArray<FVWVFeatureActorPlan>& Out);
#if WITH_EDITOR
    virtual void PostEditChangeProperty(FPropertyChangedEvent& Event) override;
    virtual void PostDuplicate(EDuplicateMode::Type Mode) override;
#endif
    static void SelectVoxels(const TArray<FVWVFeatureShapeRuntimePart>& Parts,uint32 Hash,TArray<FVWVFeatureShapeRuntimeVoxel>& Out);
};
