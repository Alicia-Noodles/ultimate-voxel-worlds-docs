// Copyright 2026 ParallelBeamStudio. All Rights Reserved.
#pragma once

#include "CoreMinimal.h"
#include "VWVWorldSaveTypes.generated.h"

/** Overrides for one modified world voxel, never a generated chunk or mesh.
 * Presence flags distinguish untouched fields from explicit Air/empty fluid. */
USTRUCT(BlueprintType)
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVVoxelSaveRecord
{
	GENERATED_BODY()
	/** Cell coordinate in the voxel world's integer grid, not a position in centimeters. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Voxel") FIntVector WorldVoxel=FIntVector::ZeroValue;
	/** This record explicitly overrides the procedural block, including an intentional Air override. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Voxel") bool bHasBlockOverride=false;
	/** Stable voxel block name. Use a registered block definition ID, not a transient palette index. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Voxel") FName BlockId=TEXT("Air");
	/** This record explicitly overrides the procedural fluid, including an intentional dry/empty override. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Voxel") bool bHasFluidOverride=false;
	/** None with HasFluidOverride=true records an explicitly cleared fluid cell. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Voxel") FName FluidId=NAME_None;
	/** Saved cell fill level from zero to fifteen, independent of the solid block override. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Voxel",meta=(ClampMin="0",ClampMax="15")) uint8 FluidLevel=0;
	/** Whether the saved fluid override represents a source cell. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Voxel") bool bFluidSource=false;
	/** 0..5: +X,-X,+Y,-Y,+Z,-Z; 6: ocean reservoir; 7: stationary. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Voxel",meta=(ClampMin="0",ClampMax="7")) uint8 FluidDirection=7;
	/** Acknowledgement token within this actor's edit history, not a wall-clock time or network revision. */
	UPROPERTY(BlueprintReadOnly,SaveGame,Category="Voxel") int64 Revision=0;
};

/** Saved state/tombstone for one deterministic generated actor; no actor UObject references. */
USTRUCT(BlueprintType)
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVFeatureActorSaveRecord
{
    GENERATED_BODY()
    /** Stable deterministic identity; does not depend on chunk load order or actor object names. */
    UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Actor") FGuid PlacementId;
    /** Permanent removal of this placement. Streaming unload never sets this flag. */
    UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Actor") bool bDestroyed=false;
    /** Optional game-defined SaveGame payload supplied by the actor persistence interface. */
    UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Actor") TArray<uint8> State;
    /** Local acknowledgement revision; newer mutations survive completion of an older save request. */
    UPROPERTY(BlueprintReadOnly,SaveGame,Category="Actor") int64 Revision=0;
};

/** A bounded upsert batch for a game-owned save backend. Contains no UObject
 * references, runtime palette indices, chunk arrays or procedural mesh data. */
USTRUCT(BlueprintType)
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVWorldSaveBatch
{
	GENERATED_BODY()
	/** Current sparse voxel save contract version; restore rejects incompatible formats without an explicit migration. */
	static constexpr int32 CurrentFormatVersion=2;
	/** Version of the voxel save record format. Restore must use compatible data or an explicit migration. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Save") int32 FormatVersion=CurrentFormatVersion;
	/** Stable identity of the world whose edits this save batch contains; supplied by host persistence policy. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Save") FName WorldId=TEXT("World");
	/** Seed used to make procedural results repeatable. The effective seed must agree across generation, networking and saves. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Save") int32 WorldSeed=1337;
	/** GUID identifying this captured save batch. Pass this exact ID to Complete World Changes Save after writing succeeds or fails; it is not a per-voxel revision or a network request ID. */
	UPROPERTY(BlueprintReadOnly,SaveGame,Category="Save") FGuid RequestId;
	/** Voxel block/fluid edit changes captured in this save batch for the host to persist and acknowledge. */
	UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Save") TArray<FVWVVoxelSaveRecord> Changes;
    /** Upsert by PlacementId alongside voxel changes; retain destruction tombstones permanently. */
    UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame,Category="Save") TArray<FVWVFeatureActorSaveRecord> ActorChanges;
};
