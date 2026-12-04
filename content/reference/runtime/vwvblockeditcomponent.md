# VWVBlockEditComponent

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVBlockEditComponent.h`

[Download exact header](../headers/runtime/VWVBlockEditComponent.h)

Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.

## UVWVBlockEditComponent { #uvwvblockeditcomponent }

`CLASS` · source line 18

Add to a replicated player Pawn or PlayerController Blueprint on both peers.
Owned RPCs carry requests; world geometry itself is generated locally.

```cpp
class ULTIMATEVOXELWORLDSRUNTIME_API UVWVBlockEditComponent : public UActorComponent;
```

??? info "Unreal metadata"

    ```cpp
    UCLASS(ClassGroup=(Voxel),meta=(BlueprintSpawnableComponent,DisplayName="VWV Block Edits"))
    ```

## UVWVBlockEditComponent::VoxelWorld { #uvwvblockeditcomponent-voxelworld }

`PROPERTY` · source line 26

Voxel world this component operates on. Configure explicitly when automatic resolution would be ambiguous.

```cpp
TObjectPtr<AVWVWorldActor> VoxelWorld=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Network Editing")
    ```

## UVWVBlockEditComponent::bAutoFindWorld { #uvwvblockeditcomponent-bautofindworld }

`PROPERTY` · source line 28

Automatically resolve a voxel world when no world reference is configured. Prefer an explicit reference when a level has multiple worlds.

```cpp
bool bAutoFindWorld=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Network Editing")
    ```

## UVWVBlockEditComponent::bEnableClientPrediction { #uvwvblockeditcomponent-benableclientprediction }

`PROPERTY` · source line 30

Allow the owning client to preview accepted local block edits before server confirmation; rejection/correction remains authoritative.

```cpp
bool bEnableClientPrediction=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Network Editing")
    ```

## UVWVBlockEditComponent::MaxPendingRequests { #uvwvblockeditcomponent-maxpendingrequests }

`PROPERTY` · source line 32

Maximum unconfirmed edit requests retained by this component before admitting more predictions.

```cpp
int32 MaxPendingRequests=32;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Network Editing",meta=(ClampMin="1",ClampMax="64"))
    ```

## UVWVBlockEditComponent::PredictionTimeout { #uvwvblockeditcomponent-predictiontimeout }

`PROPERTY` · source line 34

Seconds an unconfirmed block prediction may wait before being discarded/corrected.

```cpp
float PredictionTimeout=5.f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Network Editing",meta=(ClampMin="1"))
    ```

## UVWVBlockEditComponent::MaxEditDistance { #uvwvblockeditcomponent-maxeditdistance }

`PROPERTY` · source line 36

Maximum distance in centimeters from the actual player viewpoint to an edit target.

```cpp
float MaxEditDistance=800.f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Server Validation",meta=(ClampMin="0",Units="cm"))
    ```

## UVWVBlockEditComponent::bRequireLineOfSight { #uvwvblockeditcomponent-brequirelineofsight }

`PROPERTY` · source line 38

Require an unobstructed server-side line of sight to the requested target in addition to distance checks.

```cpp
bool bRequireLineOfSight=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Server Validation")
    ```

## UVWVBlockEditComponent::bRequirePlacementSupport { #uvwvblockeditcomponent-brequireplacementsupport }

`PROPERTY` · source line 40

Require a neighboring solid/supporting cell when placing a new block.

```cpp
bool bRequirePlacementSupport=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Server Validation")
    ```

## UVWVBlockEditComponent::MaxRequestsPerSecond { #uvwvblockeditcomponent-maxrequestspersecond }

`PROPERTY` · source line 42

Sustained edit/request admission limit per second, used to bound server request work.

```cpp
float MaxRequestsPerSecond=20.f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Server Validation",meta=(ClampMin="1",ClampMax="120"))
    ```

## UVWVBlockEditComponent::RequestBurst { #uvwvblockeditcomponent-requestburst }

`PROPERTY` · source line 44

Additional token capacity allowing a short burst of edit requests above the sustained rate.

```cpp
int32 RequestBurst=8;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Server Validation",meta=(ClampMin="1",ClampMax="32"))
    ```

## UVWVBlockEditComponent::bWorldSynchronized { #uvwvblockeditcomponent-bworldsynchronized }

`PROPERTY` · source line 46

Whether initial edited-world synchronization has caught up. Later edits or changes of interest can still require more updates.

```cpp
bool bWorldSynchronized=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Transient,Category="Network Editing")
    ```

## UVWVBlockEditComponent::bUseChunkRelevancy { #uvwvblockeditcomponent-busechunkrelevancy }

`PROPERTY` · source line 48

Server settings. Derives a 3D interest box from the authoritative pawn and world streaming radii.

```cpp
bool bUseChunkRelevancy=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Network Relevancy")
    ```

## UVWVBlockEditComponent::NetworkRelevancyPadding { #uvwvblockeditcomponent-networkrelevancypadding }

`PROPERTY` · source line 50

Extra chunk-coordinate padding around the player's normal relevant region when selecting edit records to synchronize.

```cpp
int32 NetworkRelevancyPadding=1;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Network Relevancy",meta=(ClampMin="0",ClampMax="8"))
    ```

## UVWVBlockEditComponent::MaxNetworkChunkChecksPerTick { #uvwvblockeditcomponent-maxnetworkchunkcheckspertick }

`PROPERTY` · source line 52

Maximum chunk-interest checks performed in one synchronization tick.

```cpp
int32 MaxNetworkChunkChecksPerTick=256;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Network Relevancy",meta=(ClampMin="1",ClampMax="4096"))
    ```

## UVWVBlockEditComponent::MaxNetworkCellScansPerTick { #uvwvblockeditcomponent-maxnetworkcellscanspertick }

`PROPERTY` · source line 54

Maximum edited-cell records scanned during one synchronization tick.

```cpp
int32 MaxNetworkCellScansPerTick=256;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Network Relevancy",meta=(ClampMin="64",ClampMax="4096"))
    ```

## UVWVBlockEditComponent::ReceivedNetworkRecordCount { #uvwvblockeditcomponent-receivednetworkrecordcount }

`PROPERTY` · source line 56

Cumulative number of world edit records received by this client component, for synchronization diagnostics.

```cpp
int64 ReceivedNetworkRecordCount=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Transient,Category="Network Relevancy")
    ```

## UVWVBlockEditComponent::MaxNetworkSubscriptionChecksPerTick { #uvwvblockeditcomponent-maxnetworksubscriptioncheckspertick }

`PROPERTY` · source line 58

Maximum subscription-region checks allowed in one tick while rebuilding network interest.

```cpp
int32 MaxNetworkSubscriptionChecksPerTick=4096;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Network Relevancy",meta=(ClampMin="1",ClampMax="65536"))
    ```

## UVWVBlockEditComponent::NetworkSubscriptionBudgetMs { #uvwvblockeditcomponent-networksubscriptionbudgetms }

`PROPERTY` · source line 60

Soft per-tick time budget in milliseconds for rebuilding the player's edit subscriptions.

```cpp
float NetworkSubscriptionBudgetMs=0.25f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Network Relevancy",meta=(ClampMin="0.01",ClampMax="10",Units="ms"))
    ```

## UVWVBlockEditComponent::bNetworkSubscriptionRebuilding { #uvwvblockeditcomponent-bnetworksubscriptionrebuilding }

`PROPERTY` · source line 62

True while the component is rebuilding its set of relevant edited chunks.

```cpp
bool bNetworkSubscriptionRebuilding=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Transient,Category="Network Relevancy")
    ```

## UVWVBlockEditComponent::LastNetworkSubscriptionWorkMs { #uvwvblockeditcomponent-lastnetworksubscriptionworkms }

`PROPERTY` · source line 64

Milliseconds spent on the most recent subscription rebuild update.

```cpp
float LastNetworkSubscriptionWorkMs=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Transient,Category="Network Relevancy")
    ```

## UVWVBlockEditComponent::LastNetworkSubscriptionChecks { #uvwvblockeditcomponent-lastnetworksubscriptionchecks }

`PROPERTY` · source line 66

Number of subscription checks performed by the most recent update.

```cpp
int32 LastNetworkSubscriptionChecks=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Transient,Category="Network Relevancy")
    ```

## UVWVBlockEditComponent::LastRequestFailureReason { #uvwvblockeditcomponent-lastrequestfailurereason }

`PROPERTY` · source line 68

Explains a zero request ID. Empty after a request is admitted; server decisions use OnBlockEditResult.

```cpp
FString LastRequestFailureReason;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Transient,Category="Network Editing")
    ```

## UVWVBlockEditComponent::OnBlockEditResult { #uvwvblockeditcomponent-onblockeditresult }

`PROPERTY` · source line 70

Raised when a block edit receives its server result, including rejected/prediction-corrected edits.

```cpp
FVWVBlockEditFinished OnBlockEditResult;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintAssignable,Category="Network Editing")
    ```

## UVWVBlockEditComponent::OnWorldSynchronized { #uvwvblockeditcomponent-onworldsynchronized }

`PROPERTY` · source line 72

Raised when the component completes the current edited-world synchronization phase.

```cpp
FVWVWorldSynchronized OnWorldSynchronized;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintAssignable,Category="Network Editing")
    ```

## UVWVBlockEditComponent::OnWorldSyncFailed { #uvwvblockeditcomponent-onworldsyncfailed }

`PROPERTY` · source line 74

Raised when edited-world synchronization fails; inspect the reason before retrying or presenting an error.

```cpp
FVWVWorldSyncFailed OnWorldSyncFailed;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintAssignable,Category="Network Editing")
    ```

## UVWVBlockEditComponent::RequestBlockEdit { #uvwvblockeditcomponent-requestblockedit }

`FUNCTION` · source line 76

Returns a request ID, or zero if no request was admitted locally.

```cpp
int32 RequestBlockEdit(FIntVector WorldVoxel,FName BlockId,bool bPredict=true);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="Network Editing")
    ```

## UVWVBlockEditComponent::RequestBlockEditAtHit { #uvwvblockeditcomponent-requestblockeditathit }

`FUNCTION` · source line 78

Convert a blocking voxel-world hit into a cell and submit a local player edit request. Air targets the hit voxel; placement targets the adjacent voxel. Returns a positive request ID or zero with LastRequestFailureReason; server results arrive through OnBlockEditResult.

```cpp
int32 RequestBlockEditAtHit(const FHitResult& Hit,FName BlockId,bool bPredict=true);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="Network Editing")
    ```

## UVWVBlockEditComponent::RestartWorldSynchronization { #uvwvblockeditcomponent-restartworldsynchronization }

`FUNCTION` · source line 80

Discard outstanding predictions/requests and reset client sync state so the next component update requests a fresh authoritative edit stream. Does not regenerate the world or erase saved edits.

```cpp
void RestartWorldSynchronization();
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="Network Editing")
    ```

## UVWVBlockEditComponent::RequestFluidEdit { #uvwvblockeditcomponent-requestfluidedit }

`FUNCTION` · source line 82

None removes fluid. Placement creates a full source; no speculative fluid simulation. Results use OnBlockEditResult.

```cpp
int32 RequestFluidEdit(FIntVector WorldVoxel,FName FluidId);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="Network Editing")
    ```

## UVWVBlockEditComponent::RequestFluidEditAtHit { #uvwvblockeditcomponent-requestfluideditathit }

`FUNCTION` · source line 84

Convert a blocking voxel-world hit into a fluid edit request. Adjacent selects the cell across the hit face; otherwise edits the hit cell. None clears fluid. Returns a request ID or zero; fluid simulation is not predicted locally.

```cpp
int32 RequestFluidEditAtHit(const FHitResult& Hit,FName FluidId,bool bAdjacent=true);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="Network Editing")
    ```

## UVWVBlockEditComponent::GetPendingBlockEditCount { #uvwvblockeditcomponent-getpendingblockeditcount }

`FUNCTION` · source line 86

Number of locally admitted block/fluid requests still awaiting an authoritative result or timeout. Includes requests that did not use visual prediction.

```cpp
int32 GetPendingBlockEditCount() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="Network Editing")
    ```

## Delegate signatures

```cpp
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FVWVBlockEditFinished,const FVWVBlockEditResult&,Result);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FVWVWorldSynchronized,AVWVWorldActor*,VoxelWorld);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FVWVWorldSyncFailed,const FString&,Reason);
```

## Header declarations

The complete source includes native helpers and implementation details. Private declarations are not supported public API.

??? info "Expand source header"

    ```cpp
    // Copyright 2026 ParallelBeamStudio. All Rights Reserved.
    #pragma once
    
    #include "CoreMinimal.h"
    #include "Components/ActorComponent.h"
    #include "VWVNetworkTypes.h"
    #include "VWVBlockEditComponent.generated.h"
    
    class AVWVWorldActor;
    class APawn;
    
    DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FVWVBlockEditFinished,const FVWVBlockEditResult&,Result);
    DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FVWVWorldSynchronized,AVWVWorldActor*,VoxelWorld);
    DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FVWVWorldSyncFailed,const FString&,Reason);
    
    /** Add to a replicated player Pawn or PlayerController Blueprint on both peers.
     * Owned RPCs carry requests; world geometry itself is generated locally. */
    UCLASS(ClassGroup=(Voxel),meta=(BlueprintSpawnableComponent,DisplayName="VWV Block Edits"))
    class ULTIMATEVOXELWORLDSRUNTIME_API UVWVBlockEditComponent : public UActorComponent
    {
    	GENERATED_BODY()
    /** Initialize replicated player-owned editing/synchronization with bounded admission and delivery budgets. */
    public:
    	UVWVBlockEditComponent();
    	/** Voxel world this component operates on. Configure explicitly when automatic resolution would be ambiguous. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Network Editing") TObjectPtr<AVWVWorldActor> VoxelWorld=nullptr;
    	/** Automatically resolve a voxel world when no world reference is configured. Prefer an explicit reference when a level has multiple worlds. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Network Editing") bool bAutoFindWorld=true;
    	/** Allow the owning client to preview accepted local block edits before server confirmation; rejection/correction remains authoritative. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Network Editing") bool bEnableClientPrediction=true;
    	/** Maximum unconfirmed edit requests retained by this component before admitting more predictions. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Network Editing",meta=(ClampMin="1",ClampMax="64")) int32 MaxPendingRequests=32;
    	/** Seconds an unconfirmed block prediction may wait before being discarded/corrected. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Network Editing",meta=(ClampMin="1")) float PredictionTimeout=5.f;
    	/** Maximum distance in centimeters from the actual player viewpoint to an edit target. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Server Validation",meta=(ClampMin="0",Units="cm")) float MaxEditDistance=800.f;
    	/** Require an unobstructed server-side line of sight to the requested target in addition to distance checks. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Server Validation") bool bRequireLineOfSight=true;
    	/** Require a neighboring solid/supporting cell when placing a new block. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Server Validation") bool bRequirePlacementSupport=true;
    	/** Sustained edit/request admission limit per second, used to bound server request work. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Server Validation",meta=(ClampMin="1",ClampMax="120")) float MaxRequestsPerSecond=20.f;
    	/** Additional token capacity allowing a short burst of edit requests above the sustained rate. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Server Validation",meta=(ClampMin="1",ClampMax="32")) int32 RequestBurst=8;
    	/** Whether initial edited-world synchronization has caught up. Later edits or changes of interest can still require more updates. */
    	UPROPERTY(BlueprintReadOnly,Transient,Category="Network Editing") bool bWorldSynchronized=false;
     /** Server settings. Derives a 3D interest box from the authoritative pawn and world streaming radii. */
     UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Network Relevancy") bool bUseChunkRelevancy=true;
     /** Extra chunk-coordinate padding around the player's normal relevant region when selecting edit records to synchronize. */
     UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Network Relevancy",meta=(ClampMin="0",ClampMax="8")) int32 NetworkRelevancyPadding=1;
     /** Maximum chunk-interest checks performed in one synchronization tick. */
     UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Network Relevancy",meta=(ClampMin="1",ClampMax="4096")) int32 MaxNetworkChunkChecksPerTick=256;
     /** Maximum edited-cell records scanned during one synchronization tick. */
     UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Network Relevancy",meta=(ClampMin="64",ClampMax="4096")) int32 MaxNetworkCellScansPerTick=256;
     /** Cumulative number of world edit records received by this client component, for synchronization diagnostics. */
     UPROPERTY(BlueprintReadOnly,Transient,Category="Network Relevancy") int64 ReceivedNetworkRecordCount=0;
     /** Maximum subscription-region checks allowed in one tick while rebuilding network interest. */
     UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Network Relevancy",meta=(ClampMin="1",ClampMax="65536")) int32 MaxNetworkSubscriptionChecksPerTick=4096;
     /** Soft per-tick time budget in milliseconds for rebuilding the player's edit subscriptions. */
     UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Network Relevancy",meta=(ClampMin="0.01",ClampMax="10",Units="ms")) float NetworkSubscriptionBudgetMs=0.25f;
     /** True while the component is rebuilding its set of relevant edited chunks. */
     UPROPERTY(BlueprintReadOnly,Transient,Category="Network Relevancy") bool bNetworkSubscriptionRebuilding=false;
     /** Milliseconds spent on the most recent subscription rebuild update. */
     UPROPERTY(BlueprintReadOnly,Transient,Category="Network Relevancy") float LastNetworkSubscriptionWorkMs=0;
     /** Number of subscription checks performed by the most recent update. */
     UPROPERTY(BlueprintReadOnly,Transient,Category="Network Relevancy") int32 LastNetworkSubscriptionChecks=0;
    	/** Explains a zero request ID. Empty after a request is admitted; server decisions use OnBlockEditResult. */
    	UPROPERTY(BlueprintReadOnly,Transient,Category="Network Editing") FString LastRequestFailureReason;
    	/** Raised when a block edit receives its server result, including rejected/prediction-corrected edits. */
    	UPROPERTY(BlueprintAssignable,Category="Network Editing") FVWVBlockEditFinished OnBlockEditResult;
    	/** Raised when the component completes the current edited-world synchronization phase. */
    	UPROPERTY(BlueprintAssignable,Category="Network Editing") FVWVWorldSynchronized OnWorldSynchronized;
    	/** Raised when edited-world synchronization fails; inspect the reason before retrying or presenting an error. */
    	UPROPERTY(BlueprintAssignable,Category="Network Editing") FVWVWorldSyncFailed OnWorldSyncFailed;
    	/** Returns a request ID, or zero if no request was admitted locally. */
    	UFUNCTION(BlueprintCallable,Category="Network Editing") int32 RequestBlockEdit(FIntVector WorldVoxel,FName BlockId,bool bPredict=true);
    	/** Convert a blocking voxel-world hit into a cell and submit a local player edit request. Air targets the hit voxel; placement targets the adjacent voxel. Returns a positive request ID or zero with LastRequestFailureReason; server results arrive through OnBlockEditResult. */
    	UFUNCTION(BlueprintCallable,Category="Network Editing") int32 RequestBlockEditAtHit(const FHitResult& Hit,FName BlockId,bool bPredict=true);
    	/** Discard outstanding predictions/requests and reset client sync state so the next component update requests a fresh authoritative edit stream. Does not regenerate the world or erase saved edits. */
    	UFUNCTION(BlueprintCallable,Category="Network Editing") void RestartWorldSynchronization();
    	/** None removes fluid. Placement creates a full source; no speculative fluid simulation. Results use OnBlockEditResult. */
    	UFUNCTION(BlueprintCallable,Category="Network Editing") int32 RequestFluidEdit(FIntVector WorldVoxel,FName FluidId);
    	/** Convert a blocking voxel-world hit into a fluid edit request. Adjacent selects the cell across the hit face; otherwise edits the hit cell. None clears fluid. Returns a request ID or zero; fluid simulation is not predicted locally. */
    	UFUNCTION(BlueprintCallable,Category="Network Editing") int32 RequestFluidEditAtHit(const FHitResult& Hit,FName FluidId,bool bAdjacent=true);
    	/** Number of locally admitted block/fluid requests still awaiting an authoritative result or timeout. Includes requests that did not use visual prediction. */
    	UFUNCTION(BlueprintPure,Category="Network Editing") int32 GetPendingBlockEditCount() const {return PendingRequests.Num();}
    protected:
    	/** Advance local request timeouts or server batches and bounded interest-subscription work. */
    	virtual void TickComponent(float DeltaTime,ELevelTick TickType,FActorComponentTickFunction* ThisTickFunction) override;
    	/** Cancel outstanding requests/predictions and report disconnection before shutdown. */
    	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
    private:
    	friend struct FVWVNetworkPerformanceProbe;
    	/** Validate local admission, submit a block/fluid intent and optionally preview a block; return zero with a local failure reason on rejection. */
    	int32 RequestEdit(FIntVector P,FName Id,bool bPredict,bool bFluid);
    	struct FPendingEdit {TWeakObjectPtr<AVWVWorldActor> World;FIntVector P;FGuid Generation;bool bPredicted=false;double SentAt=0;};
    	/** Locally admitted request IDs mapped to world/cell/generation, prediction flag and send timestamp until resolution/timeout. */
    	TMap<int32,FPendingEdit> PendingRequests;
    	/** Monotonic locally assigned request sequence and last sequence admitted by the server respectively. */
    	int32 NextRequestId=0,LastServerRequestId=0;
    	/** World-resolution retry, server token refill and next sync-request deadlines in world seconds. */
    	double NextWorldRetry=0,ServerTokenTime=0,NextSyncRequest=0;
    	/** Available edit rate-limit tokens, refilled according to sustained rate and burst capacity. */
    	double ServerTokens=8;
    	/** Authoritative generation and delivery session currently accepted by the owning client. */
    	FGuid ClientSyncGeneration,ClientSyncSession;
    	/** Whether client synchronization failed and awaits an explicit restart. */
    	bool bSyncFailed=false;
    	/** Weak reference to the authoritative voxel world served by this synchronization session. */
    	TWeakObjectPtr<AVWVWorldActor> ServerSyncWorld;
    	/** Generation and session identifiers attached to outgoing edit batches. */
    	FGuid ServerSyncGeneration,ServerSyncSession;
    	/** Snapshot length/cursor and next/outstanding delivery sequence for acknowledged batching. */
    	int32 SnapshotCount=0,SnapshotCursor=0,NextBatchSequence=0,WaitingBatchSequence=0;
    	/** Snapshot cursor to adopt only after the matching batch acknowledgement. */
    	int32 WaitingSnapshotCursor=0;
    	/** Current and acknowledgement-pending authoritative journal watermarks. */
    	int64 JournalCursor=0,WaitingJournalCursor=0;
    	/** Initial snapshot/delivery-ack/catch-up event flags for this server session. */
    	bool bSnapshotPhase=false,bWaitingBatch=false,bInitialSyncReported=false,bWaitingCaughtUp=false;
    	/** World seconds when the outstanding reliable batch was sent, used for timeout recovery. */
    	double BatchSentAt=0;
    	/** Resolve the owner pawn or owning Player Controller pawn, or null without a valid player. */
    	APawn* PlayerPawn() const;
    	/** Test local controller/pawn ownership permitted to originate edit requests. */
    	bool IsLocalPlayer() const;
    	/** Undo predictions and broadcast a terminal result with Reason for every outstanding request. */
    	void CancelPendingEdits(const FString& Reason);
    	/** Advance the acknowledged snapshot/journal stream with session and timeout checks. */
    	void SendServerBatch();
     /** Send the next bounded authoritative batch for relevant edited-chunk subscriptions. */
     void SendRelevantChunkBatch();
    	/** Incrementally rebuild subscriptions from authoritative pawn interests within check/time budgets. */
    	void RefreshRelevantChunks();
     /** Clear subscriptions, staging cursors and delivery diagnostics after a session/generation change. */
     void ResetChunkDelivery();
     struct FChunkDelivery {FIntVector Chunk;int64 AckRevision=0,Watermark=0;int32 Cursor=0,Count=0;bool bScanning=false;};
     /** Current per-chunk acknowledged revision, scan cursor and delivery watermark state. */
     TArray<FChunkDelivery> ChunkDelivery;
     /** Inclusive current authoritative chunk-interest bounds. */
     FIntVector InterestMin,InterestMax;
     /** Interest/pawn validity, clean-cycle tracking and a pending interest-change notice respectively. */
     bool bInterestInitialized=false,bHadInterestPawn=false,bCleanChunkCycle=true,bPendingInterestNotice=false;
     /** Known server edited-chunk index length and next subscription delivery cursor. */
     int32 KnownEditedChunkCount=0,NextDeliveryChunk=0;
     /** Chunk key to current delivery-state index for local incremental lookups. */
     TMap<FIntVector,int32> ChunkDeliveryIndices;
     /** Staged subscription delivery states built across ticks before publication. */
     TArray<FChunkDelivery> BuildingDelivery;
     /** Chunk key to staged subscription index while a rebuild is in progress. */
     TMap<FIntVector,int32> BuildingIndices;
     /** Inclusive staged interest bounds; changes restart incompatible staging work. */
     FIntVector BuildingMin,BuildingMax;
     /** Staged pawn availability and whether staged subscriptions require catch-up delivery. */
     bool bBuildingHasPawn=false,bBuildingCatchup=false;
     /** Next 3D region cell and total scan volume for bounded subscription construction. */
     int64 BuildingCell=0,BuildingVolume=0;
     /** Next/target index in the server edited-chunk key list for incremental discovery. */
     int32 BuildingKeyCursor=0,BuildingKeyTarget=0;
    	/** Reliable owner-to-server RPC that validates the world/generation and starts a fresh edited-world synchronization session. */
    	UFUNCTION(Server,Reliable) void ServerBeginWorldSync(AVWVWorldActor* World,FGuid Generation);
    	/** Reliable server-to-owning-client RPC carrying one ordered authoritative edit batch and catch-up/interest flags for the current generation and session. */
    	UFUNCTION(Client,Reliable) void ClientReceiveBlockBatch(AVWVWorldActor* World,FGuid Generation,FGuid Session,int32 Sequence,const TArray<FVWVNetworkBlockState>& States,bool bCaughtUp,bool bInterestChanged);
    	/** Reliable owner-to-server acknowledgement of one session sequence. Advances delivery only when the client successfully applied the matching batch. */
    	UFUNCTION(Server,Reliable) void ServerAcknowledgeBlockBatch(FGuid Session,int32 Sequence,bool bApplied);
    	/** Reliable server-to-owning-client request to reset synchronization for the specified generation; stale-generation restart requests are ignored. */
    	UFUNCTION(Client,Reliable) void ClientRestartWorldSync(FGuid Generation);
    	/** Reliable owner-to-server block/fluid edit request, validated for generation, monotonic request ID, rate, reach, visibility, support and gameplay permissions before application. */
    	UFUNCTION(Server,Reliable) void ServerRequestBlockEdit(AVWVWorldActor* World,FGuid Generation,int32 RequestId,FIntVector P,FName BlockId,bool bFluid);
    	/** Reliable server-to-owning-client result/correction for one edit request. Reconciles prediction and applies supplied authoritative state when available. */
    	UFUNCTION(Client,Reliable) void ClientReceiveEditResult(AVWVWorldActor* World,FGuid Generation,int32 RequestId,FIntVector P,bool bAccepted,const FString& Reason,bool bHasState,const FVWVNetworkBlockState& State);
    };
    ```
