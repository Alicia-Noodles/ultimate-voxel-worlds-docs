// Copyright 2026 ParallelBeamStudio. All Rights Reserved.
#pragma once

#include "CoreMinimal.h"
#include "VWVWorldSaveTypes.h"
#include "VWVNetworkTypes.generated.h"

/** Only the seed is generation configuration. GenerationId rejects stale jobs,
 * edit requests and packets belonging to a previous incarnation of the world. */
USTRUCT(BlueprintType)
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVNetworkWorldState
{
	GENERATED_BODY()
	/** Authoritative world seed carried by the network world state. */
	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Networking") int32 Seed=1337;
	/** Unique identity of this generated world instance. Requests from another generation must not modify this one. */
	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Networking") FGuid GenerationId;
};

/** Reuses sparse override fields, but keeps network ordering separate from save acknowledgement. */
USTRUCT()
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVNetworkBlockState
{
	GENERATED_BODY()
	/** BlockId also supplies the resolved block for a correction without a persistent override. */
	UPROPERTY() FVWVVoxelSaveRecord Cell;
	/** Server-assigned monotonic edit ordering for this cell state. Independent of disk-save acknowledgement revisions and compared only within the matching generation. */
	UPROPERTY() int64 NetworkRevision=0;
};

USTRUCT(BlueprintType)
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVBlockEditResult
{
	GENERATED_BODY()
	/** Positive request sequence assigned by the owning edit component and echoed by the server. Zero means no request was admitted; stale or reused IDs are rejected by server validation. */
	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Networking") int32 RequestId=0;
	/** Cell coordinate in the voxel world's integer grid, not a position in centimeters. */
	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Networking") FIntVector WorldVoxel=FIntVector::ZeroValue;
	/** Whether the server accepted the requested world edit. */
	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Networking") bool bAccepted=false;
	/** Whether the owning client previewed this request before its authoritative result arrived. */
	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Networking") bool bWasPredicted=false;
	/** Human-readable reason for an edit rejection or synchronization failure. */
	UPROPERTY(BlueprintReadOnly, Category="Voxel World|Networking") FString Reason;
};

struct FVWVClientBlockPrediction
{
	/** Monotonic owning-client request sequence whose block preview is active. */
	int32 RequestId=0;
	/** Stable block name temporarily shown for the unconfirmed local intent. */
	FName PredictedBlock;
	/** Latest known server block name to restore when prediction ends/rejects. */
	FName AuthoritativeBlock;
};

struct FVWVNetworkJournalEntry
{
	/** Authoritative generation-local network revision of this journal event. */
	int64 Revision=0;
	/** Index into the world authoritative edit-record array for this journal event. */
	int32 StateIndex=INDEX_NONE;
};
