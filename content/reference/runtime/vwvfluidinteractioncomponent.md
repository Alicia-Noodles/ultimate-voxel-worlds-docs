# VWVFluidInteractionComponent

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVFluidInteractionComponent.h`

[Download exact header](../headers/runtime/VWVFluidInteractionComponent.h)

Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.

## UVWVFluidInteractionComponent { #uvwvfluidinteractioncomponent }

`CLASS` · source line 18

Detection/events only. Never changes movement modes, gravity, speed or velocity.

```cpp
class ULTIMATEVOXELWORLDSRUNTIME_API UVWVFluidInteractionComponent : public UActorComponent;
```

??? info "Unreal metadata"

    ```cpp
    UCLASS(ClassGroup=(Voxel),meta=(BlueprintSpawnableComponent,DisplayName="VWV Fluid Interaction"))
    ```

## UVWVFluidInteractionComponent::VoxelWorld { #uvwvfluidinteractioncomponent-voxelworld }

`PROPERTY` · source line 26

Voxel world this component operates on. Configure explicitly when automatic resolution would be ambiguous.

```cpp
TObjectPtr<AVWVWorldActor> VoxelWorld=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Fluid|World")
    ```

## UVWVFluidInteractionComponent::bAutoFindWorld { #uvwvfluidinteractioncomponent-bautofindworld }

`PROPERTY` · source line 27

Find the first VWV World when unassigned. Assign explicitly when using multiple voxel worlds.

```cpp
bool bAutoFindWorld=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Fluid|World",meta=(ToolTip="Find the first VWV World when unassigned. Assign explicitly when using multiple voxel worlds."))
    ```

## UVWVFluidInteractionComponent::ProbeComponent { #uvwvfluidinteractioncomponent-probecomponent }

`PROPERTY` · source line 28

Anchor for custom probe offsets; defaults to the owner's root component.

```cpp
TObjectPtr<USceneComponent> ProbeComponent=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Fluid|Probes",meta=(ToolTip="Anchor for custom probe offsets; defaults to the owner's root component."))
    ```

## UVWVFluidInteractionComponent::bUseCharacterCapsule { #uvwvfluidinteractioncomponent-busecharactercapsule }

`PROPERTY` · source line 29

Use the character's current scaled capsule, including crouching. Falls back to custom offsets for other owners. No movement changes are made.

```cpp
bool bUseCharacterCapsule=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Fluid|Probes",meta=(ToolTip="Use the character's current scaled capsule, including crouching. Falls back to custom offsets for other owners. No movement changes are made."))
    ```

## UVWVFluidInteractionComponent::FeetOffset { #uvwvfluidinteractioncomponent-feetoffset }

`PROPERTY` · source line 31

Owner-relative offset in centimeters for the feet fluid sample.

```cpp
FVector FeetOffset=FVector(0,0,-86);
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Fluid|Probes")
    ```

## UVWVFluidInteractionComponent::HeadOffset { #uvwvfluidinteractioncomponent-headoffset }

`PROPERTY` · source line 33

Owner-relative offset in centimeters for the head fluid sample.

```cpp
FVector HeadOffset=FVector(0,0,86);
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Fluid|Probes")
    ```

## UVWVFluidInteractionComponent::HeadProbe { #uvwvfluidinteractioncomponent-headprobe }

`PROPERTY` · source line 34

Optional camera/eye component for the head probe. Body immersion still uses the capsule/custom vertical segment.

```cpp
TObjectPtr<USceneComponent> HeadProbe=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Fluid|Probes",meta=(ToolTip="Optional camera/eye component for the head probe. Body immersion still uses the capsule/custom vertical segment."))
    ```

## UVWVFluidInteractionComponent::BodySamples { #uvwvfluidinteractioncomponent-bodysamples }

`PROPERTY` · source line 35

Midpoint samples along the feet-to-head segment. Estimates immersed length, not exact capsule volume.

```cpp
int32 BodySamples=5;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Fluid|Probes",meta=(ClampMin="1",ClampMax="17",ToolTip="Midpoint samples along the feet-to-head segment. Estimates immersed length, not exact capsule volume."))
    ```

## UVWVFluidInteractionComponent::State { #uvwvfluidinteractioncomponent-state }

`PROPERTY` · source line 37

Current runtime state reported by this system. Update it through the owning component's APIs.

```cpp
FVWVFluidImmersionState State;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Transient,Category="Fluid|State")
    ```

## UVWVFluidInteractionComponent::OnEnteredFluid { #uvwvfluidinteractioncomponent-onenteredfluid }

`PROPERTY` · source line 39

Raised on a known dry-to-fluid transition with the current resolved contact state. Unavailable chunks do not synthesize a dry transition.

```cpp
FVWVImmersionEvent OnEnteredFluid;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintAssignable,Category="Fluid|Events")
    ```

## UVWVFluidInteractionComponent::OnExitedFluid { #uvwvfluidinteractioncomponent-onexitedfluid }

`PROPERTY` · source line 41

Raised when the sampled actor transitions out of known fluid.

```cpp
FVWVImmersionEvent OnExitedFluid;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintAssignable,Category="Fluid|Events")
    ```

## UVWVFluidInteractionComponent::OnFluidChanged { #uvwvfluidinteractioncomponent-onfluidchanged }

`PROPERTY` · source line 43

Contact continues but the dominant fluid changes. No dry transition is synthesized.

```cpp
FVWVFluidChangedEvent OnFluidChanged;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintAssignable,Category="Fluid|Events")
    ```

## UVWVFluidInteractionComponent::OnHeadEnteredFluid { #uvwvfluidinteractioncomponent-onheadenteredfluid }

`PROPERTY` · source line 45

Raised when the head sample transitions into known fluid, for underwater presentation or game-specific breathing rules.

```cpp
FVWVHeadFluidEvent OnHeadEnteredFluid;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintAssignable,Category="Fluid|Events")
    ```

## UVWVFluidInteractionComponent::OnHeadExitedFluid { #uvwvfluidinteractioncomponent-onheadexitedfluid }

`PROPERTY` · source line 47

Raised when the head sample transitions out of known fluid.

```cpp
FVWVHeadFluidEvent OnHeadExitedFluid;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintAssignable,Category="Fluid|Events")
    ```

## UVWVFluidInteractionComponent::OnImmersionChanged { #uvwvfluidinteractioncomponent-onimmersionchanged }

`PROPERTY` · source line 49

Raised when the reported actor fluid-immersion state/fraction changes.

```cpp
FVWVImmersionEvent OnImmersionChanged;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintAssignable,Category="Fluid|Events")
    ```

## UVWVFluidInteractionComponent::OnDataAvailabilityChanged { #uvwvfluidinteractioncomponent-ondataavailabilitychanged }

`PROPERTY` · source line 51

Raised when loaded fluid sample availability changes; distinguish unknown data from dry samples.

```cpp
FVWVFluidAvailabilityEvent OnDataAvailabilityChanged;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintAssignable,Category="Fluid|Events")
    ```

## UVWVFluidInteractionComponent::RefreshFluidState { #uvwvfluidinteractioncomponent-refreshfluidstate }

`FUNCTION` · source line 53

Sample loaded voxel fluid at the configured body/head probes and publish immersion transitions. Returns false when sample data is unavailable; unknown chunks do not synthesize dry exits. Does not implement swimming movement.

```cpp
bool RefreshFluidState();
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="Fluid")
    ```

## UVWVFluidInteractionComponent::ResetFluidState { #uvwvfluidinteractioncomponent-resetfluidstate }

`FUNCTION` · source line 54

Explicitly clear contact and send exit events. Missing chunks alone do not synthesize exits.

```cpp
void ResetFluidState();
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="Fluid",meta=(ToolTip="Explicitly clear contact and send exit events. Missing chunks alone do not synthesize exits."))
    ```

## UVWVFluidInteractionComponent::IsHeadInFluid { #uvwvfluidinteractioncomponent-isheadinfluid }

`FUNCTION` · source line 56

True when the most recent state has available data and its head probe is inside a resolved fluid surface. False can also mean unavailable data; inspect State for that distinction.

```cpp
bool IsHeadInFluid() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="Fluid")
    ```

## Delegate signatures

```cpp
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FVWVImmersionEvent,const FVWVFluidImmersionState&,State);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FVWVHeadFluidEvent,const FVWVFluidPointSample&,Sample);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FVWVFluidChangedEvent,FName,PreviousFluidId,FName,FluidId);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FVWVFluidAvailabilityEvent,bool,bDataAvailable);
```

## Header declarations

The complete source includes native helpers and implementation details. Private declarations are not supported public API.

??? info "Expand source header"

    ```cpp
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
    ```
