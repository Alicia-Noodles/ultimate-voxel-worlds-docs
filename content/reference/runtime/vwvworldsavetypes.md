# VWVWorldSaveTypes

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVWorldSaveTypes.h`

[Download exact header](../headers/runtime/VWVWorldSaveTypes.h)

Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.

## FVWVVoxelSaveRecord { #fvwvvoxelsaverecord }

`STRUCT` · source line 9

Overrides for one modified world voxel, never a generated chunk or mesh.
Presence flags distinguish untouched fields from explicit Air/empty fluid.

```cpp
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVVoxelSaveRecord;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT(BlueprintType)
    ```

## FVWVVoxelSaveRecord::WorldVoxel { #fvwvvoxelsaverecord-worldvoxel }

`PROPERTY` · source line 14

Cell coordinate in the voxel world's integer grid, not a position in centimeters.

```cpp
FIntVector WorldVoxel=FIntVector::ZeroValue;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Voxel")
    ```

## FVWVVoxelSaveRecord::bHasBlockOverride { #fvwvvoxelsaverecord-bhasblockoverride }

`PROPERTY` · source line 16

This record explicitly overrides the procedural block, including an intentional Air override.

```cpp
bool bHasBlockOverride=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Voxel")
    ```

## FVWVVoxelSaveRecord::BlockId { #fvwvvoxelsaverecord-blockid }

`PROPERTY` · source line 18

Stable voxel block name. Use a registered block definition ID, not a transient palette index.

```cpp
FName BlockId=TEXT("Air");
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Voxel")
    ```

## FVWVVoxelSaveRecord::bHasFluidOverride { #fvwvvoxelsaverecord-bhasfluidoverride }

`PROPERTY` · source line 20

This record explicitly overrides the procedural fluid, including an intentional dry/empty override.

```cpp
bool bHasFluidOverride=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Voxel")
    ```

## FVWVVoxelSaveRecord::FluidId { #fvwvvoxelsaverecord-fluidid }

`PROPERTY` · source line 22

None with HasFluidOverride=true records an explicitly cleared fluid cell.

```cpp
FName FluidId=NAME_None;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Voxel")
    ```

## FVWVVoxelSaveRecord::FluidLevel { #fvwvvoxelsaverecord-fluidlevel }

`PROPERTY` · source line 24

Saved cell fill level from zero to fifteen, independent of the solid block override.

```cpp
uint8 FluidLevel=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Voxel",meta=(ClampMin="0",ClampMax="15"))
    ```

## FVWVVoxelSaveRecord::bFluidSource { #fvwvvoxelsaverecord-bfluidsource }

`PROPERTY` · source line 26

Whether the saved fluid override represents a source cell.

```cpp
bool bFluidSource=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Voxel")
    ```

## FVWVVoxelSaveRecord::FluidDirection { #fvwvvoxelsaverecord-fluiddirection }

`PROPERTY` · source line 28

0..5: +X,-X,+Y,-Y,+Z,-Z; 6: ocean reservoir; 7: stationary.

```cpp
uint8 FluidDirection=7;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Voxel",meta=(ClampMin="0",ClampMax="7"))
    ```

## FVWVVoxelSaveRecord::Revision { #fvwvvoxelsaverecord-revision }

`PROPERTY` · source line 30

Acknowledgement token within this actor's edit history, not a wall-clock time or network revision.

```cpp
int64 Revision=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,SaveGame,Category="Voxel")
    ```

## FVWVFeatureActorSaveRecord { #fvwvfeatureactorsaverecord }

`STRUCT` · source line 34

Saved state/tombstone for one deterministic generated actor; no actor UObject references.

```cpp
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVFeatureActorSaveRecord;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT(BlueprintType)
    ```

## FVWVFeatureActorSaveRecord::PlacementId { #fvwvfeatureactorsaverecord-placementid }

`PROPERTY` · source line 39

Stable deterministic identity; does not depend on chunk load order or actor object names.

```cpp
FGuid PlacementId;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Actor")
    ```

## FVWVFeatureActorSaveRecord::bDestroyed { #fvwvfeatureactorsaverecord-bdestroyed }

`PROPERTY` · source line 41

Permanent removal of this placement. Streaming unload never sets this flag.

```cpp
bool bDestroyed=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Actor")
    ```

## FVWVFeatureActorSaveRecord::State { #fvwvfeatureactorsaverecord-state }

`PROPERTY` · source line 43

Optional game-defined SaveGame payload supplied by the actor persistence interface.

```cpp
TArray<uint8> State;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Actor")
    ```

## FVWVFeatureActorSaveRecord::Revision { #fvwvfeatureactorsaverecord-revision }

`PROPERTY` · source line 45

Local acknowledgement revision; newer mutations survive completion of an older save request.

```cpp
int64 Revision=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,SaveGame,Category="Actor")
    ```

## FVWVWorldSaveBatch { #fvwvworldsavebatch }

`STRUCT` · source line 50

A bounded upsert batch for a game-owned save backend. Contains no UObject
references, runtime palette indices, chunk arrays or procedural mesh data.

```cpp
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVWorldSaveBatch;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT(BlueprintType)
    ```

## FVWVWorldSaveBatch::FormatVersion { #fvwvworldsavebatch-formatversion }

`PROPERTY` · source line 57

Version of the voxel save record format. Restore must use compatible data or an explicit migration.

```cpp
int32 FormatVersion=CurrentFormatVersion;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Save")
    ```

## FVWVWorldSaveBatch::WorldId { #fvwvworldsavebatch-worldid }

`PROPERTY` · source line 59

Stable identity of the world whose edits this save batch contains; supplied by host persistence policy.

```cpp
FName WorldId=TEXT("World");
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Save")
    ```

## FVWVWorldSaveBatch::WorldSeed { #fvwvworldsavebatch-worldseed }

`PROPERTY` · source line 61

Seed used to make procedural results repeatable. The effective seed must agree across generation, networking and saves.

```cpp
int32 WorldSeed=1337;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Save")
    ```

## FVWVWorldSaveBatch::RequestId { #fvwvworldsavebatch-requestid }

`PROPERTY` · source line 63

GUID identifying this captured save batch. Pass this exact ID to Complete World Changes Save after writing succeeds or fails; it is not a per-voxel revision or a network request ID.

```cpp
FGuid RequestId;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,SaveGame,Category="Save")
    ```

## FVWVWorldSaveBatch::Changes { #fvwvworldsavebatch-changes }

`PROPERTY` · source line 65

Voxel block/fluid edit changes captured in this save batch for the host to persist and acknowledge.

```cpp
TArray<FVWVVoxelSaveRecord> Changes;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Save")
    ```

## FVWVWorldSaveBatch::ActorChanges { #fvwvworldsavebatch-actorchanges }

`PROPERTY` · source line 67

Upsert by PlacementId alongside voxel changes; retain destruction tombstones permanently.

```cpp
TArray<FVWVFeatureActorSaveRecord> ActorChanges;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Save")
    ```

## Header declarations

The complete source includes native helpers and implementation details. Private declarations are not supported public API.

??? info "Expand source header"

    ```cpp
    // Copyright 2026 ParallelBeamStudio. All Rights Reserved.
    #pragma once
    
    #include "CoreMinimal.h"
    #include "VWVWorldSaveTypes.generated.h"
    
    /** Overrides for one modified world voxel, never a generated chunk or mesh.
     * Presence flags distinguish untouched fields from explicit Air/empty fluid. */
    USTRUCT(BlueprintType)
    struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVVoxelSaveRecord
    {
    	GENERATED_BODY()
    	/** Cell coordinate in the voxel world's integer grid, not a position in centimeters. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Voxel") FIntVector WorldVoxel=FIntVector::ZeroValue;
    	/** This record explicitly overrides the procedural block, including an intentional Air override. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Voxel") bool bHasBlockOverride=false;
    	/** Stable voxel block name. Use a registered block definition ID, not a transient palette index. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Voxel") FName BlockId=TEXT("Air");
    	/** This record explicitly overrides the procedural fluid, including an intentional dry/empty override. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Voxel") bool bHasFluidOverride=false;
    	/** None with HasFluidOverride=true records an explicitly cleared fluid cell. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Voxel") FName FluidId=NAME_None;
    	/** Saved cell fill level from zero to fifteen, independent of the solid block override. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Voxel",meta=(ClampMin="0",ClampMax="15")) uint8 FluidLevel=0;
    	/** Whether the saved fluid override represents a source cell. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Voxel") bool bFluidSource=false;
    	/** 0..5: +X,-X,+Y,-Y,+Z,-Z; 6: ocean reservoir; 7: stationary. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Voxel",meta=(ClampMin="0",ClampMax="7")) uint8 FluidDirection=7;
    	/** Acknowledgement token within this actor's edit history, not a wall-clock time or network revision. */
    	UPROPERTY(BlueprintReadOnly,SaveGame,Category="Voxel") int64 Revision=0;
    };
    
    /** Saved state/tombstone for one deterministic generated actor; no actor UObject references. */
    USTRUCT(BlueprintType)
    struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVFeatureActorSaveRecord
    {
        GENERATED_BODY()
        /** Stable deterministic identity; does not depend on chunk load order or actor object names. */
        UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Actor") FGuid PlacementId;
        /** Permanent removal of this placement. Streaming unload never sets this flag. */
        UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Actor") bool bDestroyed=false;
        /** Optional game-defined SaveGame payload supplied by the actor persistence interface. */
        UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Actor") TArray<uint8> State;
        /** Local acknowledgement revision; newer mutations survive completion of an older save request. */
        UPROPERTY(BlueprintReadOnly,SaveGame,Category="Actor") int64 Revision=0;
    };
    
    /** A bounded upsert batch for a game-owned save backend. Contains no UObject
     * references, runtime palette indices, chunk arrays or procedural mesh data. */
    USTRUCT(BlueprintType)
    struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVWorldSaveBatch
    {
    	GENERATED_BODY()
    	/** Current sparse voxel save contract version; restore rejects incompatible formats without an explicit migration. */
    	static constexpr int32 CurrentFormatVersion=2;
    	/** Version of the voxel save record format. Restore must use compatible data or an explicit migration. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Save") int32 FormatVersion=CurrentFormatVersion;
    	/** Stable identity of the world whose edits this save batch contains; supplied by host persistence policy. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Save") FName WorldId=TEXT("World");
    	/** Seed used to make procedural results repeatable. The effective seed must agree across generation, networking and saves. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Save") int32 WorldSeed=1337;
    	/** GUID identifying this captured save batch. Pass this exact ID to Complete World Changes Save after writing succeeds or fails; it is not a per-voxel revision or a network request ID. */
    	UPROPERTY(BlueprintReadOnly,SaveGame,Category="Save") FGuid RequestId;
    	/** Voxel block/fluid edit changes captured in this save batch for the host to persist and acknowledge. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Save") TArray<FVWVVoxelSaveRecord> Changes;
        /** Upsert by PlacementId alongside voxel changes; retain destruction tombstones permanently. */
        UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Save") TArray<FVWVFeatureActorSaveRecord> ActorChanges;
    };
    ```
