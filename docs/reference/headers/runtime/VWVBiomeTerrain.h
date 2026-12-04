// Copyright 2026 ParallelBeamStudio. All Rights Reserved.
#pragma once

#include "VWVBiomeDefinition.h"

/** Shared terrain evaluation for runtime chunks and editor previews. No UObject access. */
namespace VWVBiomeTerrain
{
	/** Job-local suitability cache. Discard whenever seed, biomes or scoring settings change. */
	using FScoreCache=TMap<FIntPoint,TArray<float>>;
	/** Bounded local search for graph region borders, including discontinuous threshold masks. */
	ULTIMATEVOXELWORLDSRUNTIME_API void FindBoundaryDistances(
		const TArray<FVWVBiomeRuntimeData>& Biomes,int32 X,int32 Y,int32 Seed,int32 Primary,
		float Radius,TArray<float>& OutDistances,FScoreCache* Cache=nullptr);
	/** Compute normalized terrain contributions from scores, gradients and pair-specific boundary widths while preserving biome interiors. */
	ULTIMATEVOXELWORLDSRUNTIME_API void CalculateBlendWeights(
		const TArray<FVWVBiomeRuntimeData>& Biomes, const TArray<float>& Scores,
		const TArray<FVector2D>& LogScoreGradients, const TArray<float>& PairWidths,
		float DefaultWidth, TArray<double>& OutWeights);

	/** Evaluate final biome-modified elevation at voxel XY and return suitability scores for downstream palette/feature rules. */
	ULTIMATEVOXELWORLDSRUNTIME_API float EvaluateHeight(
		const TArray<FVWVBiomeRuntimeData>& Biomes, const TArray<float>& PairWidths,
		int32 X, int32 Y, int32 Seed, const TArray<FVWVGraphInstruction>& FallbackProgram,
		int32 FallbackOutput, float DefaultWidth, float BoundaryNoiseScale,
		float BoundaryNoiseStrength, float NeighborRadius, float NeighborInfluence,
		TArray<float>& OutScores, FScoreCache* ScoreCache=nullptr);
}
