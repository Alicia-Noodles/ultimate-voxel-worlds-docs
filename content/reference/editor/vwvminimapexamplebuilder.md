# VWVMinimapExampleBuilder

**Module:** `UltimateVoxelWorldsEditor` · **Header:** `VWVMinimapExampleBuilder.h`

[Download exact header](../headers/editor/VWVMinimapExampleBuilder.h)

Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.

## UVWVMinimapExampleBuilder { #uvwvminimapexamplebuilder }

`CLASS` · source line 6

Editor authoring only. Creates a Blueprint UI asset and never replaces an existing widget.

```cpp
class ULTIMATEVOXELWORLDSEDITOR_API UVWVMinimapExampleBuilder : public UBlueprintFunctionLibrary;
```

??? info "Unreal metadata"

    ```cpp
    UCLASS()
    ```

## UVWVMinimapExampleBuilder::CreateMinimapExample { #uvwvminimapexamplebuilder-createminimapexample }

`FUNCTION` · source line 12

Create and save the CommonUserWidget Blueprint sample at /UltimateVoxelWorlds/Samples/Minimap/WBP_VWVMinimap. Existing assets are loaded rather than overwritten. Returns false when authoring, compilation or saving fails.

```cpp
static bool CreateMinimapExample();
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="Voxel World|Examples")
    ```

## Header declarations

The complete source includes native helpers and implementation details. Private declarations are not supported public API.

??? info "Expand source header"

    ```cpp
    // Copyright 2026 ParallelBeamStudio. All Rights Reserved.
    #pragma once
    #include "Kismet/BlueprintFunctionLibrary.h"
    #include "VWVMinimapExampleBuilder.generated.h"
    /** Editor authoring only. Creates a Blueprint UI asset and never replaces an existing widget. */
    UCLASS()
    class ULTIMATEVOXELWORLDSEDITOR_API UVWVMinimapExampleBuilder : public UBlueprintFunctionLibrary
    {
     GENERATED_BODY()
    public:
     /** Create and save the CommonUserWidget Blueprint sample at /UltimateVoxelWorlds/Samples/Minimap/WBP_VWVMinimap. Existing assets are loaded rather than overwritten. Returns false when authoring, compilation or saving fails. */
     UFUNCTION(BlueprintCallable,Category="Voxel World|Examples") static bool CreateMinimapExample();
    };
    ```
