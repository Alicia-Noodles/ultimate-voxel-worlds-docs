# VWVBuoyancyComponent

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVBuoyancyComponent.h`

[Download exact header](../headers/runtime/VWVBuoyancyComponent.h)

Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.

## FVWVBuoyancyPoint { #fvwvbuoyancypoint }

`STRUCT` · source line 11

No source description is supplied. Consult the declaration and implementation before use.

```cpp
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVBuoyancyPoint;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT(BlueprintType)
    ```

## FVWVBuoyancyPoint::Name { #fvwvbuoyancypoint-name }

`PROPERTY` · source line 16

Readable name for this entry; use its stable ID when linking gameplay or saved data.

```cpp
FName Name=NAME_None;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy")
    ```

## FVWVBuoyancyPoint::bEnabled { #fvwvbuoyancypoint-benabled }

`PROPERTY` · source line 18

Whether this entry participates in the system. Disabling it preserves its authored configuration.

```cpp
bool bEnabled=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy")
    ```

## FVWVBuoyancyPoint::LocalPosition { #fvwvbuoyancypoint-localposition }

`PROPERTY` · source line 20

Relative to the simulated component, not the actor or world origin.

```cpp
FVector LocalPosition=FVector::ZeroVector;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy")
    ```

## FVWVBuoyancyPoint::Radius { #fvwvbuoyancypoint-radius }

`PROPERTY` · source line 21

World-space sphere radius in centimetres. Body scale affects the point position, not this radius. Overlapping float spheres add their displacement.

```cpp
float Radius=50.f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy",meta=(ClampMin="1",Units="cm",ToolTip="World-space sphere radius in centimetres. Body scale affects the point position, not this radius. Overlapping float spheres add their displacement."))
    ```

## FVWVBuoyancyPoint::LiftMultiplier { #fvwvbuoyancypoint-liftmultiplier }

`PROPERTY` · source line 23

Multiplier on lift contributed by this float point. Adjust point placement/volume before using large force multipliers.

```cpp
float LiftMultiplier=1.f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy",meta=(ClampMin="0"))
    ```

## FVWVBuoyancyPointState { #fvwvbuoyancypointstate }

`STRUCT` · source line 26

No source description is supplied. Consult the declaration and implementation before use.

```cpp
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVBuoyancyPointState;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT(BlueprintType)
    ```

## FVWVBuoyancyPointState::bDataAvailable { #fvwvbuoyancypointstate-bdataavailable }

`PROPERTY` · source line 31

Whether loaded voxel/fluid data was available for this sample. Unknown data must not be interpreted as a confirmed dry result.

```cpp
bool bDataAvailable=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Buoyancy")
    ```

## FVWVBuoyancyPointState::SubmergedFraction { #fvwvbuoyancypointstate-submergedfraction }

`PROPERTY` · source line 33

Estimated fraction of the sampled buoyancy volume under fluid, from zero (dry) to one (fully submerged).

```cpp
float SubmergedFraction=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Buoyancy")
    ```

## FVWVBuoyancyPointState::FluidId { #fvwvbuoyancypointstate-fluidid }

`PROPERTY` · source line 35

Stable fluid definition name; None indicates no fluid where supported.

```cpp
FName FluidId=NAME_None;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Buoyancy")
    ```

## FVWVBuoyancyPointState::WorldPosition { #fvwvbuoyancypointstate-worldposition }

`PROPERTY` · source line 37

Position in world space, in Unreal world units (normally centimeters).

```cpp
FVector WorldPosition=FVector::ZeroVector;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Buoyancy")
    ```

## UVWVBuoyancyComponent { #uvwvbuoyancycomponent }

`CLASS` · source line 42

Pontoon-style buoyancy for a single simulated rigid body. No swimming,
PhysicsVolumes, water Actors, fluid edits or forced chunk loading.

```cpp
class ULTIMATEVOXELWORLDSRUNTIME_API UVWVBuoyancyComponent : public UActorComponent;
```

??? info "Unreal metadata"

    ```cpp
    UCLASS(ClassGroup=(Voxel),meta=(BlueprintSpawnableComponent,DisplayName="VWV Buoyancy"))
    ```

## UVWVBuoyancyComponent::VoxelWorld { #uvwvbuoyancycomponent-voxelworld }

`PROPERTY` · source line 50

Voxel world this component operates on. Configure explicitly when automatic resolution would be ambiguous.

```cpp
TObjectPtr<AVWVWorldActor> VoxelWorld=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy|World")
    ```

## UVWVBuoyancyComponent::bAutoFindWorld { #uvwvbuoyancycomponent-bautofindworld }

`PROPERTY` · source line 52

Automatically resolve a voxel world when no world reference is configured. Prefer an explicit reference when a level has multiple worlds.

```cpp
bool bAutoFindWorld=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy|World")
    ```

## UVWVBuoyancyComponent::TargetComponent { #uvwvbuoyancycomponent-targetcomponent }

`PROPERTY` · source line 53

Single simulated primitive body. Defaults to the root or first simulated primitive on the owner. Configure simulation/collision on that component yourself.

```cpp
TObjectPtr<UPrimitiveComponent> TargetComponent=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy|Body",meta=(ToolTip="Single simulated primitive body. Defaults to the root or first simulated primitive on the owner. Configure simulation/collision on that component yourself."))
    ```

## UVWVBuoyancyComponent::FloatPoints { #uvwvbuoyancycomponent-floatpoints }

`PROPERTY` · source line 54

Spherical displacement probes. Only the first 64 entries are processed; use a few distributed points for boats.

```cpp
TArray<FVWVBuoyancyPoint> FloatPoints;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy|Points",meta=(TitleProperty="Name",ToolTip="Spherical displacement probes. Only the first 64 entries are processed; use a few distributed points for boats."))
    ```

## UVWVBuoyancyComponent::bApplyLift { #uvwvbuoyancycomponent-bapplylift }

`PROPERTY` · source line 56

Apply upward displacement/buoyancy forces to the configured simulated body.

```cpp
bool bApplyLift=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy|Forces")
    ```

## UVWVBuoyancyComponent::bApplyLinearDrag { #uvwvbuoyancycomponent-bapplylineardrag }

`PROPERTY` · source line 58

Apply fluid-dependent damping forces against the simulated body's linear motion.

```cpp
bool bApplyLinearDrag=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy|Forces")
    ```

## UVWVBuoyancyComponent::bApplyAngularDrag { #uvwvbuoyancycomponent-bapplyangulardrag }

`PROPERTY` · source line 60

Apply fluid-dependent damping against the simulated body's angular motion.

```cpp
bool bApplyAngularDrag=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy|Forces")
    ```

## UVWVBuoyancyComponent::MaxLiftAcceleration { #uvwvbuoyancycomponent-maxliftacceleration }

`PROPERTY` · source line 61

Total lift acceleration cap in cm per second squared, distributed across float volumes. Zero disables the cap.

```cpp
float MaxLiftAcceleration=4000.f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy|Forces",meta=(ClampMin="0",ToolTip="Total lift acceleration cap in cm per second squared, distributed across float volumes. Zero disables the cap."))
    ```

## UVWVBuoyancyComponent::MaxDragAcceleration { #uvwvbuoyancycomponent-maxdragacceleration }

`PROPERTY` · source line 62

Linear drag acceleration cap in cm per second squared. Zero disables the cap.

```cpp
float MaxDragAcceleration=4000.f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy|Forces",meta=(ClampMin="0",ToolTip="Linear drag acceleration cap in cm per second squared. Zero disables the cap."))
    ```

## UVWVBuoyancyComponent::MaxAngularDragAcceleration { #uvwvbuoyancycomponent-maxangulardragacceleration }

`PROPERTY` · source line 63

Angular drag acceleration cap in radians per second squared. Zero disables the cap.

```cpp
float MaxAngularDragAcceleration=20.f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy|Forces",meta=(ClampMin="0",ToolTip="Angular drag acceleration cap in radians per second squared. Zero disables the cap."))
    ```

## UVWVBuoyancyComponent::bApplyForcesOnAuthorityOnly { #uvwvbuoyancycomponent-bapplyforcesonauthorityonly }

`PROPERTY` · source line 64

Only the owning authority applies forces. This does not implement physics replication; configure that in your game.

```cpp
bool bApplyForcesOnAuthorityOnly=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy|Forces",meta=(ToolTip="Only the owning authority applies forces. This does not implement physics replication; configure that in your game."))
    ```

## UVWVBuoyancyComponent::bDrawDebug { #uvwvbuoyancycomponent-bdrawdebug }

`PROPERTY` · source line 66

Draw configured buoyancy sample points and their current sampling state for debugging.

```cpp
bool bDrawDebug=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Buoyancy|Debug")
    ```

## UVWVBuoyancyComponent::SubmergedFraction { #uvwvbuoyancycomponent-submergedfraction }

`PROPERTY` · source line 68

Estimated fraction of the sampled buoyancy volume under fluid, from zero (dry) to one (fully submerged).

```cpp
float SubmergedFraction=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Transient,Category="Buoyancy|State")
    ```

## UVWVBuoyancyComponent::WetPointCount { #uvwvbuoyancycomponent-wetpointcount }

`PROPERTY` · source line 70

Number of enabled float points with a nonzero sampled submerged volume.

```cpp
int32 WetPointCount=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Transient,Category="Buoyancy|State")
    ```

## UVWVBuoyancyComponent::UnknownPointCount { #uvwvbuoyancycomponent-unknownpointcount }

`PROPERTY` · source line 72

Number of enabled float points for which loaded fluid data could not be resolved.

```cpp
int32 UnknownPointCount=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Transient,Category="Buoyancy|State")
    ```

## UVWVBuoyancyComponent::PointStates { #uvwvbuoyancycomponent-pointstates }

`PROPERTY` · source line 74

Per-point sampled availability, immersion and fluid identity for diagnostics/presentation.

```cpp
TArray<FVWVBuoyancyPointState> PointStates;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Transient,Category="Buoyancy|State")
    ```

## UVWVBuoyancyComponent::DrawFloatPoints { #uvwvbuoyancycomponent-drawfloatpoints }

`FUNCTION` · source line 76

Shows configured spheres without changing physics or generating terrain.

```cpp
void DrawFloatPoints();
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(CallInEditor,BlueprintCallable,Category="Buoyancy|Debug")
    ```

## Header declarations

The complete source includes native helpers and implementation details. Private declarations are not supported public API.

??? info "Expand source header"

    ```cpp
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
    ```
