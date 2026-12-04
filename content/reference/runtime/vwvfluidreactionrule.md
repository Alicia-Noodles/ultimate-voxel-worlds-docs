# VWVFluidReactionRule

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVFluidReactionRule.h`

[Download exact header](../headers/runtime/VWVFluidReactionRule.h)

Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.

## EVWVFluidReactionCell { #evwvfluidreactioncell }

`ENUM` · source line 9

No source description is supplied. Consult the declaration and implementation before use.

```cpp
enum class EVWVFluidReactionCell : uint8
{
	Any,
	SourceOnly,
	FlowingOnly
};
```

??? info "Unreal metadata"

    ```cpp
    UENUM(BlueprintType)
    ```

## UVWVFluidReactionRule { #uvwvfluidreactionrule }

`CLASS` · source line 18

A reusable contact rule. A/B identify fluid roles, independent of queue order.

```cpp
class ULTIMATEVOXELWORLDSRUNTIME_API UVWVFluidReactionRule : public UPrimaryDataAsset;
```

??? info "Unreal metadata"

    ```cpp
    UCLASS(BlueprintType,meta=(DisplayName="VWV Fluid Reaction Rule"))
    ```

## UVWVFluidReactionRule::ReactionId { #uvwvfluidreactionrule-reactionid }

`PROPERTY` · source line 24

Stable name identifying this fluid reaction rule or the rule that produced an event.

```cpp
FName ReactionId=NAME_None;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Reaction")
    ```

## UVWVFluidReactionRule::bEnabled { #uvwvfluidreactionrule-benabled }

`PROPERTY` · source line 26

Whether this entry participates in the system. Disabling it preserves its authored configuration.

```cpp
bool bEnabled=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Reaction")
    ```

## UVWVFluidReactionRule::Description { #uvwvfluidreactionrule-description }

`PROPERTY` · source line 28

Author-facing explanation of this definition and its intended use. Does not affect gameplay rules.

```cpp
FText Description;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Reaction",meta=(MultiLine=true))
    ```

## UVWVFluidReactionRule::Priority { #uvwvfluidreactionrule-priority }

`PROPERTY` · source line 29

Higher priority wins when multiple rules match a cell. Ties follow the world's rule-list order.

```cpp
int32 Priority=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Reaction",meta=(ToolTip="Higher priority wins when multiple rules match a cell. Ties follow the world's rule-list order."))
    ```

## UVWVFluidReactionRule::FluidA { #uvwvfluidreactionrule-fluida }

`PROPERTY` · source line 31

First fluid definition/ID involved in this reaction pair.

```cpp
TObjectPtr<UVWVFluidDefinition> FluidA=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Contact")
    ```

## UVWVFluidReactionRule::FluidB { #uvwvfluidreactionrule-fluidb }

`PROPERTY` · source line 33

Second fluid definition/ID involved in this reaction pair.

```cpp
TObjectPtr<UVWVFluidDefinition> FluidB=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Contact")
    ```

## UVWVFluidReactionRule::CellA { #uvwvfluidreactionrule-cella }

`PROPERTY` · source line 34

SourceOnly includes ocean-reservoir cells. FlowingOnly means any non-source fluid cell, even if its flow definition is disabled.

```cpp
EVWVFluidReactionCell CellA=EVWVFluidReactionCell::Any;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Contact",meta=(ToolTip="SourceOnly includes ocean-reservoir cells. FlowingOnly means any non-source fluid cell, even if its flow definition is disabled."))
    ```

## UVWVFluidReactionRule::CellB { #uvwvfluidreactionrule-cellb }

`PROPERTY` · source line 35

SourceOnly includes ocean-reservoir cells. FlowingOnly means any non-source fluid cell, even if its flow definition is disabled.

```cpp
EVWVFluidReactionCell CellB=EVWVFluidReactionCell::Any;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Contact",meta=(ToolTip="SourceOnly includes ocean-reservoir cells. FlowingOnly means any non-source fluid cell, even if its flow definition is disabled."))
    ```

## UVWVFluidReactionRule::bAllowHorizontal { #uvwvfluidreactionrule-ballowhorizontal }

`PROPERTY` · source line 36

Allow A and B to touch along X/Y faces. Diagonal-only contact never reacts.

```cpp
bool bAllowHorizontal=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Contact",meta=(ToolTip="Allow A and B to touch along X/Y faces. Diagonal-only contact never reacts."))
    ```

## UVWVFluidReactionRule::bAllowAAboveB { #uvwvfluidreactionrule-ballowaaboveb }

`PROPERTY` · source line 38

Allow this rule when fluid A is vertically above fluid B.

```cpp
bool bAllowAAboveB=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Contact")
    ```

## UVWVFluidReactionRule::bAllowABelowB { #uvwvfluidreactionrule-ballowabelowb }

`PROPERTY` · source line 40

Allow this rule when fluid A is vertically below fluid B.

```cpp
bool bAllowABelowB=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Contact")
    ```

## UVWVFluidReactionRule::ResultBlockA { #uvwvfluidreactionrule-resultblocka }

`PROPERTY` · source line 41

Optional solid block replacing fluid A at A's voxel. Automatically consumes A. Must be a solid block with a non-Air ID.

```cpp
TObjectPtr<UVWVBlockDefinition> ResultBlockA=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Result A",meta=(ToolTip="Optional solid block replacing fluid A at A's voxel. Automatically consumes A. Must be a solid block with a non-Air ID."))
    ```

## UVWVFluidReactionRule::bConsumeFluidA { #uvwvfluidreactionrule-bconsumefluida }

`PROPERTY` · source line 42

Remove fluid A even when no result block is selected. A remaining source can refill an emptied cell later.

```cpp
bool bConsumeFluidA=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Result A",meta=(ToolTip="Remove fluid A even when no result block is selected. A remaining source can refill an emptied cell later."))
    ```

## UVWVFluidReactionRule::ResultBlockB { #uvwvfluidreactionrule-resultblockb }

`PROPERTY` · source line 43

Optional solid block replacing fluid B at B's voxel. Automatically consumes B.

```cpp
TObjectPtr<UVWVBlockDefinition> ResultBlockB=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Result B",meta=(ToolTip="Optional solid block replacing fluid B at B's voxel. Automatically consumes B."))
    ```

## UVWVFluidReactionRule::bConsumeFluidB { #uvwvfluidreactionrule-bconsumefluidb }

`PROPERTY` · source line 44

Remove fluid B when no result block is selected. Leave false to keep it as a catalyst.

```cpp
bool bConsumeFluidB=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Result B",meta=(ToolTip="Remove fluid B when no result block is selected. Leave false to keep it as a catalyst."))
    ```

## FVWVFluidReactionEvent { #fvwvfluidreactionevent }

`STRUCT` · source line 50

Completed transaction, broadcast after both cells have been updated.

```cpp
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVFluidReactionEvent;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT(BlueprintType)
    ```

## FVWVFluidReactionEvent::ReactionId { #fvwvfluidreactionevent-reactionid }

`PROPERTY` · source line 55

Stable name identifying this fluid reaction rule or the rule that produced an event.

```cpp
FName ReactionId=NAME_None;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Reaction")
    ```

## FVWVFluidReactionEvent::VoxelA { #fvwvfluidreactionevent-voxela }

`PROPERTY` · source line 57

Integer voxel coordinate of the first reacting fluid cell.

```cpp
FIntVector VoxelA=FIntVector::ZeroValue;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Reaction")
    ```

## FVWVFluidReactionEvent::VoxelB { #fvwvfluidreactionevent-voxelb }

`PROPERTY` · source line 59

Integer voxel coordinate of the second reacting fluid cell.

```cpp
FIntVector VoxelB=FIntVector::ZeroValue;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Reaction")
    ```

## FVWVFluidReactionEvent::WorldLocation { #fvwvfluidreactionevent-worldlocation }

`PROPERTY` · source line 61

World-space location associated with this event/result, in Unreal world units (normally centimeters).

```cpp
FVector WorldLocation=FVector::ZeroVector;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Reaction")
    ```

## FVWVFluidReactionEvent::FluidA { #fvwvfluidreactionevent-fluida }

`PROPERTY` · source line 63

First fluid definition/ID involved in this reaction pair.

```cpp
FName FluidA=NAME_None;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Reaction")
    ```

## FVWVFluidReactionEvent::FluidB { #fvwvfluidreactionevent-fluidb }

`PROPERTY` · source line 65

Second fluid definition/ID involved in this reaction pair.

```cpp
FName FluidB=NAME_None;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Reaction")
    ```

## FVWVFluidReactionEvent::LevelA { #fvwvfluidreactionevent-levela }

`PROPERTY` · source line 67

Fill level from zero to fifteen of fluid A when this reaction was processed.

```cpp
int32 LevelA=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Reaction")
    ```

## FVWVFluidReactionEvent::LevelB { #fvwvfluidreactionevent-levelb }

`PROPERTY` · source line 69

Fill level from zero to fifteen of fluid B when this reaction was processed.

```cpp
int32 LevelB=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Reaction")
    ```

## FVWVFluidReactionEvent::bSourceA { #fvwvfluidreactionevent-bsourcea }

`PROPERTY` · source line 71

Whether the first reacting fluid cell was a source.

```cpp
bool bSourceA=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Reaction")
    ```

## FVWVFluidReactionEvent::bSourceB { #fvwvfluidreactionevent-bsourceb }

`PROPERTY` · source line 73

Whether the second reacting fluid cell was a source.

```cpp
bool bSourceB=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Reaction")
    ```

## FVWVFluidReactionEvent::ResultBlockA { #fvwvfluidreactionevent-resultblocka }

`PROPERTY` · source line 75

Block ID produced at the first reaction cell, if this rule replaces it.

```cpp
FName ResultBlockA=NAME_None;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Reaction")
    ```

## FVWVFluidReactionEvent::ResultBlockB { #fvwvfluidreactionevent-resultblockb }

`PROPERTY` · source line 77

Block ID produced at the second reaction cell, if this rule replaces it.

```cpp
FName ResultBlockB=NAME_None;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Reaction")
    ```

## FVWVFluidReactionEvent::bConsumedA { #fvwvfluidreactionevent-bconsumeda }

`PROPERTY` · source line 79

Whether the reaction consumed or replaced fluid in the first cell.

```cpp
bool bConsumedA=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Reaction")
    ```

## FVWVFluidReactionEvent::bConsumedB { #fvwvfluidreactionevent-bconsumedb }

`PROPERTY` · source line 81

Whether the reaction consumed or replaced fluid in the second cell.

```cpp
bool bConsumedB=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Reaction")
    ```

## Header declarations

The complete source includes native helpers and implementation details. Private declarations are not supported public API.

??? info "Expand source header"

    ```cpp
    // Copyright 2026 ParallelBeamStudio. All Rights Reserved.
    #pragma once
    
    #include "CoreMinimal.h"
    #include "VWVFluidDefinition.h"
    #include "VWVBlockDefinition.h"
    #include "VWVFluidReactionRule.generated.h"
    
    UENUM(BlueprintType)
    enum class EVWVFluidReactionCell : uint8
    {
    	Any,
    	SourceOnly,
    	FlowingOnly
    };
    
    /** A reusable contact rule. A/B identify fluid roles, independent of queue order. */
    UCLASS(BlueprintType,meta=(DisplayName="VWV Fluid Reaction Rule"))
    class ULTIMATEVOXELWORLDSRUNTIME_API UVWVFluidReactionRule : public UPrimaryDataAsset
    {
    	GENERATED_BODY()
    public:
    	/** Stable name identifying this fluid reaction rule or the rule that produced an event. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Reaction") FName ReactionId=NAME_None;
    	/** Whether this entry participates in the system. Disabling it preserves its authored configuration. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Reaction") bool bEnabled=true;
    	/** Author-facing explanation of this definition and its intended use. Does not affect gameplay rules. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Reaction",meta=(MultiLine=true)) FText Description;
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Reaction",meta=(ToolTip="Higher priority wins when multiple rules match a cell. Ties follow the world's rule-list order.")) int32 Priority=0;
    	/** First fluid definition/ID involved in this reaction pair. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Contact") TObjectPtr<UVWVFluidDefinition> FluidA=nullptr;
    	/** Second fluid definition/ID involved in this reaction pair. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Contact") TObjectPtr<UVWVFluidDefinition> FluidB=nullptr;
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Contact",meta=(ToolTip="SourceOnly includes ocean-reservoir cells. FlowingOnly means any non-source fluid cell, even if its flow definition is disabled.")) EVWVFluidReactionCell CellA=EVWVFluidReactionCell::Any;
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Contact",meta=(ToolTip="SourceOnly includes ocean-reservoir cells. FlowingOnly means any non-source fluid cell, even if its flow definition is disabled.")) EVWVFluidReactionCell CellB=EVWVFluidReactionCell::Any;
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Contact",meta=(ToolTip="Allow A and B to touch along X/Y faces. Diagonal-only contact never reacts.")) bool bAllowHorizontal=true;
    	/** Allow this rule when fluid A is vertically above fluid B. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Contact") bool bAllowAAboveB=true;
    	/** Allow this rule when fluid A is vertically below fluid B. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Contact") bool bAllowABelowB=true;
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Result A",meta=(ToolTip="Optional solid block replacing fluid A at A's voxel. Automatically consumes A. Must be a solid block with a non-Air ID.")) TObjectPtr<UVWVBlockDefinition> ResultBlockA=nullptr;
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Result A",meta=(ToolTip="Remove fluid A even when no result block is selected. A remaining source can refill an emptied cell later.")) bool bConsumeFluidA=false;
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Result B",meta=(ToolTip="Optional solid block replacing fluid B at B's voxel. Automatically consumes B.")) TObjectPtr<UVWVBlockDefinition> ResultBlockB=nullptr;
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Result B",meta=(ToolTip="Remove fluid B when no result block is selected. Leave false to keep it as a catalyst.")) bool bConsumeFluidB=false;
    	/** Return the stable primary asset identity used by Unreal asset management; independent of transient voxel palette indices. */
    	virtual FPrimaryAssetId GetPrimaryAssetId() const override {return FPrimaryAssetId(TEXT("VoxelFluidReaction"),GetFName());}
    };
    
    /** Completed transaction, broadcast after both cells have been updated. */
    USTRUCT(BlueprintType)
    struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVFluidReactionEvent
    {
    	GENERATED_BODY()
    	/** Stable name identifying this fluid reaction rule or the rule that produced an event. */
    	UPROPERTY(BlueprintReadOnly,Category="Reaction") FName ReactionId=NAME_None;
    	/** Integer voxel coordinate of the first reacting fluid cell. */
    	UPROPERTY(BlueprintReadOnly,Category="Reaction") FIntVector VoxelA=FIntVector::ZeroValue;
    	/** Integer voxel coordinate of the second reacting fluid cell. */
    	UPROPERTY(BlueprintReadOnly,Category="Reaction") FIntVector VoxelB=FIntVector::ZeroValue;
    	/** World-space location associated with this event/result, in Unreal world units (normally centimeters). */
    	UPROPERTY(BlueprintReadOnly,Category="Reaction") FVector WorldLocation=FVector::ZeroVector;
    	/** First fluid definition/ID involved in this reaction pair. */
    	UPROPERTY(BlueprintReadOnly,Category="Reaction") FName FluidA=NAME_None;
    	/** Second fluid definition/ID involved in this reaction pair. */
    	UPROPERTY(BlueprintReadOnly,Category="Reaction") FName FluidB=NAME_None;
    	/** Fill level from zero to fifteen of fluid A when this reaction was processed. */
    	UPROPERTY(BlueprintReadOnly,Category="Reaction") int32 LevelA=0;
    	/** Fill level from zero to fifteen of fluid B when this reaction was processed. */
    	UPROPERTY(BlueprintReadOnly,Category="Reaction") int32 LevelB=0;
    	/** Whether the first reacting fluid cell was a source. */
    	UPROPERTY(BlueprintReadOnly,Category="Reaction") bool bSourceA=false;
    	/** Whether the second reacting fluid cell was a source. */
    	UPROPERTY(BlueprintReadOnly,Category="Reaction") bool bSourceB=false;
    	/** Block ID produced at the first reaction cell, if this rule replaces it. */
    	UPROPERTY(BlueprintReadOnly,Category="Reaction") FName ResultBlockA=NAME_None;
    	/** Block ID produced at the second reaction cell, if this rule replaces it. */
    	UPROPERTY(BlueprintReadOnly,Category="Reaction") FName ResultBlockB=NAME_None;
    	/** Whether the reaction consumed or replaced fluid in the first cell. */
    	UPROPERTY(BlueprintReadOnly,Category="Reaction") bool bConsumedA=false;
    	/** Whether the reaction consumed or replaced fluid in the second cell. */
    	UPROPERTY(BlueprintReadOnly,Category="Reaction") bool bConsumedB=false;
    };
    
    /** Native cached IDs/conditions only; no per-cell asset references. */
    struct FVWVFluidReactionRuntimeRule
    {
    	/** Stable reaction/fluid/result-block names retained for gameplay events and authoritative writes. */
    	FName Id,FluidAName,FluidBName,BlockAName,BlockBName;
    	/** Higher-priority eligible contact rules resolve before lower-priority rules. */
    	int32 Priority=0;
    	/** Resolved runtime fluid/block IDs and allowed contact-axis bit mask. */
    	uint8 FluidA=0,FluidB=0,BlockA=0,BlockB=0,ContactMask=7;
    	/** Source/flow filters for each oriented side of the contacting pair. */
    	EVWVFluidReactionCell CellA=EVWVFluidReactionCell::Any,CellB=EVWVFluidReactionCell::Any;
    	/** Whether each side fluid is consumed when no replacement block is authored. */
    	bool bConsumeA=false,bConsumeB=false;
    	/** Pack an ordered pair of runtime fluid IDs for rule lookup; publication handles allowed orientations. */
    	static uint16 PairKey(uint8 A,uint8 B) {return uint16((uint32(A)<<8)|uint32(B));}
    	/** Test whether a nonempty cell satisfies the rule source/flow condition; non-source cells match FlowingOnly. */
    	static bool Matches(EVWVFluidReactionCell Condition,FVWVFluidVoxelData Cell)
    	{
    		return !Cell.IsEmpty()&&(Condition==EVWVFluidReactionCell::Any||
    			(Condition==EVWVFluidReactionCell::SourceOnly&&Cell.IsSource())||
    			(Condition==EVWVFluidReactionCell::FlowingOnly&&!Cell.IsSource()));
    	}
    };
    ```
