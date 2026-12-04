# VWVBlockDefinition

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVBlockDefinition.h`

[Download exact header](../headers/runtime/VWVBlockDefinition.h)

Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.

## UVWVBlockDefinition { #uvwvblockdefinition }

`CLASS` · source line 11

No source description is supplied. Consult the declaration and implementation before use.

```cpp
class ULTIMATEVOXELWORLDSRUNTIME_API UVWVBlockDefinition : public UPrimaryDataAsset;
```

??? info "Unreal metadata"

    ```cpp
    UCLASS(BlueprintType)
    ```

## UVWVBlockDefinition::BlockId { #uvwvblockdefinition-blockid }

`PROPERTY` · source line 17

Stable voxel block name. Use a registered block definition ID, not a transient palette index.

```cpp
FName BlockId=TEXT("Stone");
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Block")
    ```

## UVWVBlockDefinition::DisplayName { #uvwvblockdefinition-displayname }

`PROPERTY` · source line 19

Human-readable label shown to creators or players; does not change the stable identity used by rules and saves.

```cpp
FText DisplayName;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Block")
    ```

## UVWVBlockDefinition::bSolid { #uvwvblockdefinition-bsolid }

`PROPERTY` · source line 21

Treat this block as solid when generating terrain/surface relationships and testing solid support.

```cpp
bool bSolid=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Block")
    ```

## UVWVBlockDefinition::bCollision { #uvwvblockdefinition-bcollision }

`PROPERTY` · source line 23

Include this block's geometry in voxel collision; independent of its visible material.

```cpp
bool bCollision=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Block")
    ```

## UVWVBlockDefinition::Material { #uvwvblockdefinition-material }

`PROPERTY` · source line 25

Fallback material for block faces that do not have a per-face material override.

```cpp
TObjectPtr<UMaterialInterface> Material=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Material")
    ```

## UVWVBlockDefinition::TopMaterial { #uvwvblockdefinition-topmaterial }

`PROPERTY` · source line 27

Material override for upward-facing faces. When unset, uses SideMaterial if assigned, then Material.

```cpp
TObjectPtr<UMaterialInterface> TopMaterial=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Material")
    ```

## UVWVBlockDefinition::SideMaterial { #uvwvblockdefinition-sidematerial }

`PROPERTY` · source line 29

Material override for side-facing block faces; unset falls back to Material.

```cpp
TObjectPtr<UMaterialInterface> SideMaterial=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Material")
    ```

## UVWVBlockDefinition::BottomMaterial { #uvwvblockdefinition-bottommaterial }

`PROPERTY` · source line 31

Material override for downward-facing faces. When unset, uses SideMaterial if assigned, then Material.

```cpp
TObjectPtr<UMaterialInterface> BottomMaterial=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Material")
    ```

## UVWVBlockDefinition::bAllowGreedyMeshing { #uvwvblockdefinition-ballowgreedymeshing }

`PROPERTY` · source line 32

Merge compatible exposed faces when world greedy meshing is enabled. UVs repeat once per voxel; disable for materials requiring a separate 0..1 UV island per block.

```cpp
bool bAllowGreedyMeshing=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Material",meta=(ToolTip="Merge compatible exposed faces when world greedy meshing is enabled. UVs repeat once per voxel; disable for materials requiring a separate 0..1 UV island per block."))
    ```

## UVWVBlockDefinition::Decorations { #uvwvblockdefinition-decorations }

`PROPERTY` · source line 33

HISM grass, leaves, pebbles and other non-colliding mesh details on this block's exposed faces. Biomes may override this list. Regenerate after changing.

```cpp
TArray<TObjectPtr<UVWVMeshDecorationPreset>> Decorations;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Features|Mesh Decorations",meta=(ToolTip="HISM grass, leaves, pebbles and other non-colliding mesh details on this block's exposed faces. Biomes may override this list. Regenerate after changing."))
    ```

## Header declarations

The complete source includes native helpers and implementation details. Private declarations are not supported public API.

??? info "Expand source header"

    ```cpp
    // Copyright 2026 ParallelBeamStudio. All Rights Reserved.
    #pragma once
    
    #include "CoreMinimal.h"
    #include "Engine/DataAsset.h"
    #include "VWVBlockDefinition.generated.h"
    
    class UMaterialInterface;
    class UVWVMeshDecorationPreset;
    
    UCLASS(BlueprintType)
    class ULTIMATEVOXELWORLDSRUNTIME_API UVWVBlockDefinition : public UPrimaryDataAsset
    {
    	GENERATED_BODY()
    public:
    	/** Stable voxel block name. Use a registered block definition ID, not a transient palette index. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Block") FName BlockId=TEXT("Stone");
    	/** Human-readable label shown to creators or players; does not change the stable identity used by rules and saves. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Block") FText DisplayName;
    	/** Treat this block as solid when generating terrain/surface relationships and testing solid support. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Block") bool bSolid=true;
    	/** Include this block's geometry in voxel collision; independent of its visible material. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Block") bool bCollision=true;
    	/** Fallback material for block faces that do not have a per-face material override. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Material") TObjectPtr<UMaterialInterface> Material=nullptr;
    	/** Material override for upward-facing faces. When unset, uses SideMaterial if assigned, then Material. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Material") TObjectPtr<UMaterialInterface> TopMaterial=nullptr;
    	/** Material override for side-facing block faces; unset falls back to Material. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Material") TObjectPtr<UMaterialInterface> SideMaterial=nullptr;
    	/** Material override for downward-facing faces. When unset, uses SideMaterial if assigned, then Material. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Material") TObjectPtr<UMaterialInterface> BottomMaterial=nullptr;
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Material",meta=(ToolTip="Merge compatible exposed faces when world greedy meshing is enabled. UVs repeat once per voxel; disable for materials requiring a separate 0..1 UV island per block.")) bool bAllowGreedyMeshing=true;
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Features|Mesh Decorations",meta=(ToolTip="HISM grass, leaves, pebbles and other non-colliding mesh details on this block's exposed faces. Biomes may override this list. Regenerate after changing.")) TArray<TObjectPtr<UVWVMeshDecorationPreset>> Decorations;
    	/** Resolve top (0), side (1) or bottom (2) material. Missing top/bottom overrides fall back through SideMaterial then Material. */
    	UMaterialInterface* GetMaterialForFace(int32 FaceOrientation) const;
    	/** Return the stable primary asset identity used by Unreal asset management; independent of transient voxel palette indices. */
    	virtual FPrimaryAssetId GetPrimaryAssetId() const override;
    };
    ```
