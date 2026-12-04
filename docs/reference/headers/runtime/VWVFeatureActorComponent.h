// Copyright 2026 ParallelBeamStudio. All Rights Reserved.
#pragma once
#include "Components/ActorComponent.h"
#include "VWVFeatureShapeAsset.h"
#include "VWVWorldSaveTypes.h"
#include "VWVFeatureActorComponent.generated.h"
class AVWVWorldActor;
struct FStreamableHandle;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FVWVFeatureActorSpawned,AActor*,Actor,FGuid,PlacementId);
/** Authority-owned actor lifecycle for existing deterministic feature placements. */
UCLASS(ClassGroup=(Voxel),meta=(BlueprintSpawnableComponent))
class ULTIMATEVOXELWORLDSRUNTIME_API UVWVFeatureActorComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    UVWVFeatureActorComponent();
    /** Extra gate for loading an existing world: release only after all actor records are restored. */
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Feature Actors") bool bWaitForSaveRestore=false;
    /** Enable spawning and retaining generated actors on the authority. Disabling retires live actors without destroying their placements. */
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Feature Actors") bool bEnableActorFeatures=true;
    /** Horizontal chunk radius around authority streaming centers, additionally limited by collision readiness. */
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Feature Actors",meta=(ClampMin="0")) int32 ActivationRadius=3;
    /** Maximum spawn/load/retirement attempts per component tick. Successful actor construction returns control immediately. */
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Feature Actors",meta=(ClampMin="1")) int32 ActorOperationsPerTick=2;
    /** Maximum simultaneously active generated actors for this world. */
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Feature Actors",meta=(ClampMin="1")) int32 MaxActiveActors=512;
    /** Game-thread work budget in milliseconds. One actor construction cannot be interrupted. */
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Feature Actors",meta=(ClampMin="0.1")) float WorkBudgetMs=.5f;
    /** Delay before retrying a blocked spawn or waiting for an actor class to load. */
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Feature Actors",meta=(ClampMin="0.1")) float SpawnRetrySeconds=1;
    /** Force generated actors to replicate. Their own RPC/interaction authority rules still apply. */
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Feature Actors") bool bReplicateSpawnedActors=true;
    /** Bounds actor readiness work and rejects oversized support regions. */
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Feature Actors",meta=(ClampMin="1")) int32 MaxRequiredTerrainChunks=64;
    /** Maximum serialized custom state per actor; failed capture pins the actor instead of discarding state. */
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Feature Actors|Saving",meta=(ClampMin="1")) int32 MaxActorStateBytes=1048576;
    /** Raised on the authority after actor construction and optional saved-state restoration. */
    UPROPERTY(BlueprintAssignable,Category="Feature Actors") FVWVFeatureActorSpawned OnActorSpawned;
    /** Release the spawn gate after all actor save batches are restored, or when explicitly starting a new world. */
    UFUNCTION(BlueprintCallable,Category="Feature Actors|Saving") void FinishRestoringActors(){bWaitForSaveRestore=false;}
    /** Capture custom state after contents/ownership changes. Authority only. Destruction is tracked automatically. */
    UFUNCTION(BlueprintCallable,Category="Feature Actors|Saving") bool MarkActorStateDirty(AActor* Actor);
    /** Return the deterministic placement ID of a live generated actor on the authority. */
    UFUNCTION(BlueprintPure,Category="Feature Actors") FGuid GetPlacementId(AActor* Actor) const;
    /** Return whether a permanent destruction tombstone exists for this placement. */
    UFUNCTION(BlueprintPure,Category="Feature Actors|Saving") bool IsPlacementDestroyed(FGuid Id) const;
    /** Number of actor-state/tombstone records still awaiting save acknowledgement. */
    UFUNCTION(BlueprintPure,Category="Feature Actors|Saving") int32 GetPendingActorSaveCount() const {return Dirty.Num();}
    /** Number of currently active authority-owned generated actors. */
    UFUNCTION(BlueprintPure,Category="Feature Actors") int32 GetActiveActorCount() const {return Active.Num();}
    /** Save a permanent removal even if the owning chunk is currently unloaded. Authority only. */
    UFUNCTION(BlueprintCallable,Category="Feature Actors|Saving") bool MarkPlacementDestroyed(FGuid Id);
    static FGuid MakePlacementId(FName WorldId,int32 Seed,const FVWVFeatureActorPlan& Plan);
    void SetChunkPlans(FIntVector Chunk,TArray<FVWVFeatureActorPlan>&& InPlans);
    void ResetStreaming(bool bCaptureState=true);
    bool CaptureAllActive();
    bool ValidateRestore(const TArray<FVWVFeatureActorSaveRecord>& Changes,FString& Error) const;
    void RestoreRecords(const TArray<FVWVFeatureActorSaveRecord>& Changes);
    void CapturePending(int32 Max,TArray<FVWVFeatureActorSaveRecord>& Out);
    void CompletePending(const TArray<TPair<FGuid,int64>>& Versions,bool bSuccess);
    void QueueAllRecords();
    void GetAllRecords(TArray<FVWVFeatureActorSaveRecord>& Out) const;
    virtual void TickComponent(float Delta,ELevelTick Type,FActorComponentTickFunction* Tick) override;
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;
private:
    struct FPlanned {FVWVFeatureActorPlan Plan;FIntVector Chunk;double RetryAt=0;};
    TMap<FGuid,FPlanned> Plans;
    TArray<FGuid> PlanOrder;int32 PlanCursor=0;
    bool bCapturingState=false;
    /** Authority-spawned actors indexed by stable placement identity while active. */
    UPROPERTY(Transient) TMap<FGuid,TObjectPtr<AActor>> Active;
    /** Persistent generated-actor state and destruction tombstones, independent of chunk residency. */
    UPROPERTY(SaveGame) TMap<FGuid,FVWVFeatureActorSaveRecord> Records;
    TMap<FGuid,int64> Dirty;
    TArray<FGuid> DirtyOrder;int32 DirtyHead=0;
    int64 Revision=0;
    TMap<TWeakObjectPtr<AActor>,FGuid> Reverse;
    TSet<FGuid> Retiring;
    TMap<FSoftClassPath,TSharedPtr<FStreamableHandle>> ClassLoads;
    AVWVWorldActor* WorldActor() const;
    bool Desired(const FPlanned& Entry) const;
    bool Ready(const FVWVFeatureActorPlan& Plan) const;
    void Retire(FGuid Id,bool bCapture);
    void Store(FVWVFeatureActorSaveRecord Record);
    /** Record gameplay destruction as a tombstone; retirement and teardown use their separate path. */
    UFUNCTION() void ActorDestroyed(AActor* Actor);
};
