# VWVPlaygroundExampleBuilder

**Module:** `UltimateVoxelWorldsEditor` · **Header:** `VWVPlaygroundExampleBuilder.h`

[Download exact header](../headers/editor/VWVPlaygroundExampleBuilder.h)

Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.

## UVWVPlaygroundExampleBuilder { #uvwvplaygroundexamplebuilder }

`CLASS` · source line 9

Editor authoring utility. Creates editable Blueprint pawn/UI assets; no runtime UI or pawn subclass.

```cpp
class ULTIMATEVOXELWORLDSEDITOR_API UVWVPlaygroundExampleBuilder : public UBlueprintFunctionLibrary;
```

??? info "Unreal metadata"

    ```cpp
    UCLASS()
    ```

## UVWVPlaygroundExampleBuilder::CreatePlaygroundExample { #uvwvplaygroundexamplebuilder-createplaygroundexample }

`FUNCTION` · source line 15

Create a flying Blueprint pawn, CommonUserWidget palette and GameMode inside Samples/Playground. Refuses to overwrite existing examples. Blocks supplied here must be registered by the demo world; fluids must match its palette.

```cpp
static bool CreatePlaygroundExample(const TArray<UVWVBlockDefinition*>& Blocks,const TArray<UVWVFluidDefinition*>& Fluids);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="Voxel World|Examples")
    ```

## UVWVPlaygroundExampleBuilder::RefreshPlaygroundPresentation { #uvwvplaygroundexamplebuilder-refreshplaygroundpresentation }

`FUNCTION` · source line 19

Refresh the bundled playground widget's title and button sizing without replacing its Blueprint input/selection graphs. Edits only Samples/Playground/WBP_VWVPlayground.

```cpp
static bool RefreshPlaygroundPresentation();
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
    #include "VWVPlaygroundExampleBuilder.generated.h"
    class UVWVBlockDefinition;
    class UVWVFluidDefinition;
    
    /** Editor authoring utility. Creates editable Blueprint pawn/UI assets; no runtime UI or pawn subclass. */
    UCLASS()
    class ULTIMATEVOXELWORLDSEDITOR_API UVWVPlaygroundExampleBuilder : public UBlueprintFunctionLibrary
    {
        GENERATED_BODY()
    public:
        /** Create a flying Blueprint pawn, CommonUserWidget palette and GameMode inside Samples/Playground. Refuses to overwrite existing examples. Blocks supplied here must be registered by the demo world; fluids must match its palette. */
        UFUNCTION(BlueprintCallable,Category="Voxel World|Examples")
        static bool CreatePlaygroundExample(const TArray<UVWVBlockDefinition*>& Blocks,const TArray<UVWVFluidDefinition*>& Fluids);
    
        /** Refresh the bundled playground widget's title and button sizing without replacing its Blueprint input/selection graphs. Edits only Samples/Playground/WBP_VWVPlayground. */
        UFUNCTION(BlueprintCallable,Category="Voxel World|Examples")
        static bool RefreshPlaygroundPresentation();
    };
    ```
