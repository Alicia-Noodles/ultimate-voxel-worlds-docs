# VWVChunkMesher

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVChunkMesher.h`

[Download exact header](../headers/runtime/VWVChunkMesher.h)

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
    #include "Containers/ArrayView.h"
    #include "VWVFluidDefinition.h"
    struct FVWVChunkMeshSection;
    
    /** Immutable native routing only; workers never inspect material UObjects. */
    struct FVWVTerrainSectionLayout
    {
    	/** Flattened runtime block/orientation to render-section routing, using block index times three plus orientation. */
    	TArray<int32> SectionForBlockFace;
    	/** Final collision policy per render section; unequal policies never share compact sections. */
    	TArray<uint8> Collision;
    	/** True for exact material/collision batching; false retains legacy block/orientation indices. */
    	bool bCompact=false;
    };
    
    namespace VWVChunkMesher
    {
    	/** Corner order (0,0),(1,0),(1,1),(0,1). Shared samples give adjacent cells identical edges. */
    	struct FFluidSurface
    	{
    		/** Shared corner heights in cell units (0..1), ordered (0,0),(1,0),(1,1),(0,1). */
    		float Heights[4]={1,1,1,1};
    		/** One normalized surface normal per matching fluid corner. */
    		FVector Normals[4]={FVector::UpVector,FVector::UpVector,FVector::UpVector,FVector::UpVector};
    	};
    	/** Read receives center-local voxel coordinates, including a one-cell halo in X/Y and +Z. */
    	ULTIMATEVOXELWORLDSRUNTIME_API FFluidSurface BuildFluidSurface(FIntVector Local,FVWVFluidVoxelData Fluid,
    		TFunctionRef<void(FIntVector,uint8&,FVWVFluidVoxelData&)> Read);
    	/** Append one exposed fluid face with shared slopes, normals, voxel UV0 and flow UV1; omit compatible adjacent fluid coverage. */
    	ULTIMATEVOXELWORLDSRUNTIME_API void AddFluidFace(FIntVector Local,int32 Face,FVWVFluidVoxelData Fluid,
    		FVWVFluidVoxelData Neighbor,bool bNeighborSolid,float VoxelSize,FColor Color,FVWVChunkMeshSection& Section,const FFluidSurface* Surface=nullptr);
    	/** Exposed unit-face coverage and emitted quad count respectively, after internal fluid culling. */
    	struct FFluidMeshStats { int64 UnitFaces=0,Quads=0; };
    	/** Same padded snapshot as terrain. Only full stationary source cells merge;
    	 * sloped/moving cells retain shared-corner geometry and per-cell flow metadata.
    	 * No merging across fluid IDs or chunk boundaries. UV0 tiles per voxel. */
    	ULTIMATEVOXELWORLDSRUNTIME_API FFluidMeshStats BuildFluidMesh(FIntVector Size,const TArray<uint8>& PaddedBlocks,
    		const TArray<FVWVFluidVoxelData>& PaddedFluids,float VoxelSize,const TArray<FColor>& Colors,
    		const TArray<uint8>& MergeableFluids,TArray<FVWVChunkMeshSection>& Sections);
    	/** Face order +X,-X,+Y,-Y,+Z,-Z. Width/Height follow the quad's geometric
    	 * edges; all vertical textures are upright and readable from outside.
    	 * Top/bottom retain their established UV orientation. */
    	inline FVector2D FaceUV(int32 Face,int32 Corner,double Width=1.,double Height=1.)
    	{
    		const bool UHigh=Corner==1||Corner==2,VHigh=Corner>=2;
    		if(Face==1||Face==2)return FVector2D(VHigh?0.:Height,UHigh?0.:Width);
    		if(Face<4)return FVector2D(UHigh?Width:0.,VHigh?0.:Height);
    		return FVector2D(UHigh?Width:0.,VHigh?Height:0.);
    	}
    	/** Borrowed only during BuildPaddedSnapshot. No fluid array means authoritative empty fluid. */
    	struct FChunkView
    	{
    		/** Borrowed loaded solid palette data, valid only while the game thread copies the padded snapshot. */
    		const TArray<uint8>* Blocks=nullptr;
    		/** Borrowed optional compact fluid data; null means authoritative empty fluid for the loaded chunk. */
    		const TArray<FVWVFluidVoxelData>* Fluids=nullptr;
    	};
    	/** Number of six loaded face slabs reused and individual fallback cells evaluated during padding. */
    	struct FSnapshotStats { int32 LoadedFaces=0,FallbackCells=0; };
    	/** Neighbors are +X,-X,+Y,-Y,+Z,-Z. Fallback receives center-local voxel coordinates.
    	 * Optional 27 chunk views complete padding edges/corners for sloped fluid sampling.
    	 * Their index is ((offset.Z+1)*3+offset.Y+1)*3+offset.X+1, offsets -1..1.
    	 * Without them only the interior/six face slabs are populated, as before.
    	 * Returned arrays own all data before worker dispatch. */
    	ULTIMATEVOXELWORLDSRUNTIME_API FSnapshotStats BuildPaddedSnapshot(FIntVector Size,FChunkView Center,
    		TConstArrayView<FChunkView> Neighbors,TFunctionRef<void(FIntVector,uint8&,FVWVFluidVoxelData&)> Fallback,
    		TArray<uint8>& Blocks,TArray<FVWVFluidVoxelData>& Fluids,TConstArrayView<FChunkView> FluidNeighbors={});
    	/** Padded blocks include a one-cell halo. Only coplanar faces of identical
    	 * block/material orientation and debug color merge. UVs tile per voxel. */
    	ULTIMATEVOXELWORLDSRUNTIME_API void BuildGreedySolid(FIntVector Size,const TArray<uint8>& Padded,float VoxelSize,const TArray<FColor>& ColumnColors,const TArray<uint8>& MergeableBlocks,TArray<FVWVChunkMeshSection>& Sections,TConstArrayView<int32> SectionMap={});
    }
    ```
