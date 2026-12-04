# VWVNetworkTypes

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVNetworkTypes.h`

[Download exact header](../headers/runtime/VWVNetworkTypes.h)

Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.

## FVWVNetworkWorldState { #fvwvnetworkworldstate }

`STRUCT` · source line 10

Only the seed is generation configuration. GenerationId rejects stale jobs,
edit requests and packets belonging to a previous incarnation of the world.

```cpp
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVNetworkWorldState;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT(BlueprintType)
    ```

## FVWVNetworkWorldState::Seed { #fvwvnetworkworldstate-seed }

`PROPERTY` · source line 15

Authoritative world seed carried by the network world state.

```cpp
int32 Seed=1337;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Networking")
    ```

## FVWVNetworkWorldState::GenerationId { #fvwvnetworkworldstate-generationid }

`PROPERTY` · source line 17

Unique identity of this generated world instance. Requests from another generation must not modify this one.

```cpp
FGuid GenerationId;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Networking")
    ```

## FVWVNetworkBlockState { #fvwvnetworkblockstate }

`STRUCT` · source line 21

Reuses sparse override fields, but keeps network ordering separate from save acknowledgement.

```cpp
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVNetworkBlockState;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT()
    ```

## FVWVNetworkBlockState::Cell { #fvwvnetworkblockstate-cell }

`PROPERTY` · source line 26

BlockId also supplies the resolved block for a correction without a persistent override.

```cpp
FVWVVoxelSaveRecord Cell;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY()
    ```

## FVWVNetworkBlockState::NetworkRevision { #fvwvnetworkblockstate-networkrevision }

`PROPERTY` · source line 28

Server-assigned monotonic edit ordering for this cell state. Independent of disk-save acknowledgement revisions and compared only within the matching generation.

```cpp
int64 NetworkRevision=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY()
    ```

## FVWVBlockEditResult { #fvwvblockeditresult }

`STRUCT` · source line 31

No source description is supplied. Consult the declaration and implementation before use.

```cpp
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVBlockEditResult;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT(BlueprintType)
    ```

## FVWVBlockEditResult::RequestId { #fvwvblockeditresult-requestid }

`PROPERTY` · source line 36

Positive request sequence assigned by the owning edit component and echoed by the server. Zero means no request was admitted; stale or reused IDs are rejected by server validation.

```cpp
int32 RequestId=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Networking")
    ```

## FVWVBlockEditResult::WorldVoxel { #fvwvblockeditresult-worldvoxel }

`PROPERTY` · source line 38

Cell coordinate in the voxel world's integer grid, not a position in centimeters.

```cpp
FIntVector WorldVoxel=FIntVector::ZeroValue;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Networking")
    ```

## FVWVBlockEditResult::bAccepted { #fvwvblockeditresult-baccepted }

`PROPERTY` · source line 40

Whether the server accepted the requested world edit.

```cpp
bool bAccepted=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Networking")
    ```

## FVWVBlockEditResult::bWasPredicted { #fvwvblockeditresult-bwaspredicted }

`PROPERTY` · source line 42

Whether the owning client previewed this request before its authoritative result arrived.

```cpp
bool bWasPredicted=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Networking")
    ```

## FVWVBlockEditResult::Reason { #fvwvblockeditresult-reason }

`PROPERTY` · source line 44

Human-readable reason for an edit rejection or synchronization failure.

```cpp
FString Reason;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Voxel World|Networking")
    ```

## Header declarations

The complete source includes native helpers and implementation details. Private declarations are not supported public API.

??? info "Expand source header"

    ```cpp
    // Copyright 2026 ParallelBeamStudio. All Rights Reserved.
    #pragma once
    
    #include "CoreMinimal.h"
    #include "VWVWorldSaveTypes.h"
    #include "VWVNetworkTypes.generated.h"
    
    /** Only the seed is generation configuration. GenerationId rejects stale jobs,
     * edit requests and packets belonging to a previous incarnation of the world. */
    USTRUCT(BlueprintType)
    struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVNetworkWorldState
    {
    	GENERATED_BODY()
    	/** Authoritative world seed carried by the network world state. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Networking") int32 Seed=1337;
    	/** Unique identity of this generated world instance. Requests from another generation must not modify this one. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Networking") FGuid GenerationId;
    };
    
    /** Reuses sparse override fields, but keeps network ordering separate from save acknowledgement. */
    USTRUCT()
    struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVNetworkBlockState
    {
    	GENERATED_BODY()
    	/** BlockId also supplies the resolved block for a correction without a persistent override. */
    	UPROPERTY() FVWVVoxelSaveRecord Cell;
    	/** Server-assigned monotonic edit ordering for this cell state. Independent of disk-save acknowledgement revisions and compared only within the matching generation. */
    	UPROPERTY() int64 NetworkRevision=0;
    };
    
    USTRUCT(BlueprintType)
    struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVBlockEditResult
    {
    	GENERATED_BODY()
    	/** Positive request sequence assigned by the owning edit component and echoed by the server. Zero means no request was admitted; stale or reused IDs are rejected by server validation. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Networking") int32 RequestId=0;
    	/** Cell coordinate in the voxel world's integer grid, not a position in centimeters. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Networking") FIntVector WorldVoxel=FIntVector::ZeroValue;
    	/** Whether the server accepted the requested world edit. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Networking") bool bAccepted=false;
    	/** Whether the owning client previewed this request before its authoritative result arrived. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Networking") bool bWasPredicted=false;
    	/** Human-readable reason for an edit rejection or synchronization failure. */
    	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Networking") FString Reason;
    };
    
    struct FVWVClientBlockPrediction
    {
    	/** Monotonic owning-client request sequence whose block preview is active. */
    	int32 RequestId=0;
    	/** Stable block name temporarily shown for the unconfirmed local intent. */
    	FName PredictedBlock;
    	/** Latest known server block name to restore when prediction ends/rejects. */
    	FName AuthoritativeBlock;
    };
    
    struct FVWVNetworkJournalEntry
    {
    	/** Authoritative generation-local network revision of this journal event. */
    	int64 Revision=0;
    	/** Index into the world authoritative edit-record array for this journal event. */
    	int32 StateIndex=INDEX_NONE;
    };
    ```
