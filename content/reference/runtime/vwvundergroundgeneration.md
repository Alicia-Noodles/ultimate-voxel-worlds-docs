# VWVUndergroundGeneration

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVUndergroundGeneration.h`

[Download exact header](../headers/runtime/VWVUndergroundGeneration.h)

Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.

## UVWVUndergroundBiomeDefinition { #uvwvundergroundbiomedefinition }

`CLASS` · source line 11

Uses the existing biome references, block distributions and voxel feature shapes.

```cpp
class ULTIMATEVOXELWORLDSRUNTIME_API UVWVUndergroundBiomeDefinition : public UVWVBiomeDefinition;
```

??? info "Unreal metadata"

    ```cpp
    UCLASS(BlueprintType)
    ```

## UVWVUndergroundBiomeDefinition::ElevationRange { #uvwvundergroundbiomedefinition-elevationrange }

`PROPERTY` · source line 18

Inclusive eligible world voxel-Z interval, relative to the voxel world's coordinate system.

```cpp
FVector2D ElevationRange=FVector2D(-512,-8);
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Placement")
    ```

## UVWVUndergroundBiomeDefinition::DepthRange { #uvwvundergroundbiomedefinition-depthrange }

`PROPERTY` · source line 20

Inclusive eligible depth interval measured in voxels below the local terrain surface.

```cpp
FVector2D DepthRange=FVector2D(8,1024);
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Placement")
    ```

## UVWVUndergroundBiomeDefinition::SurfaceElevationRange { #uvwvundergroundbiomedefinition-surfaceelevationrange }

`PROPERTY` · source line 22

Eligible surface terrain-height interval in voxel Z above an underground candidate.

```cpp
FVector2D SurfaceElevationRange=FVector2D(-1000000,1000000);
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Placement")
    ```

## UVWVUndergroundBiomeDefinition::Rarity { #uvwvundergroundbiomedefinition-rarity }

`PROPERTY` · source line 24

Selection contribution of this underground biome after eligibility filters; controls its relative occurrence.

```cpp
float Rarity=1;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Placement",meta=(ClampMin="0",ClampMax="1"))
    ```

## UVWVUndergroundBiomeDefinition::MinimumRegionScale { #uvwvundergroundbiomedefinition-minimumregionscale }

`PROPERTY` · source line 25

Optional stable region-cell size for selection masks. Zero samples the graph continuously.

```cpp
float MinimumRegionScale=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Placement",meta=(ClampMin="0",ToolTip="Optional stable region-cell size for selection masks. Zero samples the graph continuously."))
    ```

## UVWVUndergroundBiomeDefinition::AllowedSurfaceBiomes { #uvwvundergroundbiomedefinition-allowedsurfacebiomes }

`PROPERTY` · source line 27

Surface biome IDs in which this rule is allowed. Empty does not impose a surface-biome whitelist.

```cpp
TArray<FName> AllowedSurfaceBiomes;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Placement")
    ```

## UVWVUndergroundBiomeDefinition::DisallowedSurfaceBiomes { #uvwvundergroundbiomedefinition-disallowedsurfacebiomes }

`PROPERTY` · source line 29

Surface biome IDs that exclude this underground biome even if other requirements match.

```cpp
TArray<FName> DisallowedSurfaceBiomes;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Placement")
    ```

## UVWVUndergroundBiomeDefinition::AllowedNeighborBiomes { #uvwvundergroundbiomedefinition-allowedneighborbiomes }

`PROPERTY` · source line 30

Require at least one adjacent independent graph-region winner from this list. Probes use raw graph weights before placement filters, avoiding circular neighbor selection.

```cpp
TArray<FName> AllowedNeighborBiomes;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Neighbors",meta=(ToolTip="Require at least one adjacent independent graph-region winner from this list. Probes use raw graph weights before placement filters, avoiding circular neighbor selection."))
    ```

## UVWVUndergroundBiomeDefinition::DisallowedNeighborBiomes { #uvwvundergroundbiomedefinition-disallowedneighborbiomes }

`PROPERTY` · source line 32

Independent neighboring region-winner biome IDs that exclude this underground biome.

```cpp
TArray<FName> DisallowedNeighborBiomes;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Neighbors")
    ```

## UVWVUndergroundBiomeDefinition::NeighborProbeDistance { #uvwvundergroundbiomedefinition-neighborprobedistance }

`PROPERTY` · source line 33

Horizontal distance between independent region probes, in voxels.

```cpp
float NeighborProbeDistance=64;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Neighbors",meta=(ClampMin="1",ToolTip="Horizontal distance between independent region probes, in voxels."))
    ```

## UVWVUndergroundBiomeDefinition::bUseClimateRestrictions { #uvwvundergroundbiomedefinition-buseclimaterestrictions }

`PROPERTY` · source line 35

Apply the authored temperature/moisture intervals in addition to underground placement rules.

```cpp
bool bUseClimateRestrictions=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Placement")
    ```

## UVWVUndergroundBiomeDefinition::TemperatureRange { #uvwvundergroundbiomedefinition-temperaturerange }

`PROPERTY` · source line 37

Eligible normalized climate-temperature interval for this generation rule, not degrees Celsius.

```cpp
FVector2D TemperatureRange=FVector2D(-1,1);
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Placement",meta=(EditCondition="bUseClimateRestrictions"))
    ```

## UVWVUndergroundBiomeDefinition::MoistureRange { #uvwvundergroundbiomedefinition-moisturerange }

`PROPERTY` · source line 39

Eligible normalized climate-moisture interval for this generation rule.

```cpp
FVector2D MoistureRange=FVector2D(-1,1);
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Placement",meta=(EditCondition="bUseClimateRestrictions"))
    ```

## UVWVUndergroundBiomeDefinition::RegionMask { #uvwvundergroundbiomedefinition-regionmask }

`PROPERTY` · source line 40

Independent seeded region mask; also usable by surface indicator rules. Must not read resolved caves/water.

```cpp
TObjectPtr<UVWVWorldGraph> RegionMask=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Placement",meta=(ToolTip="Independent seeded region mask; also usable by surface indicator rules. Must not read resolved caves/water."))
    ```

## UVWVUndergroundBiomeDefinition::CaveShapeGraph { #uvwvundergroundbiomedefinition-caveshapegraph }

`PROPERTY` · source line 42

Compiled cave-domain graph that supplies this underground biome's local cave shape.

```cpp
TObjectPtr<UVWVWorldGraph> CaveShapeGraph=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Caves")
    ```

## UVWVUndergroundBiomeDefinition::bInheritGlobalCaveLayers { #uvwvundergroundbiomedefinition-binheritglobalcavelayers }

`PROPERTY` · source line 43

Include profile cave layers in this region. Disable for intentionally isolated chambers/pools, whose local Cave Shape Graph supplies their geometry.

```cpp
bool bInheritGlobalCaveLayers=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Caves",meta=(ToolTip="Include profile cave layers in this region. Disable for intentionally isolated chambers/pools, whose local Cave Shape Graph supplies their geometry."))
    ```

## UVWVUndergroundBiomeDefinition::FloorBlock { #uvwvundergroundbiomedefinition-floorblock }

`PROPERTY` · source line 45

Fallback block definition for upward-facing cave floor surfaces in this underground biome.

```cpp
TObjectPtr<UVWVBlockDefinition> FloorBlock=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Palette")
    ```

## UVWVUndergroundBiomeDefinition::WallBlock { #uvwvundergroundbiomedefinition-wallblock }

`PROPERTY` · source line 47

Fallback block definition for cave wall surfaces in this underground biome.

```cpp
TObjectPtr<UVWVBlockDefinition> WallBlock=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Palette")
    ```

## UVWVUndergroundBiomeDefinition::CeilingBlock { #uvwvundergroundbiomedefinition-ceilingblock }

`PROPERTY` · source line 49

Fallback block definition for downward-facing cave ceiling surfaces in this underground biome.

```cpp
TObjectPtr<UVWVBlockDefinition> CeilingBlock=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Palette")
    ```

## UVWVUndergroundBiomeDefinition::StoneBlock { #uvwvundergroundbiomedefinition-stoneblock }

`PROPERTY` · source line 51

Fallback solid interior block definition for this underground biome.

```cpp
TObjectPtr<UVWVBlockDefinition> StoneBlock=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Palette")
    ```

## UVWVUndergroundBiomeDefinition::FloorDistribution { #uvwvundergroundbiomedefinition-floordistribution }

`PROPERTY` · source line 53

Optional weighted block-distribution asset overriding the default cave floor block.

```cpp
TObjectPtr<UVWVBlockDistributionGraph> FloorDistribution=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Palette")
    ```

## UVWVUndergroundBiomeDefinition::WallDistribution { #uvwvundergroundbiomedefinition-walldistribution }

`PROPERTY` · source line 55

Optional weighted block-distribution asset overriding the default cave wall block.

```cpp
TObjectPtr<UVWVBlockDistributionGraph> WallDistribution=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Palette")
    ```

## UVWVUndergroundBiomeDefinition::CeilingDistribution { #uvwvundergroundbiomedefinition-ceilingdistribution }

`PROPERTY` · source line 57

Optional weighted block-distribution asset overriding the default cave ceiling block.

```cpp
TObjectPtr<UVWVBlockDistributionGraph> CeilingDistribution=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Palette")
    ```

## UVWVUndergroundBiomeDefinition::StoneDistribution { #uvwvundergroundbiomedefinition-stonedistribution }

`PROPERTY` · source line 59

Optional weighted block-distribution asset overriding the default solid interior block.

```cpp
TObjectPtr<UVWVBlockDistributionGraph> StoneDistribution=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Palette")
    ```

## UVWVUndergroundBiomeDefinition::OreDistribution { #uvwvundergroundbiomedefinition-oredistribution }

`PROPERTY` · source line 60

Uses Ore Replacement rules from the existing Block Distribution asset. Replaces resolved cave palettes before features and player edits.

```cpp
TObjectPtr<UVWVBlockDistributionGraph> OreDistribution=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Ore",meta=(ToolTip="Uses Ore Replacement rules from the existing Block Distribution asset. Replaces resolved cave palettes before features and player edits."))
    ```

## UVWVUndergroundBiomeDefinition::bEnableStaticWater { #uvwvundergroundbiomedefinition-benablestaticwater }

`PROPERTY` · source line 62

Generate bounded static water for this underground biome. This is not an unrestricted flow solver.

```cpp
bool bEnableStaticWater=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Water")
    ```

## UVWVUndergroundBiomeDefinition::StaticFluid { #uvwvundergroundbiomedefinition-staticfluid }

`PROPERTY` · source line 64

Fluid definition used for this underground biome's bounded static water.

```cpp
TObjectPtr<UVWVFluidDefinition> StaticFluid=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Water",meta=(EditCondition="bEnableStaticWater"))
    ```

## UVWVUndergroundBiomeDefinition::StaticWaterLevel { #uvwvundergroundbiomedefinition-staticwaterlevel }

`PROPERTY` · source line 65

Absolute default surface level, in voxel coordinates.

```cpp
int32 StaticWaterLevel=-48;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Water",meta=(EditCondition="bEnableStaticWater",ToolTip="Absolute default surface level, in voxel coordinates."))
    ```

## UVWVUndergroundBiomeDefinition::WaterRegionSize { #uvwvundergroundbiomedefinition-waterregionsize }

`PROPERTY` · source line 66

Finite XY basin search size. Components open at this region's sides or bottom are rejected.

```cpp
int32 WaterRegionSize=32;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Water",meta=(EditCondition="bEnableStaticWater",ClampMin="8",ClampMax="64",ToolTip="Finite XY basin search size. Components open at this region's sides or bottom are rejected."))
    ```

## UVWVUndergroundBiomeDefinition::MaximumWaterDepth { #uvwvundergroundbiomedefinition-maximumwaterdepth }

`PROPERTY` · source line 68

Maximum depth in voxels of the underground static-water region.

```cpp
int32 MaximumWaterDepth=16;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Water",meta=(EditCondition="bEnableStaticWater",ClampMin="1",ClampMax="64"))
    ```

## UVWVUndergroundBiomeDefinition::WaterFrequency { #uvwvundergroundbiomedefinition-waterfrequency }

`PROPERTY` · source line 70

Spatial sampling frequency for this underground biome's static-water distribution.

```cpp
float WaterFrequency=1;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Water",meta=(EditCondition="bEnableStaticWater",ClampMin="0",ClampMax="1"))
    ```

## UVWVUndergroundBiomeDefinition::WaterSeedOffset { #uvwvundergroundbiomedefinition-waterseedoffset }

`PROPERTY` · source line 72

Seed salt varying this underground biome's water pattern independently of its base cave pattern.

```cpp
int32 WaterSeedOffset=307;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Water",meta=(EditCondition="bEnableStaticWater"))
    ```

## UVWVUndergroundBiomeDefinition::WaterRegionGraph { #uvwvundergroundbiomedefinition-waterregiongraph }

`PROPERTY` · source line 73

Existing scalar graph, sampled at actual XYZ. Positive masks permit pools; a mask cutting an open basin rejects the entire connected component.

```cpp
TObjectPtr<UVWVWorldGraph> WaterRegionGraph=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Water",meta=(EditCondition="bEnableStaticWater",ToolTip="Existing scalar graph, sampled at actual XYZ. Positive masks permit pools; a mask cutting an open basin rejects the entire connected component."))
    ```

## UVWVUndergroundBiomeDefinition::WaterLevelGraph { #uvwvundergroundbiomedefinition-waterlevelgraph }

`PROPERTY` · source line 74

Existing scalar graph for a local level at each deterministic region center. Must not depend on resolved water.

```cpp
TObjectPtr<UVWVWorldGraph> WaterLevelGraph=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Water",meta=(EditCondition="bEnableStaticWater",ToolTip="Existing scalar graph for a local level at each deterministic region center. Must not depend on resolved water."))
    ```

## UVWVUndergroundBiomeDefinition::SpawnTags { #uvwvundergroundbiomedefinition-spawntags }

`PROPERTY` · source line 76

Free-form spawn metadata labels for host-game adapters; these are names, not registered GameplayTags or a built-in mob spawning implementation.

```cpp
TArray<FName> SpawnTags;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Metadata")
    ```

## UVWVUndergroundBiomeDefinition::StructureEligibilityTags { #uvwvundergroundbiomedefinition-structureeligibilitytags }

`PROPERTY` · source line 78

Free-form structure eligibility metadata for host-game adapters; does not guarantee a unique structure or global POI placement.

```cpp
TArray<FName> StructureEligibilityTags;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Metadata")
    ```

## Header declarations

The complete source includes native helpers and implementation details. Private declarations are not supported public API.

??? info "Expand source header"

    ```cpp
    // Copyright 2026 ParallelBeamStudio. All Rights Reserved.
    #pragma once
    #include "VWVBiomeDefinition.h"
    #include "VWVUndergroundWater.h"
    #include "VWVFeatureCandidateCache.h"
    #include "VWVUndergroundFieldCache.h"
    #include "VWVUndergroundGeneration.generated.h"
    
    
    /** Uses the existing biome references, block distributions and voxel feature shapes. */
    UCLASS(BlueprintType)
    class ULTIMATEVOXELWORLDSRUNTIME_API UVWVUndergroundBiomeDefinition : public UVWVBiomeDefinition
    {
    	GENERATED_BODY()
    /** Bind job-local sampling to an immutable snapshot and native surface-column provider. */
    public:
    	/** Inclusive eligible world voxel-Z interval, relative to the voxel world's coordinate system. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Placement") FVector2D ElevationRange=FVector2D(-512,-8);
    	/** Inclusive eligible depth interval measured in voxels below the local terrain surface. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Placement") FVector2D DepthRange=FVector2D(8,1024);
    	/** Eligible surface terrain-height interval in voxel Z above an underground candidate. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Placement") FVector2D SurfaceElevationRange=FVector2D(-1000000,1000000);
    	/** Selection contribution of this underground biome after eligibility filters; controls its relative occurrence. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Placement",meta=(ClampMin="0",ClampMax="1")) float Rarity=1;
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Placement",meta=(ClampMin="0",ToolTip="Optional stable region-cell size for selection masks. Zero samples the graph continuously.")) float MinimumRegionScale=0;
    	/** Surface biome IDs in which this rule is allowed. Empty does not impose a surface-biome whitelist. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Placement") TArray<FName> AllowedSurfaceBiomes;
    	/** Surface biome IDs that exclude this underground biome even if other requirements match. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Placement") TArray<FName> DisallowedSurfaceBiomes;
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Neighbors",meta=(ToolTip="Require at least one adjacent independent graph-region winner from this list. Probes use raw graph weights before placement filters, avoiding circular neighbor selection.")) TArray<FName> AllowedNeighborBiomes;
    	/** Independent neighboring region-winner biome IDs that exclude this underground biome. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Neighbors") TArray<FName> DisallowedNeighborBiomes;
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Neighbors",meta=(ClampMin="1",ToolTip="Horizontal distance between independent region probes, in voxels.")) float NeighborProbeDistance=64;
    	/** Apply the authored temperature/moisture intervals in addition to underground placement rules. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Placement") bool bUseClimateRestrictions=false;
    	/** Eligible normalized climate-temperature interval for this generation rule, not degrees Celsius. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Placement",meta=(EditCondition="bUseClimateRestrictions")) FVector2D TemperatureRange=FVector2D(-1,1);
    	/** Eligible normalized climate-moisture interval for this generation rule. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Placement",meta=(EditCondition="bUseClimateRestrictions")) FVector2D MoistureRange=FVector2D(-1,1);
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Placement",meta=(ToolTip="Independent seeded region mask; also usable by surface indicator rules. Must not read resolved caves/water.")) TObjectPtr<UVWVWorldGraph> RegionMask=nullptr;
    	/** Compiled cave-domain graph that supplies this underground biome's local cave shape. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Caves") TObjectPtr<UVWVWorldGraph> CaveShapeGraph=nullptr;
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Caves",meta=(ToolTip="Include profile cave layers in this region. Disable for intentionally isolated chambers/pools, whose local Cave Shape Graph supplies their geometry.")) bool bInheritGlobalCaveLayers=true;
    	/** Fallback block definition for upward-facing cave floor surfaces in this underground biome. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Palette") TObjectPtr<UVWVBlockDefinition> FloorBlock=nullptr;
    	/** Fallback block definition for cave wall surfaces in this underground biome. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Palette") TObjectPtr<UVWVBlockDefinition> WallBlock=nullptr;
    	/** Fallback block definition for downward-facing cave ceiling surfaces in this underground biome. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Palette") TObjectPtr<UVWVBlockDefinition> CeilingBlock=nullptr;
    	/** Fallback solid interior block definition for this underground biome. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Palette") TObjectPtr<UVWVBlockDefinition> StoneBlock=nullptr;
    	/** Optional weighted block-distribution asset overriding the default cave floor block. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Palette") TObjectPtr<UVWVBlockDistributionGraph> FloorDistribution=nullptr;
    	/** Optional weighted block-distribution asset overriding the default cave wall block. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Palette") TObjectPtr<UVWVBlockDistributionGraph> WallDistribution=nullptr;
    	/** Optional weighted block-distribution asset overriding the default cave ceiling block. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Palette") TObjectPtr<UVWVBlockDistributionGraph> CeilingDistribution=nullptr;
    	/** Optional weighted block-distribution asset overriding the default solid interior block. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Palette") TObjectPtr<UVWVBlockDistributionGraph> StoneDistribution=nullptr;
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Ore",meta=(ToolTip="Uses Ore Replacement rules from the existing Block Distribution asset. Replaces resolved cave palettes before features and player edits.")) TObjectPtr<UVWVBlockDistributionGraph> OreDistribution=nullptr;
    	/** Generate bounded static water for this underground biome. This is not an unrestricted flow solver. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Water") bool bEnableStaticWater=false;
    	/** Fluid definition used for this underground biome's bounded static water. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Water",meta=(EditCondition="bEnableStaticWater")) TObjectPtr<UVWVFluidDefinition> StaticFluid=nullptr;
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Water",meta=(EditCondition="bEnableStaticWater",ToolTip="Absolute default surface level, in voxel coordinates.")) int32 StaticWaterLevel=-48;
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Water",meta=(EditCondition="bEnableStaticWater",ClampMin="8",ClampMax="64",ToolTip="Finite XY basin search size. Components open at this region's sides or bottom are rejected.")) int32 WaterRegionSize=32;
    	/** Maximum depth in voxels of the underground static-water region. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Water",meta=(EditCondition="bEnableStaticWater",ClampMin="1",ClampMax="64")) int32 MaximumWaterDepth=16;
    	/** Spatial sampling frequency for this underground biome's static-water distribution. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Water",meta=(EditCondition="bEnableStaticWater",ClampMin="0",ClampMax="1")) float WaterFrequency=1;
    	/** Seed salt varying this underground biome's water pattern independently of its base cave pattern. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Water",meta=(EditCondition="bEnableStaticWater")) int32 WaterSeedOffset=307;
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Water",meta=(EditCondition="bEnableStaticWater",ToolTip="Existing scalar graph, sampled at actual XYZ. Positive masks permit pools; a mask cutting an open basin rejects the entire connected component.")) TObjectPtr<UVWVWorldGraph> WaterRegionGraph=nullptr;
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Water",meta=(EditCondition="bEnableStaticWater",ToolTip="Existing scalar graph for a local level at each deterministic region center. Must not depend on resolved water.")) TObjectPtr<UVWVWorldGraph> WaterLevelGraph=nullptr;
    	/** Free-form spawn metadata labels for host-game adapters; these are names, not registered GameplayTags or a built-in mob spawning implementation. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Metadata") TArray<FName> SpawnTags;
    	/** Free-form structure eligibility metadata for host-game adapters; does not guarantee a unique structure or global POI placement. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Underground|Metadata") TArray<FName> StructureEligibilityTags;
    };
    
    namespace VWVUndergroundContext
    {
     /** Context requirement bits for biome/field classification, surface flags, normal, water and region sampling; All combines every bit. */
     constexpr uint8 Classification=1,Flags=2,Normal=4,Water=8,Region=16,All=31;
    }
    
    struct FVWVUndergroundBiomeRuntime
    {
    	/** Stable underground biome identity and authored preview color. */
    	FName Id;FLinearColor Color=FLinearColor::White;
    	/** Eligible voxel elevation, below-surface depth, overlying surface height and normalized climate intervals. */
    	FVector2D ElevationRange,DepthRange,SurfaceRange,TemperatureRange,MoistureRange;
    	/** Relative biome eligibility, minimum region sampling scale and optional climate-filter enablement. */
    	float Rarity=1,RegionScale=0;bool bClimate=false;
    	/** Allow profile cave layers in this underground region in addition to its local shape graph. */
    	bool bInheritGlobalCaves=true;
    	/** Stable surface biome whitelist/blacklist applied before underground selection. */
    	TArray<FName> AllowedSurface,DisallowedSurface;
    	/** Allowed/avoided independent region winners and their voxel probe distance. */
    	TArray<FName> AllowedNeighbors,DisallowedNeighbors;float NeighborDistance=64;
    	/** Compiled independent eligibility and cave-shape programs with their output indices. */
    	TArray<FVWVGraphInstruction> MaskProgram,CaveProgram;int32 MaskOutput=INDEX_NONE,CaveOutput=INDEX_NONE;
    	/** Fallback cave floor/wall/ceiling/interior block palette IDs. */
    	uint8 Floor=0,Wall=0,Ceiling=0,Stone=0;
     /** Only evaluate expensive cave context fields actually read by this biome palettes/ores. */
     uint8 PaletteContextMask=VWVUndergroundContext::All;
    	/** Weighted native floor/wall/ceiling/stone block distributions. */
    	TArray<FVWVBlockDistributionRuntimeEntry> Floors,Walls,Ceilings,Stones;
    	/** Ordered eligible solid-host replacement rules for this underground biome. */
    	TArray<FVWVOreRuntimeRule> Ores;
    	/** Existing generic voxel structure feature rules reused underground. */
    	TArray<FVWVFeatureRuntimeData> Features;
    	/** Static pool fluid ID, local level, region/depth/seed controls and candidate frequency. */
    	uint8 Fluid=0;int32 WaterLevel=-48,WaterRegionSize=32,WaterDepth=16,WaterSeedOffset=307;float WaterFrequency=1;
    	/** Compiled scalar pool eligibility/level fields and their output indices. */
    	TArray<FVWVGraphInstruction> WaterMask,WaterLevels;int32 WaterMaskOutput=INDEX_NONE,WaterLevelOutput=INDEX_NONE;
    };
    
    struct FVWVUndergroundColumn
    {
    	/** Terrain elevation, known static-water elevation, surface biome name and base solid palette ID for one XY column. */
    	int32 Surface=0,WaterSurface=INDEX_NONE;FName SurfaceBiome;uint8 BaseBlock=1;
    	/** False when water-region topology is pending; unknown is distinct from dry for cave pool decisions. */
    	bool bWaterRegionKnown=true;
    };
    
    /** Per-job exact memoization of quantized graph inputs, not quantized biome
     * winners. Eligibility, continuous weights and cave fields still run per voxel. */
    struct FVWVUndergroundSelectionCache
    {
     struct FKey
     {
      /** Terrain elevation, known static-water elevation, surface biome name and base solid palette ID for one XY column. */
      FVector Position;float Surface;FName SurfaceBiome;
      bool operator==(const FKey& B) const{return Position==B.Position&&Surface==B.Surface&&SurfaceBiome==B.SurfaceBiome;}
      /** Hash the complete native identity/cache key consistently with its equality operator. */
      friend uint32 GetTypeHash(const FKey& K){return HashCombineFast(GetTypeHash(K.Position),HashCombineFast(GetTypeHash(K.Surface),GetTypeHash(K.SurfaceBiome)));}
     };
     struct FEntry {TArray<float> Weights;bool bValid=false;};
     /** Selection-cache snapshot identity and world seed; changes clear exact memoization. */
    	const void* Owner=nullptr;int32 Seed=0;
     /** Job-local graph scratch weights, memoized exact region inputs and hit/miss diagnostics. */
     TArray<float> ScratchWeights;TMap<FKey,FEntry> Regions;uint64 Hits=0,Misses=0;
     /** Reset exact job-local selection memoization when snapshot owner or seed changes. */
     void Bind(const void* InOwner,int32 InSeed){if(Owner!=InOwner||Seed!=InSeed){Owner=InOwner;Seed=InSeed;ScratchWeights.Reset();Regions.Reset();Hits=Misses=0;}}
     /** Maximum exact selection-input memoization entries retained per job. */
     static constexpr int32 MaxEntries=512;
    };
    
    /** One deterministic candidate using the existing feature shape voxels, including rejected diagnostic candidates. */
    struct FVWVCaveFeaturePlan
    {
    	/** World-voxel attachment anchor/normal and planned inclusive voxel bounds of a cave feature candidate. */
    	FIntVector Anchor=FIntVector::ZeroValue,Normal=FIntVector(0,0,1),Min=FIntVector::ZeroValue,Max=FIntVector::ZeroValue;
    	/** Deterministic overlap priority, snapshot-local biome/feature indices and diagnostic rejection name. */
    	uint64 Priority=0;int32 Biome=INDEX_NONE,Feature=INDEX_NONE;FName Rejection;
    	/** Relative blocks selected from the existing structure shape parts for this candidate. */
    	TArray<FVWVFeatureShapeRuntimeVoxel> Voxels;
        TArray<FVWVFeatureActorPlan> Actors;
    };
    
    namespace VWVFeaturePlacement
    {
    	/** Copy a generic feature rule/shape to native runtime data through the existing block palette. */
    	ULTIMATEVOXELWORLDSRUNTIME_API FVWVFeatureRuntimeData Snapshot(const FVWVBiomeFeaturePlacement& Feature,const TMap<FName,uint8>& Palette);
    }
    
    struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVUndergroundSnapshot
    {
    	/** World seed/sea level and immutable cave snapshot captured before background generation. */
    	int32 Seed=0,SeaLevel=0;TSharedPtr<const FVWVCaveSnapshot,ESPMode::ThreadSafe> Caves;
    	/** Compiled independent 3D underground-biome output and selected instruction index. */
    	TArray<FVWVGraphInstruction> Selection;int32 SelectionOutput=INDEX_NONE;
    	/** Native underground eligibility, palette, ore, basin and generic feature definitions. */
    	TArray<FVWVUndergroundBiomeRuntime> Biomes;
    	/** Shared bounded immutable basin results, independent of voxel chunk loading order. */
    	TSharedPtr<FVWVUndergroundWaterCache,ESPMode::ThreadSafe> WaterCache;
    	/** Shared deterministic accepted/rejected generic feature candidate memoization. */
    	TSharedPtr<FVWVFeatureCandidateCache,ESPMode::ThreadSafe> FeatureCache;
    	/** Shared exact continuous cave-field/biome sample pages across generation jobs. */
    	TSharedPtr<FVWVUndergroundFieldCache,ESPMode::ThreadSafe> FieldCache;
    	/** Select independent underground biome at voxel XYZ using surface context and optional exact memoization. */
    	int32 Select(FVector P,float Surface,FName SurfaceBiome,FVWVUndergroundSelectionCache* Cache=nullptr) const;
    	/** Resolve continuous cave field and underground biome data at a voxel using local/shared exact samples. */
    	FVWVUndergroundSample Sample(FIntVector P,float Surface,FName SurfaceBiome,FVWVUndergroundSelectionCache* Cache=nullptr) const;
    	/** Resolve cave floor/wall/ceiling/stone palettes and ore rules for remaining solid terrain. */
    	uint8 SurfaceBlock(FIntVector P,uint8 Base,FVWVUndergroundSample Sample,const FVWVGraphEvaluationContext& Context) const;
     /** Determine which expensive classification, normal, water and region fields the authored palettes read. */
     static uint8 PaletteContextRequirements(const FVWVUndergroundBiomeRuntime& Biome);
    	/** Copy cave, biome, ore, water and generic feature settings into immutable worker data on the game thread. */
    	static TSharedPtr<const FVWVUndergroundSnapshot,ESPMode::ThreadSafe> Build(const UVWVWorldGenerationProfile* Profile,const TMap<FName,uint8>& Blocks,int32 Seed,TSharedPtr<const FVWVCaveSnapshot,ESPMode::ThreadSafe> Caves,const TMap<FName,uint8>& Fluids={},int32 FieldCacheMB=128);
    	/** Resolve a bounded static basin fluid ID; cache-only queries do not wait and bAllowBuild permits worker planning. */
    	uint8 StaticFluid(FIntVector P,TFunction<FVWVUndergroundColumn(FIntPoint)> Column,bool bAllowBuild=false) const;
    };
    
    /** Per-job bounded memoization, shared by chunk generation and voxel queries. */
    class ULTIMATEVOXELWORLDSRUNTIME_API FVWVUndergroundSampler
    {
    /** Bind job-local sampling to an immutable snapshot and native surface-column provider. */
    public:
    	FVWVUndergroundSampler(const FVWVUndergroundSnapshot& In,TFunction<FVWVUndergroundColumn(FIntPoint)> InColumn):Data(In),Column(MoveTemp(InColumn)){}
    	/** Resolve continuous cave field and underground biome data at a voxel using local/shared exact samples. */
    	FVWVUndergroundSample Sample(FIntVector P);
    	/** Reserve dense sample/column storage for a bounded region to avoid repeated hash lookups. */
    	void ReserveRegion(FIntVector Min,FIntVector Size);
    	/** Shared field hits/misses and actual field evaluations recorded by this job sampler. */
    	uint64 SharedHits=0,SharedMisses=0,EvaluatedSamples=0;
     /** Job-local basin cache hits and shared basin-cache lookups for profiling. */
     uint64 WaterRegionLocalHits=0,WaterRegionSharedLookups=0;
     /** True after a required static-water region lookup remains unresolved in this query. */
     bool bWaterPending=false;
     /** Resolve a bounded static basin fluid ID; cache-only queries do not wait and bAllowBuild permits worker planning. */
     uint8 StaticFluid(FIntVector P,bool bAllowBuild=false);
    	/** Build cave/palette graph context using the sampled field and surface column. */
    	FVWVGraphEvaluationContext Context(FIntVector P,FVWVUndergroundSample Sample);
    	/** Apply carving, underground palettes and ores to Base while preserving cave air. */
    	uint8 ApplySolid(FIntVector P,uint8 Base);
    	/** Resolve procedural support/clearance block state before persistent player overrides. */
    	uint8 ProceduralBlock(FIntVector P);
    	/** Plan deterministic generic features intersecting a bounded region; optionally keep rejected candidates/reasons. */
    	TArray<FVWVCaveFeaturePlan> PlanFeatures(FIntVector Min,FIntVector Max,bool bIncludeRejected=false);
    private:
    	/** Immutable rules and native surface-column callback bound for this job. */
    	const FVWVUndergroundSnapshot& Data;TFunction<FVWVUndergroundColumn(FIntPoint)> Column;
    	/** Sparse exact XYZ sample memoization outside the dense reserved region. */
    	TMap<FIntVector,FVWVUndergroundSample> Samples;
     /** Exact job-local graph input/weight memoization, bound to the snapshot seed/owner. */
     FVWVUndergroundSelectionCache SelectionCache;
    	/** World-voxel origin and XYZ dimensions reserved for dense sample lookup. */
    	FIntVector DenseMin=FIntVector::ZeroValue,DenseSize=FIntVector::ZeroValue;
    	/** Dense exact samples and per-cell readiness bits for the reserved region. */
    	TArray<FVWVUndergroundSample> DenseSamples;TBitArray<> DenseValid;
    	/** Read/compute an exact sample through snapshot-owned field pages using supplied column context. */
    	FVWVUndergroundSample SharedSample(FIntVector P,const FVWVUndergroundColumn& C);
     /** Read/memoize the surface column supplying elevation, biome and water for underground rules. */
     FVWVUndergroundColumn ColumnAt(FIntPoint P);
     /** Evaluate only context fields required by the authored palette/ore graphs. */
     FVWVGraphEvaluationContext BuildContext(FIntVector P,FVWVUndergroundSample S,uint8 Requirements);
     /** Dense native XY surface columns and readiness bits shared across vertical samples. */
     TArray<FVWVUndergroundColumn> DenseColumns;TBitArray<> DenseColumnValid;
     /** Job-local bounded references to immutable water basins, avoiding repeated shared lookups. */
     TMap<FIntVector,TSharedPtr<const FVWVUndergroundWaterRegion,ESPMode::ThreadSafe>> WaterRegions;
     /** Check the job-local immutable basin cache before shared-cache lookup. */
     TSharedPtr<const FVWVUndergroundWaterRegion,ESPMode::ThreadSafe> FindWaterRegion(FIntVector Key);
     /** Retain a bounded set of immutable basin results for this sampling job. */
     void RememberWaterRegion(FIntVector Key,TSharedPtr<const FVWVUndergroundWaterRegion,ESPMode::ThreadSafe> Region);
    	/** Job-local references to shared exact cave-field pages used by this sampler. */
    	TMap<FIntVector,TSharedPtr<FVWVUndergroundFieldCache::FPage,ESPMode::ThreadSafe>> FieldPages;
    };
    ```
