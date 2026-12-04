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
