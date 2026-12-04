# VWVFluidInteractionTypes

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVFluidInteractionTypes.h`

[Download exact header](../headers/runtime/VWVFluidInteractionTypes.h)

Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.

## FVWVFluidPointSample { #fvwvfluidpointsample }

`STRUCT` · source line 11

Non-generating sample of loaded voxel data. Depth is in world centimetres
along the voxel world's up axis, not integer cells or a global sea level.

```cpp
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVFluidPointSample;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT(BlueprintType)
    ```

## FVWVFluidPointSample::bDataAvailable { #fvwvfluidpointsample-bdataavailable }

`PROPERTY` · source line 16

Whether loaded voxel/fluid data was available for this sample. Unknown data must not be interpreted as a confirmed dry result.

```cpp
bool bDataAvailable=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Fluid")
    ```

## FVWVFluidPointSample::bInsideFluid { #fvwvfluidpointsample-binsidefluid }

`PROPERTY` · source line 18

Whether this resolved sample is inside a known fluid cell.

```cpp
bool bInsideFluid=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Fluid")
    ```

## FVWVFluidPointSample::bSurfaceResolved { #fvwvfluidpointsample-bsurfaceresolved }

`PROPERTY` · source line 21

False if the bounded search stopped before the top of this contiguous column.
Depth/SurfaceLocation then describe the highest known filled point, a lower bound.

```cpp
bool bSurfaceResolved=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Fluid")
    ```

## FVWVFluidPointSample::FluidId { #fvwvfluidpointsample-fluidid }

`PROPERTY` · source line 23

Stable fluid definition name; None indicates no fluid where supported.

```cpp
FName FluidId=NAME_None;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Fluid")
    ```

## FVWVFluidPointSample::Definition { #fvwvfluidpointsample-definition }

`PROPERTY` · source line 25

Resolved fluid definition for this sample; may be null when no fluid/data is available.

```cpp
TObjectPtr<UVWVFluidDefinition> Definition=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Fluid")
    ```

## FVWVFluidPointSample::Voxel { #fvwvfluidpointsample-voxel }

`PROPERTY` · source line 27

Integer voxel coordinate sampled by this fluid query.

```cpp
FIntVector Voxel=FIntVector::ZeroValue;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Fluid")
    ```

## FVWVFluidPointSample::Level { #fvwvfluidpointsample-level }

`PROPERTY` · source line 29

Fluid fill level in this cell, from zero to fifteen. It is not a world-space height.

```cpp
int32 Level=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Fluid")
    ```

## FVWVFluidPointSample::bSource { #fvwvfluidpointsample-bsource }

`PROPERTY` · source line 31

Whether this fluid cell is a persistent source according to the fluid simulation rules.

```cpp
bool bSource=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Fluid")
    ```

## FVWVFluidPointSample::Depth { #fvwvfluidpointsample-depth }

`PROPERTY` · source line 33

Depth below the sampled fluid surface in world units (normally centimeters).

```cpp
float Depth=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Fluid")
    ```

## FVWVFluidPointSample::SurfaceLocation { #fvwvfluidpointsample-surfacelocation }

`PROPERTY` · source line 35

World-space point on the estimated fluid surface at this sample.

```cpp
FVector SurfaceLocation=FVector::ZeroVector;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Fluid")
    ```

## FVWVFluidPointSample::SurfaceNormal { #fvwvfluidpointsample-surfacenormal }

`PROPERTY` · source line 37

World-space normal of the sampled fluid surface.

```cpp
FVector SurfaceNormal=FVector::UpVector;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Fluid")
    ```

## FVWVFluidPointSample::CurrentVelocity { #fvwvfluidpointsample-currentvelocity }

`PROPERTY` · source line 39

Optional art-directed current from the fluid definition and stored cardinal flow direction.

```cpp
FVector CurrentVelocity=FVector::ZeroVector;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Fluid")
    ```

## FVWVFluidImmersionState { #fvwvfluidimmersionstate }

`STRUCT` · source line 44

A vertical probe estimate, not an exact capsule displacement calculation.
When data is unavailable, contact fields retain the last valid reading.

```cpp
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVFluidImmersionState;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT(BlueprintType)
    ```

## FVWVFluidImmersionState::bDataAvailable { #fvwvfluidimmersionstate-bdataavailable }

`PROPERTY` · source line 49

Whether loaded voxel/fluid data was available for this sample. Unknown data must not be interpreted as a confirmed dry result.

```cpp
bool bDataAvailable=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Fluid")
    ```

## FVWVFluidImmersionState::ImmersionFraction { #fvwvfluidimmersionstate-immersionfraction }

`PROPERTY` · source line 51

Estimated actor immersion from the configured fluid samples, normalized from zero to one.

```cpp
float ImmersionFraction=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Fluid")
    ```

## FVWVFluidImmersionState::FluidId { #fvwvfluidimmersionstate-fluidid }

`PROPERTY` · source line 53

Stable fluid definition name; None indicates no fluid where supported.

```cpp
FName FluidId=NAME_None;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Fluid")
    ```

## FVWVFluidImmersionState::Definition { #fvwvfluidimmersionstate-definition }

`PROPERTY` · source line 55

Resolved fluid definition for this sample; may be null when no fluid/data is available.

```cpp
TObjectPtr<UVWVFluidDefinition> Definition=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Fluid")
    ```

## FVWVFluidImmersionState::Feet { #fvwvfluidimmersionstate-feet }

`PROPERTY` · source line 57

Resolved fluid sample at the configured feet position.

```cpp
FVWVFluidPointSample Feet;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Fluid")
    ```

## FVWVFluidImmersionState::Body { #fvwvfluidimmersionstate-body }

`PROPERTY` · source line 59

Resolved fluid sample at the actor/body probe position.

```cpp
FVWVFluidPointSample Body;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Fluid")
    ```

## FVWVFluidImmersionState::Head { #fvwvfluidimmersionstate-head }

`PROPERTY` · source line 61

Resolved fluid sample at the configured head position.

```cpp
FVWVFluidPointSample Head;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Fluid")
    ```

## Header declarations

The complete source includes native helpers and implementation details. Private declarations are not supported public API.

??? info "Expand source header"

    ```cpp
    // Copyright 2026 ParallelBeamStudio. All Rights Reserved.
    #pragma once
    
    #include "CoreMinimal.h"
    #include "VWVFluidInteractionTypes.generated.h"
    
    class UVWVFluidDefinition;
    
    /** Non-generating sample of loaded voxel data. Depth is in world centimetres
     * along the voxel world's up axis, not integer cells or a global sea level. */
    USTRUCT(BlueprintType)
    struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVFluidPointSample
    {
    	GENERATED_BODY()
    	/** Whether loaded voxel/fluid data was available for this sample. Unknown data must not be interpreted as a confirmed dry result. */
    	UPROPERTY(BlueprintReadOnly,Category="Fluid") bool bDataAvailable=false;
    	/** Whether this resolved sample is inside a known fluid cell. */
    	UPROPERTY(BlueprintReadOnly,Category="Fluid") bool bInsideFluid=false;
    	/** False if the bounded search stopped before the top of this contiguous column.
    	 * Depth/SurfaceLocation then describe the highest known filled point, a lower bound. */
    	UPROPERTY(BlueprintReadOnly,Category="Fluid") bool bSurfaceResolved=false;
    	/** Stable fluid definition name; None indicates no fluid where supported. */
    	UPROPERTY(BlueprintReadOnly,Category="Fluid") FName FluidId=NAME_None;
    	/** Resolved fluid definition for this sample; may be null when no fluid/data is available. */
    	UPROPERTY(BlueprintReadOnly,Category="Fluid") TObjectPtr<UVWVFluidDefinition> Definition=nullptr;
    	/** Integer voxel coordinate sampled by this fluid query. */
    	UPROPERTY(BlueprintReadOnly,Category="Fluid") FIntVector Voxel=FIntVector::ZeroValue;
    	/** Fluid fill level in this cell, from zero to fifteen. It is not a world-space height. */
    	UPROPERTY(BlueprintReadOnly,Category="Fluid") int32 Level=0;
    	/** Whether this fluid cell is a persistent source according to the fluid simulation rules. */
    	UPROPERTY(BlueprintReadOnly,Category="Fluid") bool bSource=false;
    	/** Depth below the sampled fluid surface in world units (normally centimeters). */
    	UPROPERTY(BlueprintReadOnly,Category="Fluid") float Depth=0;
    	/** World-space point on the estimated fluid surface at this sample. */
    	UPROPERTY(BlueprintReadOnly,Category="Fluid") FVector SurfaceLocation=FVector::ZeroVector;
    	/** World-space normal of the sampled fluid surface. */
    	UPROPERTY(BlueprintReadOnly,Category="Fluid") FVector SurfaceNormal=FVector::UpVector;
    	/** Optional art-directed current from the fluid definition and stored cardinal flow direction. */
    	UPROPERTY(BlueprintReadOnly,Category="Fluid") FVector CurrentVelocity=FVector::ZeroVector;
    };
    
    /** A vertical probe estimate, not an exact capsule displacement calculation.
     * When data is unavailable, contact fields retain the last valid reading. */
    USTRUCT(BlueprintType)
    struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVFluidImmersionState
    {
    	GENERATED_BODY()
    	/** Whether loaded voxel/fluid data was available for this sample. Unknown data must not be interpreted as a confirmed dry result. */
    	UPROPERTY(BlueprintReadOnly,Category="Fluid") bool bDataAvailable=false;
    	/** Estimated actor immersion from the configured fluid samples, normalized from zero to one. */
    	UPROPERTY(BlueprintReadOnly,Category="Fluid") float ImmersionFraction=0;
    	/** Stable fluid definition name; None indicates no fluid where supported. */
    	UPROPERTY(BlueprintReadOnly,Category="Fluid") FName FluidId=NAME_None;
    	/** Resolved fluid definition for this sample; may be null when no fluid/data is available. */
    	UPROPERTY(BlueprintReadOnly,Category="Fluid") TObjectPtr<UVWVFluidDefinition> Definition=nullptr;
    	/** Resolved fluid sample at the configured feet position. */
    	UPROPERTY(BlueprintReadOnly,Category="Fluid") FVWVFluidPointSample Feet;
    	/** Resolved fluid sample at the actor/body probe position. */
    	UPROPERTY(BlueprintReadOnly,Category="Fluid") FVWVFluidPointSample Body;
    	/** Resolved fluid sample at the configured head position. */
    	UPROPERTY(BlueprintReadOnly,Category="Fluid") FVWVFluidPointSample Head;
    };
    ```
