// Copyright 2026 ParallelBeamStudio. All Rights Reserved.
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "VWVBuoyancyComponent.generated.h"

class AVWVWorldActor;
class UPrimitiveComponent;

USTRUCT(BlueprintType)
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVBuoyancyPoint
{
	GENERATED_BODY()
	/** Readable name for this entry; use its stable ID when linking gameplay or saved data. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy") FName Name=NAME_None;
	/** Whether this entry participates in the system. Disabling it preserves its authored configuration. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy") bool bEnabled=true;
	/** Relative to the simulated component, not the actor or world origin. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy") FVector LocalPosition=FVector::ZeroVector;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy",meta=(ClampMin="1",Units="cm",ToolTip="World-space sphere radius in centimetres. Body scale affects the point position, not this radius. Overlapping float spheres add their displacement.")) float Radius=50.f;
	/** Multiplier on lift contributed by this float point. Adjust point placement/volume before using large force multipliers. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy",meta=(ClampMin="0")) float LiftMultiplier=1.f;
};

USTRUCT(BlueprintType)
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVBuoyancyPointState
{
	GENERATED_BODY()
	/** Whether loaded voxel/fluid data was available for this sample. Unknown data must not be interpreted as a confirmed dry result. */
	UPROPERTY(BlueprintReadOnly,Category="Buoyancy") bool bDataAvailable=false;
	/** Estimated fraction of the sampled buoyancy volume under fluid, from zero (dry) to one (fully submerged). */
	UPROPERTY(BlueprintReadOnly,Category="Buoyancy") float SubmergedFraction=0;
	/** Stable fluid definition name; None indicates no fluid where supported. */
	UPROPERTY(BlueprintReadOnly,Category="Buoyancy") FName FluidId=NAME_None;
	/** Position in world space, in Unreal world units (normally centimeters). */
	UPROPERTY(BlueprintReadOnly,Category="Buoyancy") FVector WorldPosition=FVector::ZeroVector;
};

/** Pontoon-style buoyancy for a single simulated rigid body. No swimming,
 * PhysicsVolumes, water Actors, fluid edits or forced chunk loading. */
UCLASS(ClassGroup=(Voxel),meta=(BlueprintSpawnableComponent,DisplayName="VWV Buoyancy"))
class ULTIMATEVOXELWORLDSRUNTIME_API UVWVBuoyancyComponent : public UActorComponent
{
	GENERATED_BODY()
/** Initialize optional body probes and buoyancy policy; character swimming remains game-owned. */
public:
	UVWVBuoyancyComponent();
	/** Voxel world this component operates on. Configure explicitly when automatic resolution would be ambiguous. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy|World") TObjectPtr<AVWVWorldActor> VoxelWorld=nullptr;
	/** Automatically resolve a voxel world when no world reference is configured. Prefer an explicit reference when a level has multiple worlds. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy|World") bool bAutoFindWorld=true;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy|Body",meta=(ToolTip="Single simulated primitive body. Defaults to the root or first simulated primitive on the owner. Configure simulation/collision on that component yourself.")) TObjectPtr<UPrimitiveComponent> TargetComponent=nullptr;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy|Points",meta=(TitleProperty="Name",ToolTip="Spherical displacement probes. Only the first 64 entries are processed; use a few distributed points for boats.")) TArray<FVWVBuoyancyPoint> FloatPoints;
	/** Apply upward displacement/buoyancy forces to the configured simulated body. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy|Forces") bool bApplyLift=true;
	/** Apply fluid-dependent damping forces against the simulated body's linear motion. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy|Forces") bool bApplyLinearDrag=true;
	/** Apply fluid-dependent damping against the simulated body's angular motion. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy|Forces") bool bApplyAngularDrag=true;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy|Forces",meta=(ClampMin="0",ToolTip="Total lift acceleration cap in cm per second squared, distributed across float volumes. Zero disables the cap.")) float MaxLiftAcceleration=4000.f;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy|Forces",meta=(ClampMin="0",ToolTip="Linear drag acceleration cap in cm per second squared. Zero disables the cap.")) float MaxDragAcceleration=4000.f;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy|Forces",meta=(ClampMin="0",ToolTip="Angular drag acceleration cap in radians per second squared. Zero disables the cap.")) float MaxAngularDragAcceleration=20.f;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy|Forces",meta=(ToolTip="Only the owning authority applies forces. This does not implement physics replication; configure that in your game.")) bool bApplyForcesOnAuthorityOnly=true;
	/** Draw configured buoyancy sample points and their current sampling state for debugging. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy|Debug") bool bDrawDebug=false;
	/** Estimated fraction of the sampled buoyancy volume under fluid, from zero (dry) to one (fully submerged). */
	UPROPERTY(BlueprintReadOnly,Transient,Category="Buoyancy|State") float SubmergedFraction=0;
	/** Number of enabled float points with a nonzero sampled submerged volume. */
	UPROPERTY(BlueprintReadOnly,Transient,Category="Buoyancy|State") int32 WetPointCount=0;
	/** Number of enabled float points for which loaded fluid data could not be resolved. */
	UPROPERTY(BlueprintReadOnly,Transient,Category="Buoyancy|State") int32 UnknownPointCount=0;
	/** Per-point sampled availability, immersion and fluid identity for diagnostics/presentation. */
	UPROPERTY(BlueprintReadOnly,Transient,Category="Buoyancy|State") TArray<FVWVBuoyancyPointState> PointStates;
	/** Shows configured spheres without changing physics or generating terrain. */
	UFUNCTION(CallInEditor,BlueprintCallable,Category="Buoyancy|Debug") void DrawFloatPoints();
protected:
	/** Sample bounded loaded fluid surfaces and apply buoyancy/drag to a valid simulated body. */
	virtual void TickComponent(float DeltaTime,ELevelTick TickType,FActorComponentTickFunction* ThisTickFunction) override;
private:
	/** World/body auto-resolution retry deadlines in world seconds. */
	double NextWorldRetry=0,NextBodyRetry=0;
	/** Weak automatically resolved primitive body, preventing ownership/lifetime extension. */
	TWeakObjectPtr<UPrimitiveComponent> AutoBody;
	/** Resolve the configured primitive physics body or eligible owner component without generating terrain. */
	UPrimitiveComponent* ResolveBody();
};
