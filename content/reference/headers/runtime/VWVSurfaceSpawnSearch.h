// Copyright 2026 ParallelBeamStudio. All Rights Reserved.
#pragma once
#include "CoreMinimal.h"

namespace VWVSurfaceSpawn
{
/** Deterministic bounded-search ordering; every signed XY grid offset occurs once. */
inline FIntPoint Offset(int32 Index)
{
 if(Index<=0)return FIntPoint::ZeroValue;
 const int32 R=FMath::CeilToInt((FMath::Sqrt(double(Index)+1.)-1.)*.5);
 const int64 Inner=int64(2*R-1)*(2*R-1);const int32 K=int32(int64(Index)-Inner),Side=2*R;
 if(K<Side)return {-R+K,-R};
 if(K<2*Side)return {R,-R+K-Side};
 if(K<3*Side)return {R-(K-2*Side),R};
 return {-R,R-(K-3*Side)};
}
}
