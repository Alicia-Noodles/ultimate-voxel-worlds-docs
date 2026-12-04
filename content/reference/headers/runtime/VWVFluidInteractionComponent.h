// Copyright 2026 ParallelBeamStudio. All Rights Reserved.
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "VWVFluidInteractionTypes.h"
#include "VWVFluidInteractionComponent.generated.h"

class AVWVWorldActor;
class USceneComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FVWVImmersionEvent,const FVWVFluidImmersionState&,State);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FVWVHeadFluidEvent,const FVWVFluidPointSample&,Sample);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FVWVFluidChangedEvent,FName,PreviousFluidId,FName,FluidId);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FVWVFluidAvailabilityEvent,bool,bDataAvailable);

/** Detection/events only. Never changes movement modes, gravity, speed or velocity. */
UCLASS(ClassGroup=(Voxel),meta=(BlueprintSpawnableComponent,DisplayName="VWV Fluid Interaction"))
class ULTIMATEVOXELWORLDSRUNTIME_API UVWVFluidInteractionComponent : public UActorComponent
{
	GENERATED_BODY()
/** Initialize body/head probes without adding character movement or swimming. */
public:
	UVWVFluidInteractionComponent();
	/** Voxel world this component operates on. Configure explicitly when automatic resolution would be ambiguous. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Fluid|World") TObjectPtr<AVWVWorldActor> VoxelWorld=nullptr;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Fluid|World",meta=(ToolTip="Find the first VWV World when unassigned. Assign explicitly when using multiple voxel worlds.")) bool bAutoFindWorld=true;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Fluid|Probes",meta=(ToolTip="Anchor for custom probe offsets; defaults to the owner's root component.")) TObjectPtr<USceneComponent> ProbeComponent=nullptr;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Fluid|Probes",meta=(ToolTip="Use the character's current scaled capsule, including crouching. Falls back to custom offsets for other owners. No movement changes are made.")) bool bUseCharacterCapsule=true;
	/** Owner-relative offset in centimeters for the feet fluid sample. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Fluid|Probes") FVector FeetOffset=FVector(0,0,-86);
	/** Owner-relative offset in centimeters for the head fluid sample. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Fluid|Probes") FVector HeadOffset=FVector(0,0,86);
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Fluid|Probes",meta=(ToolTip="Optional camera/eye component for the head probe. Body immersion still uses the capsule/custom vertical segment.")) TObjectPtr<USceneComponent> HeadProbe=nullptr;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Fluid|Probes",meta=(ClampMin="1",ClampMax="17",ToolTip="Midpoint samples along the feet-to-head segment. Estimates immersed length, not exact capsule volume.")) int32 BodySamples=5;
	/** Current runtime state reported by this system. Update it through the owning component's APIs. */
	UPROPERTY(BlueprintReadOnly,Transient,Category="Fluid|State") FVWVFluidImmersionState State;
	/** Raised on a known dry-to-fluid transition with the current resolved contact state. Unavailable chunks do not synthesize a dry transition. */
	UPROPERTY(BlueprintAssignable,Category="Fluid|Events") FVWVImmersionEvent OnEnteredFluid;
	/** Raised when the sampled actor transitions out of known fluid. */
	UPROPERTY(BlueprintAssignable,Category="Fluid|Events") FVWVImmersionEvent OnExitedFluid;
	/** Contact continues but the dominant fluid changes. No dry transition is synthesized. */
	UPROPERTY(BlueprintAssignable,Category="Fluid|Events") FVWVFluidChangedEvent OnFluidChanged;
	/** Raised when the head sample transitions into known fluid, for underwater presentation or game-specific breathing rules. */
	UPROPERTY(BlueprintAssignable,Category="Fluid|Events") FVWVHeadFluidEvent OnHeadEnteredFluid;
	/** Raised when the head sample transitions out of known fluid. */
	UPROPERTY(BlueprintAssignable,Category="Fluid|Events") FVWVHeadFluidEvent OnHeadExitedFluid;
	/** Raised when the reported actor fluid-immersion state/fraction changes. */
	UPROPERTY(BlueprintAssignable,Category="Fluid|Events") FVWVImmersionEvent OnImmersionChanged;
	/** Raised when loaded fluid sample availability changes; distinguish unknown data from dry samples. */
	UPROPERTY(BlueprintAssignable,Category="Fluid|Events") FVWVFluidAvailabilityEvent OnDataAvailabilityChanged;
	/** Sample loaded voxel fluid at the configured body/head probes and publish immersion transitions. Returns false when sample data is unavailable; unknown chunks do not synthesize dry exits. Does not implement swimming movement. */
	UFUNCTION(BlueprintCallable,Category="Fluid") bool RefreshFluidState();
	UFUNCTION(BlueprintCallable,Category="Fluid",meta=(ToolTip="Explicitly clear contact and send exit events. Missing chunks alone do not synthesize exits.")) void ResetFluidState();
	/** True when the most recent state has available data and its head probe is inside a resolved fluid surface. False can also mean unavailable data; inspect State for that distinction. */
	UFUNCTION(BlueprintPure,Category="Fluid") bool IsHeadInFluid() const {return State.bDataAvailable&&State.Head.bInsideFluid;}
	virtual void Deactivate() override;
protected:
	/** Sample initial contact state when starting active. */
	virtual void BeginPlay() override;
	/** Refresh loaded fluid probes at the component tick rate while active. */
	virtual void TickComponent(float DeltaTime,ELevelTick TickType,FActorComponentTickFunction* ThisTickFunction) override;
private:
	/** World-resolution retry deadline in world seconds. */
	double NextWorldRetry=0;
	/** Reentrancy guard around sampling and dynamic event publication. */
	bool bRefreshing=false;
	/** Contact-state publication token used to stop stale/reentrant transition delivery. */
	uint32 StateRevision=0;
	/** Commit sampled immersion and emit ordered contact/type/head/availability events with reentrancy protection. */
	void PublishState(const FVWVFluidImmersionState& Next);
};
