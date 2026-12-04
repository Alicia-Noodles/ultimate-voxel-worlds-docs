# VWVOceanOpeningCache

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVOceanOpeningCache.h`

[Download exact header](../headers/runtime/VWVOceanOpeningCache.h)

Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.

## Native helpers

This header exposes native helpers rather than reflected Blueprint members. The full declaration below is authoritative.

## Header declarations

The complete source includes native helpers and implementation details. Private declarations are not supported public API.

??? info "Expand source header"

    ```cpp
    // Copyright 2026 ParallelBeamStudio. All Rights Reserved.
    #pragma once
    #include "CoreMinimal.h"
    #include "HAL/CriticalSection.h"
    #include "Misc/ScopeLock.h"
    
    /** Snapshot-owned, bounded memo of vertically ocean-connected carved columns.
     * Graph sampling never reads loaded chunks. A solid roof terminates the water column. */
    class FVWVOceanOpeningCache
    {
    public:
    	/** Zero disables retention without changing the resolved water volume. */
    	explicit FVWVOceanOpeningCache(int32 Capacity):MaximumColumns(FMath::Max(0,Capacity)){}
    	/** Nonblocking read for derived queries; false means not computed, not a dry cave. */
    	bool Find(FIntPoint XY,int32 Surface,int32 MinimumZ,int64& Floor) const
    	{
    		FScopeLock Lock(&Mutex);
    		if(const auto* E=Columns.Find(XY);E&&E->Surface==Surface&&E->MinimumZ==MinimumZ){Floor=E->Floor;return true;}
    		return false;
    	}
    	/** Worker-only bounded vertical scan from the original seabed to the first solid cell. */
    	int64 Resolve(FIntPoint XY,int32 Surface,int32 MinimumZ,TFunctionRef<bool(FIntVector)> IsCarvedAir)
    	{
    		int64 Floor;if(Find(XY,Surface,MinimumZ,Floor))return Floor;
    		Floor=int64(MinimumZ)-1;
    		for(int64 Z=Surface;Z>=MinimumZ;--Z)if(!IsCarvedAir({XY.X,XY.Y,int32(Z)})){Floor=Z;break;}
    		if(MaximumColumns>0)
    		{
    			FScopeLock Lock(&Mutex);
    			if(Columns.Num()>=MaximumColumns)Columns.Reset();
    			Columns.Add(XY,{Surface,MinimumZ,Floor});
    		}
    		return Floor;
    	}
    private:
    	struct FEntry{int32 Surface,MinimumZ;int64 Floor;};
    	int32 MaximumColumns;
    	mutable FCriticalSection Mutex;
    	TMap<FIntPoint,FEntry> Columns;
    };
    ```
