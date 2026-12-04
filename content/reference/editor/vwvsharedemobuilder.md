# VWVShareDemoBuilder

**Module:** `UltimateVoxelWorldsEditor` · **Header:** `VWVShareDemoBuilder.h`

[Download exact header](../headers/editor/VWVShareDemoBuilder.h)

Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.

## UVWVShareDemoBuilder { #uvwvsharedemobuilder }

`CLASS` · source line 7

Authors a Blueprint-only flying pawn for the portable voxel demonstration.

```cpp
class ULTIMATEVOXELWORLDSEDITOR_API UVWVShareDemoBuilder : public UBlueprintFunctionLibrary;
```

??? info "Unreal metadata"

    ```cpp
    UCLASS()
    ```

## UVWVShareDemoBuilder::CreateDemoPawn { #uvwvsharedemobuilder-createdemopawn }

`FUNCTION` · source line 13

Create /Game/VWVShareDemo/BP_VoxelDemoPawn. 1/2/3 place water/lava/grass; left click removes solids or fluids. Refuses to overwrite an existing asset. Uses the supplied registered IDs and a configurable Blueprint EditReach variable.

```cpp
static bool CreateDemoPawn(FName WaterId,FName LavaId,FName GrassId);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="Voxel World|Examples")
    ```

## UVWVShareDemoBuilder::RelinkReleaseContent { #uvwvsharedemobuilder-relinkreleasecontent }

`FUNCTION` · source line 16

Relink staged plugin content using a Saved-folder JSON manifest containing remaps/assets/missing_packages. Only saves UltimateVoxelWorlds packages; source assets are never deleted or overwritten. Intended for backed-up release preparation in a fresh editor process.

```cpp
static FString RelinkReleaseContent(const FString& ManifestFile);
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
    #include "VWVShareDemoBuilder.generated.h"
    
    /** Authors a Blueprint-only flying pawn for the portable voxel demonstration. */
    UCLASS()
    class ULTIMATEVOXELWORLDSEDITOR_API UVWVShareDemoBuilder : public UBlueprintFunctionLibrary
    {
    	GENERATED_BODY()
    public:
    	/** Create /Game/VWVShareDemo/BP_VoxelDemoPawn. 1/2/3 place water/lava/grass; left click removes solids or fluids. Refuses to overwrite an existing asset. Uses the supplied registered IDs and a configurable Blueprint EditReach variable. */
    	UFUNCTION(BlueprintCallable,Category="Voxel World|Examples")
    	static bool CreateDemoPawn(FName WaterId,FName LavaId,FName GrassId);
    	/** Relink staged plugin content using a Saved-folder JSON manifest containing remaps/assets/missing_packages. Only saves UltimateVoxelWorlds packages; source assets are never deleted or overwritten. Intended for backed-up release preparation in a fresh editor process. */
    	UFUNCTION(BlueprintCallable,Category="Voxel World|Examples")
    	static FString RelinkReleaseContent(const FString& ManifestFile);
    };
    ```
