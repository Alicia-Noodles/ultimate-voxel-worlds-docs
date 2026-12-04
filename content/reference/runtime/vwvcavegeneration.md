# VWVCaveGeneration

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVCaveGeneration.h`

[Download exact header](../headers/runtime/VWVCaveGeneration.h)

Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.

## UVWVCaveGraph { #uvwvcavegraph }

`CLASS` · source line 8

Continuous carving field: negative is cave void, positive is retained rock.

```cpp
class ULTIMATEVOXELWORLDSRUNTIME_API UVWVCaveGraph : public UVWVWorldGraph;
```

??? info "Unreal metadata"

    ```cpp
    UCLASS(BlueprintType)
    ```

## FVWVCaveLayer { #fvwvcavelayer }

`STRUCT` · source line 17

No source description is supplied. Consult the declaration and implementation before use.

```cpp
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVCaveLayer;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT(BlueprintType)
    ```

## FVWVCaveLayer::bEnabled { #fvwvcavelayer-benabled }

`PROPERTY` · source line 22

Whether this entry participates in the system. Disabling it preserves its authored configuration.

```cpp
bool bEnabled=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Cave")
    ```

## FVWVCaveLayer::Graph { #fvwvcavelayer-graph }

`PROPERTY` · source line 23

Negative field values carve air. Unset uses seeded 3D noise tunnels.

```cpp
TObjectPtr<UVWVWorldGraph> Graph=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Cave",meta=(ToolTip="Negative field values carve air. Unset uses seeded 3D noise tunnels."))
    ```

## FVWVCaveLayer::SeedOffset { #fvwvcavelayer-seedoffset }

`PROPERTY` · source line 25

Additional seed salt for this feature. Change it to vary this feature without changing the whole world's seed.

```cpp
int32 SeedOffset=101;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Cave")
    ```

## FVWVCaveLayer::MinimumZ { #fvwvcavelayer-minimumz }

`PROPERTY` · source line 27

Lowest voxel-Z elevation where this cave layer may carve.

```cpp
float MinimumZ=-512;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Bounds")
    ```

## FVWVCaveLayer::MaximumZ { #fvwvcavelayer-maximumz }

`PROPERTY` · source line 29

Highest voxel-Z elevation where this cave layer may carve.

```cpp
float MaximumZ=48;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Bounds")
    ```

## FVWVCaveLayer::MinimumDepth { #fvwvcavelayer-minimumdepth }

`PROPERTY` · source line 31

Minimum voxel distance below the terrain surface before this cave layer is eligible.

```cpp
float MinimumDepth=8;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Bounds",meta=(ClampMin="0"))
    ```

## FVWVCaveLayer::Frequency { #fvwvcavelayer-frequency }

`PROPERTY` · source line 33

Fallback 3D-noise frequency when Graph is unset; higher values make smaller features. Assigned Cave Graph nodes control their own frequencies.

```cpp
float Frequency=0.025f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Shape",meta=(ClampMin="0.00001"))
    ```

## FVWVCaveLayer::Radius { #fvwvcavelayer-radius }

`PROPERTY` · source line 35

Fallback cave tunnel radius in voxels when Graph is unset; an assigned Cave Graph controls its own shape radii.

```cpp
float Radius=5;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Shape",meta=(ClampMin="0.1"))
    ```

## Header declarations

The complete source includes native helpers and implementation details. Private declarations are not supported public API.

??? info "Expand source header"

    ```cpp
    // Copyright 2026 ParallelBeamStudio. All Rights Reserved.
    #pragma once
    #include "CoreMinimal.h"
    #include "VWVWorldGraph.h"
    #include "VWVCaveGeneration.generated.h"
    
    /** Continuous carving field: negative is cave void, positive is retained rock. */
    UCLASS(BlueprintType)
    class ULTIMATEVOXELWORLDSRUNTIME_API UVWVCaveGraph : public UVWVWorldGraph
    {
    	GENERATED_BODY()
    /** Initialize cave-domain graph defaults and the negative-is-void convention. */
    public:
    	UVWVCaveGraph();
    };
    
    USTRUCT(BlueprintType)
    struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVCaveLayer
    {
    	GENERATED_BODY()
    	/** Whether this entry participates in the system. Disabling it preserves its authored configuration. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Cave") bool bEnabled=true;
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Cave",meta=(ToolTip="Negative field values carve air. Unset uses seeded 3D noise tunnels.")) TObjectPtr<UVWVWorldGraph> Graph=nullptr;
    	/** Additional seed salt for this feature. Change it to vary this feature without changing the whole world's seed. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Cave") int32 SeedOffset=101;
    	/** Lowest voxel-Z elevation where this cave layer may carve. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Bounds") float MinimumZ=-512;
    	/** Highest voxel-Z elevation where this cave layer may carve. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Bounds") float MaximumZ=48;
    	/** Minimum voxel distance below the terrain surface before this cave layer is eligible. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Bounds",meta=(ClampMin="0")) float MinimumDepth=8;
    	/** Fallback 3D-noise frequency when Graph is unset; higher values make smaller features. Assigned Cave Graph nodes control their own frequencies. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Shape",meta=(ClampMin="0.00001")) float Frequency=0.025f;
    	/** Fallback cave tunnel radius in voxels when Graph is unset; an assigned Cave Graph controls its own shape radii. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Shape",meta=(ClampMin="0.1")) float Radius=5;
    };
    
    struct FVWVCaveRuntimeLayer
    {
    	/** Layer seed salt copied from authoring, independent of world seed. */
    	int32 SeedOffset=101;
    	/** Layer voxel-Z/depth bounds and fallback-noise spatial frequency/radius. */
    	float MinimumZ=-512,MaximumZ=48,MinimumDepth=8,Frequency=0.025f,Radius=5;
    	/** Compiled cave instructions copied before workers run; empty selects the seeded fallback. */
    	TArray<FVWVGraphInstruction> Program;
    	/** Compiled continuous cave-field output index, or INDEX_NONE for fallback. */
    	int32 Output=INDEX_NONE;
    };
    
    /** Immutable native settings; workers never dereference graph UObjects. */
    struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVCaveSnapshot
    {
    	/** Effective world seed captured by this immutable cave snapshot. */
    	int32 Seed=0;
    	/** Enabled compiled/fallback layers combined under their depth/elevation restrictions. */
    	TArray<FVWVCaveRuntimeLayer> Layers;
    	/** Evaluate stacked cave layers at voxel XYZ with elevation/depth restrictions; negative values are carved void. */
    	float Field(const FVector& Position,float SurfaceHeight) const;
    };
    
    namespace VWVCaveGeneration
    {
    	/** Hash signed XYZ region/voxel coordinates and seed into deterministic procedural randomness. */
    	ULTIMATEVOXELWORLDSRUNTIME_API uint32 Hash(int32 X,int32 Y,int32 Z,int32 Seed);
    	/** Evaluate continuous seeded gradient noise, or value noise when bValue is true. */
    	ULTIMATEVOXELWORLDSRUNTIME_API float Noise(const FVector& P,int32 Seed,bool bValue=false);
    	/** Evaluate deterministic continuous 3D cellular noise at sampling coordinates. */
    	ULTIMATEVOXELWORLDSRUNTIME_API float Cellular(const FVector& P,int32 Seed);
    	/** Return the deterministic voxel-space anchor in a signed 3D planning region. */
    	ULTIMATEVOXELWORLDSRUNTIME_API FVector RegionAnchor(FIntVector Region,float RegionSize,int32 Seed);
    	/** Evaluate bounded cave/ore segments from nearby planning regions to preserve cross-chunk continuity. */
    	ULTIMATEVOXELWORLDSRUNTIME_API float RegionalField(const FVector& P,const FVWVGraphShapeSettings& Shape,int32 Seed,EVWVGraphOp Op);
    #if WITH_DEV_AUTOMATION_TESTS
    	/** Development-test reference implementation for exact optimized/regional-field comparisons. */
    	ULTIMATEVOXELWORLDSRUNTIME_API float RegionalFieldReference(const FVector& P,const FVWVGraphShapeSettings& Shape,int32 Seed,EVWVGraphOp Op);
    #endif
    	/** Copy enabled cave graph programs and settings into an immutable native snapshot on the game thread. */
    	ULTIMATEVOXELWORLDSRUNTIME_API TSharedPtr<const FVWVCaveSnapshot,ESPMode::ThreadSafe> Snapshot(const TArray<FVWVCaveLayer>& Layers,int32 Seed);
    }
    ```
