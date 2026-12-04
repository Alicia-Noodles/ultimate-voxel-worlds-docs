# VWVFeatureShapeAsset

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVFeatureShapeAsset.h`

[Download exact header](../headers/runtime/VWVFeatureShapeAsset.h)

Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.

## EVWVFeaturePartSurfaceMode { #evwvfeaturepartsurfacemode }

`ENUM` · source line 12

Surface placement of one reusable structure part; cave attachments keep authored offsets.

```cpp
enum class EVWVFeaturePartSurfaceMode : uint8 { Authored, RigidToSurface, ConformColumns };
```

??? info "Unreal metadata"

    ```cpp
    UENUM(BlueprintType)
    ```

## EVWVFeatureAttachment { #evwvfeatureattachment }

`ENUM` · source line 15

No source description is supplied. Consult the declaration and implementation before use.

```cpp
enum class EVWVFeatureAttachment : uint8 { Surface, CaveFloor, CaveCeiling, CaveWall, UndergroundChamber };
```

??? info "Unreal metadata"

    ```cpp
    UENUM(BlueprintType)
    ```

## FVWVFeatureShapeActor { #fvwvfeatureshapeactor }

`STRUCT` · source line 19

One interactive actor authored alongside voxel blocks; offsets use voxel units.

```cpp
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVFeatureShapeActor;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT(BlueprintType)
    ```

## FVWVFeatureShapeActor::EntryId { #fvwvfeatureshapeactor-entryid }

`PROPERTY` · source line 24

Persistent identity of this entry. Keep stable when moving or changing its class.

```cpp
FGuid EntryId=FGuid::NewGuid();
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Actor",meta=(IgnoreForMemberInitializationTest))
    ```

## FVWVFeatureShapeActor::ActorClass { #fvwvfeatureshapeactor-actorclass }

`PROPERTY` · source line 26

Actor Blueprint/class to spawn on the authority. Enable replication on the class for multiplayer.

```cpp
TSoftClassPtr<AActor> ActorClass;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Actor")
    ```

## FVWVFeatureShapeActor::LocalTransform { #fvwvfeatureshapeactor-localtransform }

`PROPERTY` · source line 28

Translation in voxel units; rotation and scale are relative to the feature attachment.

```cpp
FTransform LocalTransform;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Actor")
    ```

## FVWVFeatureShapeActor::TerrainRadius { #fvwvfeatureshapeactor-terrainradius }

`PROPERTY` · source line 30

Half extent in voxels whose chunks must finish terrain/collision before spawning.

```cpp
FIntVector TerrainRadius=FIntVector(1);
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Actor",meta=(ClampMin="0"))
    ```

## FVWVFeatureShapeVoxel { #fvwvfeatureshapevoxel }

`STRUCT` · source line 46

No source description is supplied. Consult the declaration and implementation before use.

```cpp
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVFeatureShapeVoxel;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT(BlueprintType)
    ```

## FVWVFeatureShapeVoxel::Offset { #fvwvfeatureshapevoxel-offset }

`PROPERTY` · source line 50

Offset in voxels from the feature's surface anchor.

```cpp
FIntVector Offset = FIntVector::ZeroValue;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Shape", meta=(ToolTip="Offset in voxels from the feature's surface anchor."))
    ```

## FVWVFeatureShapeVoxel::Block { #fvwvfeatureshapevoxel-block }

`PROPERTY` · source line 52

Block definition selected or placed by this rule/shape entry. The runtime converts it to the current world palette.

```cpp
TObjectPtr<UVWVBlockDefinition> Block = nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Shape")
    ```

## FVWVFeatureShapeVariant { #fvwvfeatureshapevariant }

`STRUCT` · source line 55

No source description is supplied. Consult the declaration and implementation before use.

```cpp
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVFeatureShapeVariant;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT(BlueprintType)
    ```

## FVWVFeatureShapeVariant::VariantId { #fvwvfeatureshapevariant-variantid }

`PROPERTY` · source line 60

Author-facing name of this shape variant; variants compete by their selection weight.

```cpp
FName VariantId = NAME_None;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Variant")
    ```

## FVWVFeatureShapeVariant::Weight { #fvwvfeatureshapevariant-weight }

`PROPERTY` · source line 62

Relative selection weight among eligible alternatives. Higher values increase relative likelihood, not a guaranteed spawn count.

```cpp
float Weight = 1.0f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Variant", meta=(ClampMin="0"))
    ```

## FVWVFeatureShapeVariant::Voxels { #fvwvfeatureshapevariant-voxels }

`PROPERTY` · source line 64

Authored relative voxel offsets and block definitions that make up this shape variant.

```cpp
TArray<FVWVFeatureShapeVoxel> Voxels;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Variant", meta=(TitleProperty="Offset"))
    ```

## FVWVFeatureShapeVariant::Actors { #fvwvfeatureshapevariant-actors }

`PROPERTY` · source line 66

Interactive furniture/props selected with this same voxel variation.

```cpp
TArray<FVWVFeatureShapeActor> Actors;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Variant",meta=(TitleProperty="ActorClass"))
    ```

## FVWVFeatureShapePart { #fvwvfeatureshapepart }

`STRUCT` · source line 69

No source description is supplied. Consult the declaration and implementation before use.

```cpp
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVFeatureShapePart;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT(BlueprintType)
    ```

## FVWVFeatureShapePart::PartId { #fvwvfeatureshapepart-partid }

`PROPERTY` · source line 74

Name of an independently varied feature-shape part, such as trunk or canopy.

```cpp
FName PartId = NAME_None;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Part")
    ```

## FVWVFeatureShapePart::SurfaceMode { #fvwvfeatureshapepart-surfacemode }

`PROPERTY` · source line 76

Authored keeps the shared feature height. Rigid To Surface keeps a building level above its own highest support. Conform Columns follows terrain per XY column, suitable for paths. Surface attachments only.

```cpp
EVWVFeaturePartSurfaceMode SurfaceMode=EVWVFeaturePartSurfaceMode::Authored;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Surface Placement")
    ```

## FVWVFeatureShapePart::SurfaceAnchor { #fvwvfeatureshapepart-surfaceanchor }

`PROPERTY` · source line 78

Voxel XY offset of the part's ground anchor; used when the part contains actors without voxel supports.

```cpp
FIntPoint SurfaceAnchor=FIntPoint::ZeroValue;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Surface Placement")
    ```

## FVWVFeatureShapePart::bOptionalSurfacePart { #fvwvfeatureshapepart-boptionalsurfacepart }

`PROPERTY` · source line 80

Skip this terrain-adaptive part if its local plot fails placement rules, instead of rejecting the entire feature.

```cpp
bool bOptionalSurfacePart=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Surface Placement")
    ```

## FVWVFeatureShapePart::bCountForSurfaceMinimum { #fvwvfeatureshapepart-bcountforsurfaceminimum }

`PROPERTY` · source line 82

Count this accepted part toward the shape's minimum surface-part count, for example one cottage.

```cpp
bool bCountForSurfaceMinimum=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Surface Placement")
    ```

## FVWVFeatureShapePart::bReplaceTerrain { #fvwvfeatureshapepart-breplaceterrain }

`PROPERTY` · source line 84

Allow this surface part to replace procedural blocks, for example a path at voxel Z=-1. Saved player edits still apply afterward. Off preserves air-only placement.

```cpp
bool bReplaceTerrain=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Surface Placement")
    ```

## FVWVFeatureShapePart::Variants { #fvwvfeatureshapepart-variants }

`PROPERTY` · source line 86

Weighted alternative shapes/meshes from which this part/preset selects deterministically.

```cpp
TArray<FVWVFeatureShapeVariant> Variants;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Part", meta=(TitleProperty="VariantId"))
    ```

## UVWVFeatureShapeAsset { #uvwvfeatureshapeasset }

`CLASS` · source line 118

No source description is supplied. Consult the declaration and implementation before use.

```cpp
class ULTIMATEVOXELWORLDSRUNTIME_API UVWVFeatureShapeAsset : public UPrimaryDataAsset;
```

??? info "Unreal metadata"

    ```cpp
    UCLASS(BlueprintType)
    ```

## UVWVFeatureShapeAsset::ShapeId { #uvwvfeatureshapeasset-shapeid }

`PROPERTY` · source line 124

Stable name of this reusable multipart feature shape.

```cpp
FName ShapeId = NAME_None;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Shape")
    ```

## UVWVFeatureShapeAsset::PersistentShapeId { #uvwvfeatureshapeasset-persistentshapeid }

`PROPERTY` · source line 126

Persistent asset identity used for generated actors. Save the asset after adding actor entries.

```cpp
FGuid PersistentShapeId=FGuid::NewGuid();
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(VisibleAnywhere,Category="Shape")
    ```

## UVWVFeatureShapeAsset::Description { #uvwvfeatureshapeasset-description }

`PROPERTY` · source line 128

Author-facing explanation of this definition and its intended use. Does not affect gameplay rules.

```cpp
FText Description;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Shape", meta=(MultiLine=true))
    ```

## UVWVFeatureShapeAsset::bFillGroundGaps { #uvwvfeatureshapeasset-bfillgroundgaps }

`PROPERTY` · source line 129

Fill empty vertical gaps only beneath blocks in the shape's lowest authored layer, down to the terrain surface. Blocks above this base layer, such as leaves, do not create supports.

```cpp
bool bFillGroundGaps = false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Shape", meta=(ToolTip="Fill empty vertical gaps only beneath blocks in the shape's lowest authored layer, down to the terrain surface. Blocks above this base layer, such as leaves, do not create supports."))
    ```

## UVWVFeatureShapeAsset::Parts { #uvwvfeatureshapeasset-parts }

`PROPERTY` · source line 131

Independently selected feature parts whose chosen voxel variants combine into the final shape.

```cpp
TArray<FVWVFeatureShapePart> Parts;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Parts", meta=(TitleProperty="PartId"))
    ```

## UVWVFeatureShapeAsset::MinimumAcceptedSurfaceParts { #uvwvfeatureshapeasset-minimumacceptedsurfaceparts }

`PROPERTY` · source line 133

Reject a surface feature if fewer counted parts fit their local plots. Zero disables the minimum; uncounted paths/props do not satisfy it.

```cpp
int32 MinimumAcceptedSurfaceParts=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Surface Placement", meta=(ClampMin="0"))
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
    ```
