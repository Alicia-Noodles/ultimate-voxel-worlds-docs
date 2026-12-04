# VWVMeshCommitBatch

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVMeshCommitBatch.h`

[Download exact header](../headers/runtime/VWVMeshCommitBatch.h)

Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.

## Native helpers

This header exposes native helpers rather than reflected Blueprint members. The full declaration below is authoritative.

## Header declarations

The complete source includes native helpers and implementation details. Private declarations are not supported public API.

??? info "Expand source header"

    ```cpp
    // Copyright 2026 ParallelBeamStudio. All Rights Reserved.
    #pragma once
    
    #include "VWVWorldActor.h"
    #include "ProceduralMeshComponent.h"
    
    /** Native preparation only: safe on mesh workers, no UObject access. */
    namespace VWVMeshCommit
    {
     /** Build native PMC vertices/indices/bounds without UObjects, preserving default tangents and unused UVs. */
     inline TSharedPtr<FProcMeshSection,ESPMode::ThreadSafe> PrepareSection(const FVWVChunkMeshSection& In)
     {
      auto Out=MakeShared<FProcMeshSection,ESPMode::ThreadSafe>();
      Out->ProcVertexBuffer.SetNum(In.V.Num());Out->ProcIndexBuffer.Reserve(In.I.Num());
      for(int32 I=0;I<In.V.Num();++I)
      {
       auto& V=Out->ProcVertexBuffer[I];V.Position=In.V[I];Out->SectionLocalBox+=V.Position;
       if(In.N.IsValidIndex(I))V.Normal=In.N[I];
       if(In.UV.IsValidIndex(I))V.UV0=In.UV[I];
       if(In.FlowUV.IsValidIndex(I))V.UV1=In.FlowUV[I];
       if(In.Colors.IsValidIndex(I))V.Color=In.Colors[I];
      }
      for(int32 I:In.I)Out->ProcIndexBuffer.Add(uint32(I));
      return Out;
     }
     /** Prepare upload buffers for nonempty outputs without mutating immutable cached plane/band geometry. */
     inline void Prepare(TArray<FVWVChunkMeshSection>& Sections)
     {for(auto& S:Sections)if(!S.I.IsEmpty())S.Prepared=PrepareSection(S);}
    
     /** Game-thread transaction using PMC's public mutable-section API. Publish once
      * after all sections are final: bounds, render state and fresh collision cooking
      * see a coherent component. Never use the collision vertex-refit path.
      * Growing PMC's private section array needs one empty allocation publication;
      * established components require only the final publication. */
     class FBatch
     {
      /** Game-thread procedural component whose section changes are being staged. */
      UProceduralMeshComponent& Mesh;
      /** Final replacement/empty sections keyed by stable material-section index until Flush. */
      TMap<int32,TSharedPtr<FProcMeshSection,ESPMode::ThreadSafe>> Pending;
     public:
      /** Publication requests that leave nonempty collision geometry; not collision-removal requests or asynchronous completion callbacks. */
      int32 CollisionRefreshes=0;
      /** Begin a game-thread replacement transaction for one procedural mesh component. */
      explicit FBatch(UProceduralMeshComponent& In):Mesh(In){check(IsInGameThread());}
      /** Stage prepared geometry and final collision flags; publish only on Flush. */
      void Replace(int32 Index,const FVWVChunkMeshSection& S,bool Collision)
      {
       auto Data=S.Prepared?S.Prepared:PrepareSection(S);
       Data->bEnableCollision=Collision;Pending.Add(Index,MoveTemp(Data));
      }
      /** Stage an empty section at a stable material index without refreshing immediately. */
      void Clear(int32 Index){Pending.Add(Index,MakeShared<FProcMeshSection,ESPMode::ThreadSafe>());}
      /** Publish coherent sections through PMC APIs; established storage refreshes once and growth needs an extra allocation refresh. Return refresh requests. */
      int32 Flush()
      {
       if(Pending.IsEmpty())return 0;
       int32 Last=0;for(const auto& E:Pending)Last=FMath::Max(Last,E.Key);
       int32 Refreshes=0;
       if(Last>=Mesh.GetNumSections())
       {
        // Preserve existing collision while allocating slots; no partial new
        // geometry is published before the coherent final transaction below.
        if(Mesh.ContainsPhysicsTriMeshData(false))++CollisionRefreshes;
        Mesh.SetProcMeshSection(Last,FProcMeshSection());++Refreshes;
       }
       for(auto& E:Pending)if(E.Key!=Last)*Mesh.GetProcMeshSection(E.Key)=MoveTemp(*E.Value);
       Mesh.SetProcMeshSection(Last,*Pending.FindChecked(Last));++Refreshes;
       if(Mesh.ContainsPhysicsTriMeshData(false))++CollisionRefreshes;
       Pending.Reset();return Refreshes;
      }
     };
    }
    ```
