// Copyright 2026 ParallelBeamStudio. All Rights Reserved.
#pragma once
#include "ProceduralMeshComponent.h"
#include "PhysicsEngine/BodySetup.h"

namespace VWVMeshUpdateSafety
{
 /** PMC's vertex-update path can refit a previously cooked triangle mesh whose
  * vertex mapping differs from the current render sections. Never use that path
  * once a component has participated in collision, even after disabling it or
  * while an older async cook is completing. Keep the marker through pooling. */
 inline bool Prepare(UProceduralMeshComponent& Mesh,bool WillHaveCollision)
 {
  const FName Marker(TEXT("VWVCollisionRebuildOnly"));
  bool HadCollision=false;
  for(int32 I=0;I<Mesh.GetNumSections();++I)if(const auto* S=Mesh.GetProcMeshSection(I))HadCollision|=S->bEnableCollision;
  if(WillHaveCollision||HadCollision||
     (Mesh.ProcMeshBodySetup&&!Mesh.ProcMeshBodySetup->TriMeshGeometries.IsEmpty()))Mesh.ComponentTags.AddUnique(Marker);
  return !Mesh.ComponentHasTag(Marker);
 }
}
