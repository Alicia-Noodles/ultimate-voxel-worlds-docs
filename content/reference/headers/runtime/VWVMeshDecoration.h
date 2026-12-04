// Copyright 2026 ParallelBeamStudio. All Rights Reserved.
#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "VWVMeshDecoration.generated.h"

class UStaticMesh;
class UMaterialInterface;
class UVWVBlockDefinition;
class UVWVBiomeDefinition;
class UHierarchicalInstancedStaticMeshComponent;

USTRUCT(BlueprintType)
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVMeshDecorationVariant
{
	GENERATED_BODY()
	/** Static mesh used for this visual entry. Mesh bounds, collision and material support must suit the intended use. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mesh") TObjectPtr<UStaticMesh> Mesh=nullptr;
	/** Optional replacement for material slot zero. Other slots retain the mesh materials. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mesh") TObjectPtr<UMaterialInterface> MaterialOverride=nullptr;
	/** Relative selection weight among eligible alternatives. Higher values increase relative likelihood, not a guaranteed spawn count. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mesh", meta=(ClampMin="0")) float Weight=1;
};

/** Mesh rendering extension of voxel feature placement. Never changes voxel contents. */
UCLASS(BlueprintType)
class ULTIMATEVOXELWORLDSRUNTIME_API UVWVMeshDecorationPreset : public UPrimaryDataAsset
{
	GENERATED_BODY()
public:
	/** Stable name identifying this reusable mesh-decoration preset. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Decoration") FName DecorationId=NAME_None;
	/** Whether this entry participates in the system. Disabling it preserves its authored configuration. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Decoration") bool bEnabled=true;
	/** Author-facing explanation of this definition and its intended use. Does not affect gameplay rules. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Decoration", meta=(MultiLine=true)) FText Description;
	/** Weighted alternative shapes/meshes from which this part/preset selects deterministically. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Meshes", meta=(TitleProperty="Mesh")) TArray<FVWVMeshDecorationVariant> Variants;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Placement", meta=(DisplayName="Once Per Block (Centered)",ToolTip="Make one placement attempt per matching voxel, independent of face exposure, including covered blocks. Uses the existing top-center anchor plus Surface Offset. Density, variants, scale, rotation, underwater restrictions and chunk budget still apply; ignores face selection, per-face candidates and edge inset.")) bool bOncePerBlockCentered=false;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Placement", meta=(ClampMin="0",ClampMax="1",ToolTip="Chance per candidate on each eligible face; once per block in centered placement mode.")) float Density=0.6f;
	/** Number of seeded placement candidates evaluated per eligible voxel face; higher values increase placement work. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Placement", meta=(ClampMin="1",ClampMax="16",EditCondition="!bOncePerBlockCentered")) int32 CandidatesPerFace=2;
	/** Allow this decoration on upward-facing exposed block faces. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Placement", meta=(EditCondition="!bOncePerBlockCentered")) bool bPlaceOnTop=true;
	/** Allow this decoration on exposed side faces. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Placement", meta=(EditCondition="!bOncePerBlockCentered")) bool bPlaceOnSides=false;
	/** Allow this decoration on downward-facing exposed block faces. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Placement", meta=(EditCondition="!bOncePerBlockCentered")) bool bPlaceOnBottom=false;
	/** Permit decoration candidates on faces covered by generated fluid. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Placement") bool bAllowUnderwater=false;
	/** Additional seed salt for this feature. Change it to vary this feature without changing the whole world's seed. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Placement") int32 SeedOffset=0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Transform", meta=(ClampMin="0",ClampMax="0.49",EditCondition="!bOncePerBlockCentered",ToolTip="Inset from the voxel face edges as a fraction of its width. Centered per-block placement uses the exact face center instead.")) float EdgeInset=0.12f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Transform", meta=(ToolTip="Distance along the outward face normal, in cm before actor scaling.")) float SurfaceOffset=0.5f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Transform", meta=(ToolTip="Uniform random scale multiplier. Meshes should have their pivot at the attachment base and grow along local +Z.")) FVector2D ScaleRange=FVector2D(0.8,1.2);
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Transform", meta=(ToolTip="Scale authored meshes proportionally to Voxel Size / 100 cm.")) bool bScaleWithVoxelSize=true;
	/** Orient each placed decoration relative to its supporting face normal. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Transform") bool bAlignToFace=true;
	/** Apply deterministic random rotation around the supporting face normal. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Transform") bool bRandomRotation=true;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Rendering", meta=(ClampMin="0",ToolTip="Start of optional material fade, in Unreal world cm. Use PerInstanceFadeAmount in the material.")) int32 StartCullDistance=2500;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Rendering", meta=(ClampMin="1",ToolTip="Maximum instance visibility distance in Unreal world cm.")) int32 EndCullDistance=4500;
	/** Allow decoration instances using this preset to cast shadows. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Rendering") bool bCastShadow=false;
	/** Return the stable primary asset identity used by Unreal asset management; independent of transient voxel palette indices. */
	virtual FPrimaryAssetId GetPrimaryAssetId() const override;
};

/** An explicit biome replacement. An empty Presets list disables decorations for this block. */
USTRUCT(BlueprintType)
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVBlockDecorationOverride
{
	GENERATED_BODY()
	/** Block definition selected or placed by this rule/shape entry. The runtime converts it to the current world palette. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Decoration") TObjectPtr<UVWVBlockDefinition> Block=nullptr;
	/** Decoration presets applied to the associated block/biome rule. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Decoration") TArray<TObjectPtr<UVWVMeshDecorationPreset>> Presets;
};

/** Strong references are held only by the world actor, never read by generation workers. */
USTRUCT()
struct FVWVDecorationMeshResource
{
	GENERATED_BODY()
	/** Strong reference to the static mesh for this resolved decoration resource; workers refer to its resource index only. */
	UPROPERTY() TObjectPtr<UStaticMesh> Mesh=nullptr;
	/** Optional material override for the resolved decoration resource. Null retains the mesh default material. */
	UPROPERTY() TObjectPtr<UMaterialInterface> Material=nullptr;
	/** Near/far decoration cull distances in centimeters copied to the HISM component. */
	int32 StartCull=0,EndCull=0;
	/** Whether the resolved decoration resource casts shadows. */
	bool bShadow=false;
};

USTRUCT()
struct FVWVChunkDecorationComponents
{
	GENERATED_BODY()
	/** Strong references to the HISM components implementing one chunk decoration batches; freed or reconciled when that chunk changes/unloads. */
	UPROPERTY() TArray<TObjectPtr<UHierarchicalInstancedStaticMeshComponent>> Components;
};

struct FVWVDecorationRuntimeVariant { int32 Resource=INDEX_NONE; float Weight=0; };
struct FVWVDecorationRuntimePreset
{
	/** Stable per-preset seed salt for deterministic placement and variant choice. */
	uint32 Salt=0;
	/** Bit mask of eligible voxel face directions for face-attached placement. */
	uint8 Faces=0;
	/** Per-candidate acceptance probability, face-edge inset and attachment offset respectively. */
	float Density=0,Inset=0,Offset=0;
	/** Minimum and maximum uniform instance scale selected by deterministic placement. */
	FVector2D Scale=FVector2D(1,1);
	/** Maximum repeatable candidates per eligible voxel face. */
	int32 Candidates=1;
	/** Underwater eligibility, voxel-relative scaling, normal alignment, random rotation and once-per-block centered policy respectively. */
	bool bUnderwater=false,bScaleWithVoxel=true,bAlign=true,bRotate=true,bCentered=false;
	/** Weighted resolved mesh/material resource alternatives for this native preset. */
	TArray<FVWVDecorationRuntimeVariant> Variants;
};

/** Stable within a generation snapshot, independent of the HISM's swap-removal indices. */
struct FVWVDecorationInstanceKey
{
	/** High key bit distinguishing once-per-block placement from per-face candidates. */
	static constexpr uint32 CenteredBlockMask=0x80000000u;
	/** Stable world-voxel identity of this decoration candidate, independent of HISM instance order. */
	FIntVector Voxel=FIntVector::ZeroValue;
	/** Packed preset/face/candidate slot; high bit marks the once-per-block path. */
	uint32 Slot=0; // (preset * 6 + face) * 16 + candidate; high bit marks block-centered placement
	bool operator==(const FVWVDecorationInstanceKey& Other) const { return Voxel==Other.Voxel&&Slot==Other.Slot; }
	/** Hash the complete native identity/cache key consistently with its equality operator. */
	friend uint32 GetTypeHash(const FVWVDecorationInstanceKey& Key) { return HashCombine(GetTypeHash(Key.Voxel),Key.Slot); }
};

struct FVWVDecorationComponentState
{
	/** Index of this resource HISM in its chunk component array. */
	int32 ComponentIndex=INDEX_NONE;
	/** Mirrors HISM instance order, including RemoveAtSwap. */
	TArray<FVWVDecorationInstanceKey> Keys;
};

struct FVWVChunkDecorationBatch
{
	/** Resolved mesh/material render resource index for one placement batch. */
	int32 Resource=INDEX_NONE;
	/** Chunk-local instance transforms generated on workers for this resource. */
	TArray<FTransform> Transforms;
	/** Stable candidate keys parallel to the generated instance transforms. */
	TArray<FVWVDecorationInstanceKey> Keys;
};

/** Worker-safe placement snapshot shared by chunk meshing, previews, and tests. No UObject references. */
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVDecorationSnapshot
{
	/** Native placement policy and weighted variants for each resolved authored preset. */
	TArray<FVWVDecorationRuntimePreset> Presets;
	/** Default preset indices per runtime solid block palette index. */
	TArray<TArray<int32>> BlockPresets;
	/** Packed biome/block key to replacement preset list; an empty override disables decorations. */
	TMap<uint32,TArray<int32>> BiomeOverrides;
	TBitArray<> EligibleBlocks;
	/** Effective world seed and bounded maximum instances permitted per chunk. */
	int32 Seed=0,MaxInstances=2048;
	/** Plan deterministic instances on one exposed face using biome/fluid rules and the shared chunk instance budget. */
	void AddFace(FIntVector WorldVoxel,FIntVector ChunkOrigin,int32 Face,uint8 Block,int32 Biome,
		bool bUnderwater,float VoxelSize,TArray<FVWVChunkDecorationBatch>& Out,int32& InstanceCount,bool bBlockPlacement=false) const;
	/** Called once per matching voxel independently of face exposure; keeps the existing top-center anchor. */
	void AddBlock(FIntVector WorldVoxel,FIntVector ChunkOrigin,uint8 Block,int32 Biome,
		bool bUnderwater,float VoxelSize,TArray<FVWVChunkDecorationBatch>& Out,int32& InstanceCount) const;
	/** Resolve authored mesh/material resources and block/biome presets into immutable worker placement data on the game thread. */
	static TSharedPtr<const FVWVDecorationSnapshot,ESPMode::ThreadSafe> Build(
		const TArray<TObjectPtr<UVWVBlockDefinition>>& Blocks,const TArray<UVWVBiomeDefinition*>& Biomes,
		int32 Seed,int32 MaxInstances,TArray<FVWVDecorationMeshResource>& Resources);
};
