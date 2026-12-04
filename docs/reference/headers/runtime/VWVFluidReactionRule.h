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
