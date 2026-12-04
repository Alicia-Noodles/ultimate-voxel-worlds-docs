# VWVPlayerEditPolicy

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVPlayerEditPolicy.h`

[Download exact header](../headers/runtime/VWVPlayerEditPolicy.h)

Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.

## IVWVPlayerEditPolicy::AllowPlayerVoxelEdit { #ivwvplayereditpolicy-allowplayervoxeledit }

`FUNCTION` · source line 18

Game-specific permission hook on the player or its components. Every provider must allow the edit. NewId is a stable block/fluid name (bFluid selects the kind); reject with false and set Reason. Core validation/application remain in the voxel plugin.

```cpp
bool AllowPlayerVoxelEdit(AVWVWorldActor* World,APawn* Player,FIntVector Cell,FName NewId,bool bFluid,FString& Reason) const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintNativeEvent,BlueprintCallable,Category="Voxel|Permissions")
    ```

## Header declarations

The complete source includes native helpers and implementation details. Private declarations are not supported public API.

??? info "Expand source header"

    ```cpp
    // Copyright 2026 ParallelBeamStudio. All Rights Reserved.
    #pragma once
    #include "CoreMinimal.h"
    #include "UObject/Interface.h"
    #include "VWVPlayerEditPolicy.generated.h"
    class APawn;
    class AVWVWorldActor;
    
    /** Optional game-specific permission providers on a player or its components.
     * Every provider must allow an edit. Core voxel code knows no inventory system. */
    UINTERFACE(BlueprintType)
    class ULTIMATEVOXELWORLDSRUNTIME_API UVWVPlayerEditPolicy : public UInterface { GENERATED_BODY() };
    class ULTIMATEVOXELWORLDSRUNTIME_API IVWVPlayerEditPolicy
    {
        GENERATED_BODY()
    public:
        /** Game-specific permission hook on the player or its components. Every provider must allow the edit. NewId is a stable block/fluid name (bFluid selects the kind); reject with false and set Reason. Core validation/application remain in the voxel plugin. */
        UFUNCTION(BlueprintNativeEvent,BlueprintCallable,Category="Voxel|Permissions")
        bool AllowPlayerVoxelEdit(AVWVWorldActor* World,APawn* Player,FIntVector Cell,FName NewId,bool bFluid,FString& Reason) const;
    };
    ```
