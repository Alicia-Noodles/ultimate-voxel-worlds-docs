# Graph operations

The append-only operation enum below comes directly from `VWVWorldGraph.h`. Operations share one graph framework; domains and compiler dependencies constrain where they are valid. Enum membership does not mean every node is suitable in every domain.

```cpp
enum class EVWVGraphOp : uint8
{
	WorldPosition2D, WorldSeed, ConstantFloat, ConstantVector2D,
	PerlinNoise, ValueNoise, RidgedNoise, FractalNoise, CellularNoise, DomainWarp,
	Add, Subtract, Multiply, Divide, Minimum, Maximum, Clamp, Absolute,
	Power, Lerp, Remap, SmoothStep, HeightThreshold, Invert, HeightOutput,
	NoiseThreshold, SmoothMask, CurveRemap, CombineMasks,
	LessThan, GreaterThan, Equal, And, Or, Not, Select,
	LessOrEqual, GreaterOrEqual, NotEqual,
	BiomeTemperature, BiomeMoisture, BiomeContinentalness,
	OceanRegionMask, WaterRegionMask, WaterSeaLevel, WaterTerrainHeight, WaterDepth, LakeRegion, TerrainDepressionMask, NoiseControlledWaterMask, WaterOutput,
	IsUnderwater, WaterSurfaceElevation, DistanceToShore, WaterRegionType,
	TextureMask, BiomeReference, BlendBiomes, CombineBiomes, BiomesOutput,
	WorldPosition3D, ConstantVector3D, PerlinNoise3D, ValueNoise3D, FractalNoise3D, RidgedNoise3D, CellularNoise3D, DomainWarp3D,
	PositionX, PositionY, PositionZ, CaveOutput, TunnelNetwork, LargeChamber, VerticalShaft, UndergroundRavine, NoiseCavities,
	FieldUnion, FieldIntersection, FieldSubtraction, SmoothUnion, SmoothSubtraction, MaskedFieldBlend,
	DepthBelowSurface, DepthMask, SurfaceDistanceMask, SurfaceBiomeMask, UndergroundBiomeMask,
	UndergroundBiomeId, CaveFieldValue, CaveSurface, CaveSurfaceNormal, CaveFloor, CaveWall, CaveCeiling, DistanceToCaveBoundary, CaveRegionId, WaterPresence,
	OreVein, OreCluster
};
```

See [biome authoring](../guides/biome-graph.md), [underground authoring](../guides/underground.md) and [graph API](runtime/vwvworldgraph.md) for usage and settings.
