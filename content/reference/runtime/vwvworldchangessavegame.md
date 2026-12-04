# VWVWorldChangesSaveGame

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVWorldChangesSaveGame.h`

[Download exact header](../headers/runtime/VWVWorldChangesSaveGame.h)

Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.

## UVWVWorldChangesSaveGame { #uvwvworldchangessavegame }

`CLASS` · source line 7

Optional standard SaveGame container for sparse voxel and generated actor changes.

```cpp
class ULTIMATEVOXELWORLDSRUNTIME_API UVWVWorldChangesSaveGame : public USaveGame;
```

??? info "Unreal metadata"

    ```cpp
    UCLASS(BlueprintType)
    ```

## UVWVWorldChangesSaveGame::Data { #uvwvworldchangessavegame-data }

`PROPERTY` · source line 13

Complete sparse voxel/fluid overrides and actor records for this world identity and seed.

```cpp
FVWVWorldSaveBatch Data;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadWrite,SaveGame,Category="World")
    ```

## Header declarations

The complete source includes native helpers and implementation details. Private declarations are not supported public API.

??? info "Expand source header"

    ```cpp
    // Copyright 2026 ParallelBeamStudio. All Rights Reserved.
    #pragma once
    #include "GameFramework/SaveGame.h"
    #include "VWVWorldSaveTypes.h"
    #include "VWVWorldChangesSaveGame.generated.h"
    /** Optional standard SaveGame container for sparse voxel and generated actor changes. */
    UCLASS(BlueprintType)
    class ULTIMATEVOXELWORLDSRUNTIME_API UVWVWorldChangesSaveGame : public USaveGame
    {
        GENERATED_BODY()
    public:
        /** Complete sparse voxel/fluid overrides and actor records for this world identity and seed. */
        UPROPERTY(BlueprintReadWrite,SaveGame,Category="World") FVWVWorldSaveBatch Data;
    };
    ```
