// Copyright 2026 ParallelBeamStudio. All Rights Reserved.
#pragma once
#include "CoreMinimal.h"

/** Game-thread retry timing for one resident chunk. This changes scheduling, never water classification. */
struct FVWVOceanRefreshRetry
{
 /** Earliest timed retry in monotonic seconds; repeated stalls back off to the configured ceiling. */
 double NextTime=0;
 /** Completed shared terrain-field revision observed by the last attempt. */
 uint64 FieldRevision=0;
 /** Consecutive attempts without a resolved cell or an advanced native search frontier. */
 uint8 Stalls=0;
 /** Cold field arrivals can wake a waiting attempt before its timer, without waking budget-limited searches. */
 bool WaitingForFields=false;
 bool IsDue(double Now,uint64 Fields)const{return Now>=NextTime||(WaitingForFields&&Fields!=FieldRevision);}
 void Complete(double Now,bool Progress,bool Limited,bool Waiting,uint64 Fields,double Minimum,double Maximum)
 {
  Minimum=FMath::Max(.001,Minimum);Maximum=FMath::Max(Minimum,Maximum);
  Stalls=Progress?0:uint8(FMath::Min(int32(Stalls)+1,30));
  const double Delay=Progress?Minimum:Limited?Maximum:FMath::Min(Maximum,Minimum*double(uint32(1)<<FMath::Max(0,int32(Stalls)-1)));
  NextTime=Now+Delay;FieldRevision=Fields;WaitingForFields=Waiting&&!Limited;
 }
};
