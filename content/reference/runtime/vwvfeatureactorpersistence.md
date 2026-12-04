# VWVFeatureActorPersistence

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVFeatureActorPersistence.h`

[Download exact header](../headers/runtime/VWVFeatureActorPersistence.h)

Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.

## IVWVFeatureActorPersistence::CaptureFeatureState { #ivwvfeatureactorpersistence-capturefeaturestate }

`FUNCTION` · source line 16

Return a game-owned SaveGame object holding contents/ownership/etc. Null means no custom state.

```cpp
USaveGame* CaptureFeatureState();
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintNativeEvent,BlueprintCallable,Category="Voxel Feature|Saving")
    ```

## IVWVFeatureActorPersistence::RestoreFeatureState { #ivwvfeatureactorpersistence-restorefeaturestate }

`FUNCTION` · source line 19

Restore the captured object after spawn; called on the authority only.

```cpp
void RestoreFeatureState(USaveGame* State);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintNativeEvent,BlueprintCallable,Category="Voxel Feature|Saving")
    ```

## Header declarations

The complete source includes native helpers and implementation details. Private declarations are not supported public API.

??? info "Expand source header"

    ```cpp
    // Copyright 2026 ParallelBeamStudio. All Rights Reserved.
    #pragma once
    #include "CoreMinimal.h"
    #include "UObject/Interface.h"
    #include "GameFramework/SaveGame.h"
    #include "VWVFeatureActorPersistence.generated.h"
    
    /** Optional adapter for bed/chest/custom actor state; no dependency on any gameplay plugin. */
    UINTERFACE(BlueprintType)
    class ULTIMATEVOXELWORLDSRUNTIME_API UVWVFeatureActorPersistence : public UInterface {GENERATED_BODY()};
    class ULTIMATEVOXELWORLDSRUNTIME_API IVWVFeatureActorPersistence
    {
        GENERATED_BODY()
    public:
        /** Return a game-owned SaveGame object holding contents/ownership/etc. Null means no custom state. */
        UFUNCTION(BlueprintNativeEvent,BlueprintCallable,Category="Voxel Feature|Saving") USaveGame* CaptureFeatureState();
        virtual USaveGame* CaptureFeatureState_Implementation();
        /** Restore the captured object after spawn; called on the authority only. */
        UFUNCTION(BlueprintNativeEvent,BlueprintCallable,Category="Voxel Feature|Saving") void RestoreFeatureState(USaveGame* State);
        virtual void RestoreFeatureState_Implementation(USaveGame* State);
    };
    ```
