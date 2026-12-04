# VWVWorldGraph

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVWorldGraph.h`

[Download exact header](../headers/runtime/VWVWorldGraph.h)

Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.

## EVWVGraphOp { #evwvgraphop }

`ENUM` · source line 11

No source description is supplied. Consult the declaration and implementation before use.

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

??? info "Unreal metadata"

    ```cpp
    UENUM(BlueprintType)
    ```

## EVWVGraphValueType { #evwvgraphvaluetype }

`ENUM` · source line 33

No source description is supplied. Consult the declaration and implementation before use.

```cpp
enum class EVWVGraphValueType : uint8 { Float, Vector2D, Biomes, Vector3D };
```

??? info "Unreal metadata"

    ```cpp
    UENUM(BlueprintType)
    ```

## EVWVGraphDomain { #evwvgraphdomain }

`ENUM` · source line 36

No source description is supplied. Consult the declaration and implementation before use.

```cpp
enum class EVWVGraphDomain : uint8 { Surface, Cave, UndergroundBiomes, Ore, UndergroundWater };
```

??? info "Unreal metadata"

    ```cpp
    UENUM(BlueprintType)
    ```

## FVWVGraphShapeSettings { #fvwvgraphshapesettings }

`STRUCT` · source line 52

Parameters shared by bounded regional cave/ore shape operations. All distances are voxels.

```cpp
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVGraphShapeSettings;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT(BlueprintType)
    ```

## FVWVGraphShapeSettings::RegionSize { #fvwvgraphshapesettings-regionsize }

`PROPERTY` · source line 57

Size in voxels of a deterministic procedural shape region; larger regions distribute their candidates farther apart.

```cpp
float RegionSize=128;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Shape",meta=(ClampMin="8"))
    ```

## FVWVGraphShapeSettings::Radius { #fvwvgraphshapesettings-radius }

`PROPERTY` · source line 59

Characteristic radius of this procedural cave/ore shape, in voxels.

```cpp
float Radius=5;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Shape",meta=(ClampMin="0.1"))
    ```

## FVWVGraphShapeSettings::Length { #fvwvgraphshapesettings-length }

`PROPERTY` · source line 61

Characteristic length of this bounded cave/ore shape, in voxels.

```cpp
float Length=48;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Shape",meta=(ClampMin="1"))
    ```

## FVWVGraphShapeSettings::Density { #fvwvgraphshapesettings-density }

`PROPERTY` · source line 63

Probability from zero to one of seeded shape candidates in each bounded procedural region.

```cpp
float Density=0.65f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Shape",meta=(ClampMin="0",ClampMax="1"))
    ```

## FVWVGraphShapeSettings::Branching { #fvwvgraphshapesettings-branching }

`PROPERTY` · source line 65

Probability from zero to one of additional branches in the procedural shape.

```cpp
float Branching=0.2f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Shape",meta=(ClampMin="0",ClampMax="1"))
    ```

## FVWVGraphShapeSettings::Distortion { #fvwvgraphshapesettings-distortion }

`PROPERTY` · source line 67

Amount of spatial distortion applied to the procedural shape, in voxels.

```cpp
float Distortion=8;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Shape",meta=(ClampMin="0"))
    ```

## FVWVGraphShapeSettings::ChamberRadius { #fvwvgraphshapesettings-chamberradius }

`PROPERTY` · source line 69

Characteristic radius in voxels of generated chambers in this shape.

```cpp
float ChamberRadius=14;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Shape",meta=(ClampMin="0.1"))
    ```

## FVWVGraphShapeSettings::ChamberDensity { #fvwvgraphshapesettings-chamberdensity }

`PROPERTY` · source line 71

Probability from zero to one of chamber candidates within the shape's seeded regions.

```cpp
float ChamberDensity=0.2f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Shape",meta=(ClampMin="0",ClampMax="1"))
    ```

## EVWVTextureMaskChannel { #evwvtexturemaskchannel }

`ENUM` · source line 74

No source description is supplied. Consult the declaration and implementation before use.

```cpp
enum class EVWVTextureMaskChannel : uint8 { Red, Green, Blue, Alpha, Luminance };
```

??? info "Unreal metadata"

    ```cpp
    UENUM()
    ```

## FVWVGraphTextureMask { #fvwvgraphtexturemask }

`STRUCT` · source line 78

Cooked CPU mask samples. Runtime sampling does not access texture UObjects or GPU data.

```cpp
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVGraphTextureMask;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT()
    ```

## FVWVGraphTextureMask::Width { #fvwvgraphtexturemask-width }

`PROPERTY` · source line 83

Width in source texels of the baked CPU mask. Pixels are stored row-major with Width entries per row.

```cpp
int32 Width=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY()
    ```

## FVWVGraphTextureMask::Height { #fvwvgraphtexturemask-height }

`PROPERTY` · source line 85

Height in source texels of the baked CPU mask; the pixel array contains Width times Height scalar samples.

```cpp
int32 Height=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY()
    ```

## FVWVGraphTextureMask::Pixels { #fvwvgraphtexturemask-pixels }

`PROPERTY` · source line 87

Row-major baked scalar texture-channel samples used by runtime graph workers without reading a texture UObject.

```cpp
TArray<float> Pixels;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY()
    ```

## FVWVGraphTextureMask::SourceTexture { #fvwvgraphtexturemask-sourcetexture }

`PROPERTY` · source line 90

Editor-only source texture retained to rebake this CPU mask when the graph is compiled.

```cpp
TObjectPtr<UTexture2D> SourceTexture=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY()
    ```

## FVWVGraphTextureMask::Channel { #fvwvgraphtexturemask-channel }

`PROPERTY` · source line 92

Source texture channel baked into the scalar CPU mask during editor graph compilation.

```cpp
EVWVTextureMaskChannel Channel=EVWVTextureMaskChannel::Red;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY()
    ```

## FVWVGraphBiomeWeight { #fvwvgraphbiomeweight }

`STRUCT` · source line 96

No source description is supplied. Consult the declaration and implementation before use.

```cpp
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVGraphBiomeWeight;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT(BlueprintType)
    ```

## FVWVGraphBiomeWeight::BiomeIndex { #fvwvgraphbiomeweight-biomeindex }

`PROPERTY` · source line 101

Index into the compiled graph's referenced biome table. It is not a universal saved biome identity.

```cpp
int32 BiomeIndex=INDEX_NONE;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Biome")
    ```

## FVWVGraphBiomeWeight::Weight { #fvwvgraphbiomeweight-weight }

`PROPERTY` · source line 103

Relative selection weight among eligible alternatives. Higher values increase relative likelihood, not a guaranteed spawn count.

```cpp
float Weight=0.0f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Biome")
    ```

## FVWVGraphInstruction { #fvwvgraphinstruction }

`STRUCT` · source line 115

No source description is supplied. Consult the declaration and implementation before use.

```cpp
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVGraphInstruction;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT(BlueprintType)
    ```

## FVWVGraphInstruction::NodeId { #fvwvgraphinstruction-nodeid }

`PROPERTY` · source line 119

Stable identifier of the editor node that produced this compiled instruction.

```cpp
FGuid NodeId;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, Category="Instruction", meta=(ToolTip="Stable identifier of the editor node that produced this compiled instruction."))
    ```

## FVWVGraphInstruction::Op { #fvwvgraphinstruction-op }

`PROPERTY` · source line 120

Operation evaluated by this instruction.

```cpp
EVWVGraphOp Op = EVWVGraphOp::ConstantFloat;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, Category="Instruction", meta=(ToolTip="Operation evaluated by this instruction."))
    ```

## FVWVGraphInstruction::InputA { #fvwvgraphinstruction-inputa }

`PROPERTY` · source line 121

Compiled instruction index connected to the first input, or INDEX_NONE when unused.

```cpp
int32 InputA = INDEX_NONE;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, Category="Instruction", meta=(ToolTip="Compiled instruction index connected to the first input, or INDEX_NONE when unused."))
    ```

## FVWVGraphInstruction::InputB { #fvwvgraphinstruction-inputb }

`PROPERTY` · source line 122

Compiled instruction index connected to the second input, or INDEX_NONE when unused.

```cpp
int32 InputB = INDEX_NONE;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, Category="Instruction", meta=(ToolTip="Compiled instruction index connected to the second input, or INDEX_NONE when unused."))
    ```

## FVWVGraphInstruction::InputC { #fvwvgraphinstruction-inputc }

`PROPERTY` · source line 123

Compiled instruction index connected to the third input, or INDEX_NONE when unused.

```cpp
int32 InputC = INDEX_NONE;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, Category="Instruction", meta=(ToolTip="Compiled instruction index connected to the third input, or INDEX_NONE when unused."))
    ```

## FVWVGraphInstruction::ValueA { #fvwvgraphinstruction-valuea }

`PROPERTY` · source line 124

First scalar parameter; its meaning depends on the selected operation.

```cpp
float ValueA = 0.0f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, Category="Instruction", meta=(ToolTip="First scalar parameter; its meaning depends on the selected operation."))
    ```

## FVWVGraphInstruction::ValueB { #fvwvgraphinstruction-valueb }

`PROPERTY` · source line 125

Second scalar parameter; its meaning depends on the selected operation.

```cpp
float ValueB = 1.0f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, Category="Instruction", meta=(ToolTip="Second scalar parameter; its meaning depends on the selected operation."))
    ```

## FVWVGraphInstruction::ValueC { #fvwvgraphinstruction-valuec }

`PROPERTY` · source line 126

Third scalar parameter; its meaning depends on the selected operation.

```cpp
float ValueC = 0.5f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, Category="Instruction", meta=(ToolTip="Third scalar parameter; its meaning depends on the selected operation."))
    ```

## FVWVGraphInstruction::VectorValue { #fvwvgraphinstruction-vectorvalue }

`PROPERTY` · source line 127

Constant 2D vector used by vector-valued operations.

```cpp
FVector2D VectorValue = FVector2D::ZeroVector;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, Category="Instruction", meta=(ToolTip="Constant 2D vector used by vector-valued operations."))
    ```

## FVWVGraphInstruction::SeedOffset { #fvwvgraphinstruction-seedoffset }

`PROPERTY` · source line 128

Added to the world seed for this operation so its noise can vary independently.

```cpp
int32 SeedOffset = 0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, Category="Instruction", meta=(ToolTip="Added to the world seed for this operation so its noise can vary independently."))
    ```

## FVWVGraphInstruction::Octaves { #fvwvgraphinstruction-octaves }

`PROPERTY` · source line 129

Number of noise layers used by Fractal Noise.

```cpp
int32 Octaves = 4;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, Category="Instruction", meta=(ToolTip="Number of noise layers used by Fractal Noise."))
    ```

## FVWVGraphInstruction::Lacunarity { #fvwvgraphinstruction-lacunarity }

`PROPERTY` · source line 130

Frequency multiplier between successive Fractal Noise layers.

```cpp
float Lacunarity = 2.0f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, Category="Instruction", meta=(ToolTip="Frequency multiplier between successive Fractal Noise layers."))
    ```

## FVWVGraphInstruction::Persistence { #fvwvgraphinstruction-persistence }

`PROPERTY` · source line 131

Amplitude multiplier between successive Fractal Noise layers.

```cpp
float Persistence = 0.5f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere, Category="Instruction", meta=(ToolTip="Amplitude multiplier between successive Fractal Noise layers."))
    ```

## FVWVGraphInstruction::BiomeIndex { #fvwvgraphinstruction-biomeindex }

`PROPERTY` · source line 133

Index into the compiled graph's referenced biome table. It is not a universal saved biome identity.

```cpp
int32 BiomeIndex=INDEX_NONE;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,Category="Instruction")
    ```

## FVWVGraphInstruction::TextureIndex { #fvwvgraphinstruction-textureindex }

`PROPERTY` · source line 135

Index into the owning compiled graph TextureMasks table, or INDEX_NONE for an instruction without a texture mask.

```cpp
int32 TextureIndex=INDEX_NONE;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY()
    ```

## FVWVGraphInstruction::TextureWorldSize { #fvwvgraphinstruction-textureworldsize }

`PROPERTY` · source line 137

Texture-mask footprint in voxel XY, used to map graph coordinates into normalized texture UVs.

```cpp
FVector2D TextureWorldSize=FVector2D(256.0,256.0);
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY()
    ```

## FVWVGraphInstruction::bTextureTile { #fvwvgraphinstruction-btexturetile }

`PROPERTY` · source line 139

Repeat the CPU texture mask outside its footprint; otherwise clamp sampling to the nearest edge.

```cpp
bool bTextureTile=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY()
    ```

## FVWVGraphInstruction::Vector3Value { #fvwvgraphinstruction-vector3value }

`PROPERTY` · source line 141

Three-dimensional constant/parameter read by the selected graph operation. Its coordinate interpretation follows that operation.

```cpp
FVector Vector3Value=FVector::ZeroVector;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,Category="Instruction")
    ```

## FVWVGraphInstruction::ContextId { #fvwvgraphinstruction-contextid }

`PROPERTY` · source line 143

Named context or biome identifier used by the selected graph operation; must match the identity that operation expects.

```cpp
FName ContextId=NAME_None;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,Category="Instruction")
    ```

## FVWVGraphInstruction::Shape { #fvwvgraphinstruction-shape }

`PROPERTY` · source line 145

Parameters of the bounded procedural cave/ore shape used by this graph operation, with distances in voxels.

```cpp
FVWVGraphShapeSettings Shape;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,Category="Instruction")
    ```

## FVWVGraphValue { #fvwvgraphvalue }

`STRUCT` · source line 183

No source description is supplied. Consult the declaration and implementation before use.

```cpp
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVGraphValue;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT(BlueprintType)
    ```

## FVWVGraphValue::Type { #fvwvgraphvalue-type }

`PROPERTY` · source line 187

Typed result kind: scalar, 2D vector, 3D vector, or biome-weight collection. Read the matching payload field.

```cpp
EVWVGraphValueType Type = EVWVGraphValueType::Float;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Value", meta=(ToolTip="Typed result kind: scalar, 2D vector, 3D vector, or biome-weight collection. Read the matching payload field."))
    ```

## FVWVGraphValue::Float { #fvwvgraphvalue-float }

`PROPERTY` · source line 188

Scalar result returned by a float graph node.

```cpp
float Float = 0.0f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Value", meta=(ToolTip="Scalar result returned by a float graph node."))
    ```

## FVWVGraphValue::Vector { #fvwvgraphvalue-vector }

`PROPERTY` · source line 189

Vector result returned by a 2D vector graph node.

```cpp
FVector2D Vector = FVector2D::ZeroVector;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Value", meta=(ToolTip="Vector result returned by a 2D vector graph node."))
    ```

## FVWVGraphValue::BiomeWeights { #fvwvgraphvalue-biomeweights }

`PROPERTY` · source line 191

Biome indices and weights returned by a biome-valued graph operation.

```cpp
TArray<FVWVGraphBiomeWeight> BiomeWeights;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly, Category="Value")
    ```

## FVWVGraphValue::Vector3 { #fvwvgraphvalue-vector3 }

`PROPERTY` · source line 193

Three-dimensional result returned by a vector-valued graph operation.

```cpp
FVector Vector3=FVector::ZeroVector;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Value")
    ```

## UVWVWorldGraph { #uvwvworldgraph }

`CLASS` · source line 197

Immutable, editor-compiled terrain program. The runtime module evaluates only this data.

```cpp
class ULTIMATEVOXELWORLDSRUNTIME_API UVWVWorldGraph : public UPrimaryDataAsset;
```

??? info "Unreal metadata"

    ```cpp
    UCLASS(BlueprintType)
    ```

## UVWVWorldGraph::Domain { #uvwvworldgraph-domain }

`PROPERTY` · source line 202

Controls dependency validation and preview conventions. Cave fields use negative values for void.

```cpp
EVWVGraphDomain Domain=EVWVGraphDomain::Surface;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Graph",meta=(ToolTip="Controls dependency validation and preview conventions. Cave fields use negative values for void."))
    ```

## UVWVWorldGraph::Instructions { #uvwvworldgraph-instructions }

`PROPERTY` · source line 203

Runtime instruction sequence generated from the editable graph. Recompile after editing nodes.

```cpp
TArray<FVWVGraphInstruction> Instructions;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Compiled Graph", meta=(ToolTip="Runtime instruction sequence generated from the editable graph. Recompile after editing nodes."))
    ```

## UVWVWorldGraph::HeightOutputIndex { #uvwvworldgraph-heightoutputindex }

`PROPERTY` · source line 204

Instruction index that supplies the final terrain height output.

```cpp
int32 HeightOutputIndex = INDEX_NONE;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Compiled Graph", meta=(ToolTip="Instruction index that supplies the final terrain height output."))
    ```

## UVWVWorldGraph::BiomesOutputIndex { #uvwvworldgraph-biomesoutputindex }

`PROPERTY` · source line 206

Compiled instruction index that supplies the graph's biome-selection output, or INDEX_NONE when absent.

```cpp
int32 BiomesOutputIndex=INDEX_NONE;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Compiled Graph")
    ```

## UVWVWorldGraph::ReferencedBiomes { #uvwvworldgraph-referencedbiomes }

`PROPERTY` · source line 208

Biome definition table used by compiled biome indices in this graph. Recompilation maintains these references.

```cpp
TArray<TObjectPtr<UVWVBiomeDefinition>> ReferencedBiomes;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Compiled Graph")
    ```

## UVWVWorldGraph::TextureMasks { #uvwvworldgraph-texturemasks }

`PROPERTY` · source line 210

Serialized CPU texture-channel snapshots referenced by compiled instructions. Rebuilt by graph compilation and available in packaged runtime builds.

```cpp
TArray<FVWVGraphTextureMask> TextureMasks;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY()
    ```

## UVWVWorldGraph::bIsCompiled { #uvwvworldgraph-biscompiled }

`PROPERTY` · source line 211

True when the editable graph has compiled into a usable runtime program.

```cpp
bool bIsCompiled = false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Compiled Graph", meta=(ToolTip="True when the editable graph has compiled into a usable runtime program."))
    ```

## UVWVWorldGraph::CompileStatus { #uvwvworldgraph-compilestatus }

`PROPERTY` · source line 212

Result or error from the most recent graph compilation.

```cpp
FString CompileStatus = TEXT("Graph has not been compiled.");
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Compiled Graph", meta=(ToolTip="Result or error from the most recent graph compilation."))
    ```

## UVWVWorldGraph::EditorGraph { #uvwvworldgraph-editorgraph }

`PROPERTY` · source line 215

Editor-only editable node graph owned by this asset. Runtime evaluation uses compiled instructions rather than editor graph classes.

```cpp
TObjectPtr<UObject> EditorGraph;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY()
    ```

## UVWVWorldGraph::EvaluateHeight { #uvwvworldgraph-evaluateheight }

`FUNCTION` · source line 218

Evaluate the compiled height output at voxel XY using WorldSeed. Returns false for an uncompiled/invalid output; on success writes terrain elevation in voxel Z to OutHeight.

```cpp
bool EvaluateHeight(int32 WorldX, int32 WorldY, int32 WorldSeed, float& OutHeight) const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure, Category="Voxel Graph")
    ```

## UVWVWorldGraph::EvaluateNode { #uvwvworldgraph-evaluatenode }

`FUNCTION` · source line 220

Evaluate one compiled node identified by NodeId at voxel XY. Returns false when the node or its dependencies cannot be evaluated; OutValue carries the typed result.

```cpp
bool EvaluateNode(FGuid NodeId, int32 WorldX, int32 WorldY, int32 WorldSeed, FVWVGraphValue& OutValue) const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure, Category="Voxel Graph")
    ```

## UVWVWorldGraph::EvaluateNode3D { #uvwvworldgraph-evaluatenode3d }

`FUNCTION` · source line 235

Evaluate one compiled node identified by NodeId at a three-dimensional voxel-space position. Returns false for an invalid/uncompiled node; OutValue carries the typed result.

```cpp
bool EvaluateNode3D(FGuid NodeId,FVector WorldPosition,int32 WorldSeed,FVWVGraphValue& OutValue) const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="Voxel Graph")
    ```

## Header declarations

The complete source includes native helpers and implementation details. Private declarations are not supported public API.

??? info "Expand source header"

    ```cpp
    // Copyright 2026 ParallelBeamStudio. All Rights Reserved.
    #pragma once
    
    #include "CoreMinimal.h"
    #include "Engine/DataAsset.h"
    #include "VWVWorldGraph.generated.h"
    
    class UVWVBiomeDefinition;
    class UTexture2D;
    
    UENUM(BlueprintType)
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
    
    UENUM(BlueprintType)
    enum class EVWVGraphValueType : uint8 { Float, Vector2D, Biomes, Vector3D };
    
    UENUM(BlueprintType)
    enum class EVWVGraphDomain : uint8 { Surface, Cave, UndergroundBiomes, Ore, UndergroundWater };
    
    namespace VWVGraphOps
    {
    	/** Test membership in the append-only 3D noise/domain-warp operation family. */
    	inline bool IsNoise3D(EVWVGraphOp Op){return Op>=EVWVGraphOp::PerlinNoise3D&&Op<=EVWVGraphOp::DomainWarp3D;}
    	/** Test whether an operation evaluates a bounded regional cave/ore shape. */
    	inline bool IsShape3D(EVWVGraphOp Op){return (Op>=EVWVGraphOp::TunnelNetwork&&Op<=EVWVGraphOp::NoiseCavities)||Op==EVWVGraphOp::OreVein||Op==EVWVGraphOp::OreCluster;}
    	/** Test whether an operation combines two continuous signed fields. */
    	inline bool IsFieldBinary(EVWVGraphOp Op){return Op>=EVWVGraphOp::FieldUnion&&Op<=EVWVGraphOp::MaskedFieldBlend;}
    	/** Test whether an operation reads resolved underground surface/water context. */
    	inline bool IsCaveContext(EVWVGraphOp Op){return Op>=EVWVGraphOp::UndergroundBiomeId&&Op<=EVWVGraphOp::WaterPresence;}
    }
    
    /** Parameters shared by bounded regional cave/ore shape operations. All distances are voxels. */
    USTRUCT(BlueprintType)
    struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVGraphShapeSettings
    {
    	GENERATED_BODY()
    	/** Size in voxels of a deterministic procedural shape region; larger regions distribute their candidates farther apart. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Shape",meta=(ClampMin="8")) float RegionSize=128;
    	/** Characteristic radius of this procedural cave/ore shape, in voxels. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Shape",meta=(ClampMin="0.1")) float Radius=5;
    	/** Characteristic length of this bounded cave/ore shape, in voxels. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Shape",meta=(ClampMin="1")) float Length=48;
    	/** Probability from zero to one of seeded shape candidates in each bounded procedural region. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Shape",meta=(ClampMin="0",ClampMax="1")) float Density=0.65f;
    	/** Probability from zero to one of additional branches in the procedural shape. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Shape",meta=(ClampMin="0",ClampMax="1")) float Branching=0.2f;
    	/** Amount of spatial distortion applied to the procedural shape, in voxels. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Shape",meta=(ClampMin="0")) float Distortion=8;
    	/** Characteristic radius in voxels of generated chambers in this shape. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Shape",meta=(ClampMin="0.1")) float ChamberRadius=14;
    	/** Probability from zero to one of chamber candidates within the shape's seeded regions. */
    	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Shape",meta=(ClampMin="0",ClampMax="1")) float ChamberDensity=0.2f;
    };
    
    UENUM()
    enum class EVWVTextureMaskChannel : uint8 { Red, Green, Blue, Alpha, Luminance };
    
    /** Cooked CPU mask samples. Runtime sampling does not access texture UObjects or GPU data. */
    USTRUCT()
    struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVGraphTextureMask
    {
    	GENERATED_BODY()
    	/** Width in source texels of the baked CPU mask. Pixels are stored row-major with Width entries per row. */
    	UPROPERTY() int32 Width=0;
    	/** Height in source texels of the baked CPU mask; the pixel array contains Width times Height scalar samples. */
    	UPROPERTY() int32 Height=0;
    	/** Row-major baked scalar texture-channel samples used by runtime graph workers without reading a texture UObject. */
    	UPROPERTY() TArray<float> Pixels;
    #if WITH_EDITORONLY_DATA
    	/** Editor-only source texture retained to rebake this CPU mask when the graph is compiled. */
    	UPROPERTY() TObjectPtr<UTexture2D> SourceTexture=nullptr;
    	/** Source texture channel baked into the scalar CPU mask during editor graph compilation. */
    	UPROPERTY() EVWVTextureMaskChannel Channel=EVWVTextureMaskChannel::Red;
    #endif
    };
    
    USTRUCT(BlueprintType)
    struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVGraphBiomeWeight
    {
    	GENERATED_BODY()
    	/** Index into the compiled graph's referenced biome table. It is not a universal saved biome identity. */
    	UPROPERTY(BlueprintReadOnly,Category="Biome") int32 BiomeIndex=INDEX_NONE;
    	/** Relative selection weight among eligible alternatives. Higher values increase relative likelihood, not a guaranteed spawn count. */
    	UPROPERTY(BlueprintReadOnly,Category="Biome") float Weight=0.0f;
    };
    
    /** Native dependency schedule, rebuilt on load/compile; never serialized or edited. */
    struct FVWVGraphExecutionPlan
    {
    	/** Native dependency-plan instruction count and selected output index; validates plan/program compatibility. */
    	int32 InstructionCount=0,Output=INDEX_NONE;
    	/** Topological dependency-only instruction order, avoiding evaluation of disconnected nodes. */
    	TArray<int32,TInlineAllocator<32>> Order;
    };
    
    USTRUCT(BlueprintType)
    struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVGraphInstruction
    {
    	GENERATED_BODY()
    	UPROPERTY(EditAnywhere, Category="Instruction", meta=(ToolTip="Stable identifier of the editor node that produced this compiled instruction.")) FGuid NodeId;
    	UPROPERTY(EditAnywhere, Category="Instruction", meta=(ToolTip="Operation evaluated by this instruction.")) EVWVGraphOp Op = EVWVGraphOp::ConstantFloat;
    	UPROPERTY(EditAnywhere, Category="Instruction", meta=(ToolTip="Compiled instruction index connected to the first input, or INDEX_NONE when unused.")) int32 InputA = INDEX_NONE;
    	UPROPERTY(EditAnywhere, Category="Instruction", meta=(ToolTip="Compiled instruction index connected to the second input, or INDEX_NONE when unused.")) int32 InputB = INDEX_NONE;
    	UPROPERTY(EditAnywhere, Category="Instruction", meta=(ToolTip="Compiled instruction index connected to the third input, or INDEX_NONE when unused.")) int32 InputC = INDEX_NONE;
    	UPROPERTY(EditAnywhere, Category="Instruction", meta=(ToolTip="First scalar parameter; its meaning depends on the selected operation.")) float ValueA = 0.0f;
    	UPROPERTY(EditAnywhere, Category="Instruction", meta=(ToolTip="Second scalar parameter; its meaning depends on the selected operation.")) float ValueB = 1.0f;
    	UPROPERTY(EditAnywhere, Category="Instruction", meta=(ToolTip="Third scalar parameter; its meaning depends on the selected operation.")) float ValueC = 0.5f;
    	UPROPERTY(EditAnywhere, Category="Instruction", meta=(ToolTip="Constant 2D vector used by vector-valued operations.")) FVector2D VectorValue = FVector2D::ZeroVector;
    	UPROPERTY(EditAnywhere, Category="Instruction", meta=(ToolTip="Added to the world seed for this operation so its noise can vary independently.")) int32 SeedOffset = 0;
    	UPROPERTY(EditAnywhere, Category="Instruction", meta=(ToolTip="Number of noise layers used by Fractal Noise.")) int32 Octaves = 4;
    	UPROPERTY(EditAnywhere, Category="Instruction", meta=(ToolTip="Frequency multiplier between successive Fractal Noise layers.")) float Lacunarity = 2.0f;
    	UPROPERTY(EditAnywhere, Category="Instruction", meta=(ToolTip="Amplitude multiplier between successive Fractal Noise layers.")) float Persistence = 0.5f;
    	/** Index into the compiled graph's referenced biome table. It is not a universal saved biome identity. */
    	UPROPERTY(EditAnywhere,Category="Instruction") int32 BiomeIndex=INDEX_NONE;
    	/** Index into the owning compiled graph TextureMasks table, or INDEX_NONE for an instruction without a texture mask. */
    	UPROPERTY() int32 TextureIndex=INDEX_NONE;
    	/** Texture-mask footprint in voxel XY, used to map graph coordinates into normalized texture UVs. */
    	UPROPERTY() FVector2D TextureWorldSize=FVector2D(256.0,256.0);
    	/** Repeat the CPU texture mask outside its footprint; otherwise clamp sampling to the nearest edge. */
    	UPROPERTY() bool bTextureTile=false;
    	/** Three-dimensional constant/parameter read by the selected graph operation. Its coordinate interpretation follows that operation. */
    	UPROPERTY(EditAnywhere,Category="Instruction") FVector Vector3Value=FVector::ZeroVector;
    	/** Named context or biome identifier used by the selected graph operation; must match the identity that operation expects. */
    	UPROPERTY(EditAnywhere,Category="Instruction") FName ContextId=NAME_None;
    	/** Parameters of the bounded procedural cave/ore shape used by this graph operation, with distances in voxels. */
    	UPROPERTY(EditAnywhere,Category="Instruction") FVWVGraphShapeSettings Shape;
    	/** Immutable native mask resource rebound from serialized CPU texture samples. */
    	TSharedPtr<const FVWVGraphTextureMask,ESPMode::ThreadSafe> RuntimeTexture;
    	/** Immutable output dependency schedule rebuilt on load/compile, not serialized. */
    	TSharedPtr<const FVWVGraphExecutionPlan,ESPMode::ThreadSafe> RuntimePlan;
    };
    
    /** Optional post-terrain context consumed only by water-specific graph nodes. */
    struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVGraphEvaluationContext
    {
    	/** Supplied final terrain surface elevation in voxel Z. */
    	float TerrainHeight=0.0f;
    	/** Supplied global sea level in voxel Z. */
    	float SeaLevel=0.0f;
    	/** Supplied local water level used by water-depth and depression operations. */
    	float WaterLevel=0.0f;
    	/** Supplied normalized environmental continentalness for explicit legacy water/climate operations. */
    	float Continentalness=0.0f;
    	/** Supplied local static fluid surface elevation in voxel Z. */
    	float WaterSurface=0.0f;
    	/** Local wet/dry shoreline distance in voxels; the large default represents unavailable/no nearby shore. */
    	float ShoreDistance=1000000.0f;
    	/** Water context kind: zero dry, one liquid-biome region, two optional regional lake. */
    	float RegionType=0.0f;
    	/** Supplied generated-fluid eligibility at the evaluated terrain/voxel location. */
    	bool bIsUnderwater=false;
    	/** Explicit depth supplied by later generation stages; negative selects the normal level-minus-terrain calculation. */
    	float WaterDepthOverride=-1;
    	/** Voxel Z, continuous signed cave field, boundary-distance estimate, procedural region and snapshot-local underground biome index. */
    	float WorldZ=0,CaveField=MAX_flt,CaveBoundaryDistance=MAX_flt,CaveRegion=0,UndergroundBiomeIndex=INDEX_NONE;
    	/** Sampled cave-surface normal for palette/attachment classification; zero means unavailable. */
    	FVector CaveNormal=FVector::ZeroVector;
    	/** Stable surface and independent underground biome names supplied by generation. */
    	FName SurfaceBiomeId=NAME_None,UndergroundBiomeId=NAME_None;
    	/** Resolved cave-surface and floor/wall/ceiling orientation flags; never computed by graph nodes themselves. */
    	bool bCaveSurface=false,bCaveFloor=false,bCaveWall=false,bCaveCeiling=false;
    };
    
    USTRUCT(BlueprintType)
    struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVGraphValue
    {
    	GENERATED_BODY()
    	UPROPERTY(BlueprintReadOnly, Category="Value", meta=(ToolTip="Typed result kind: scalar, 2D vector, 3D vector, or biome-weight collection. Read the matching payload field.")) EVWVGraphValueType Type = EVWVGraphValueType::Float;
    	UPROPERTY(BlueprintReadOnly, Category="Value", meta=(ToolTip="Scalar result returned by a float graph node.")) float Float = 0.0f;
    	UPROPERTY(BlueprintReadOnly, Category="Value", meta=(ToolTip="Vector result returned by a 2D vector graph node.")) FVector2D Vector = FVector2D::ZeroVector;
    	/** Biome indices and weights returned by a biome-valued graph operation. */
    	UPROPERTY(BlueprintReadOnly, Category="Value") TArray<FVWVGraphBiomeWeight> BiomeWeights;
    	/** Three-dimensional result returned by a vector-valued graph operation. */
    	UPROPERTY(BlueprintReadOnly,Category="Value") FVector Vector3=FVector::ZeroVector;
    };
    
    /** Immutable, editor-compiled terrain program. The runtime module evaluates only this data. */
    UCLASS(BlueprintType)
    class ULTIMATEVOXELWORLDSRUNTIME_API UVWVWorldGraph : public UPrimaryDataAsset
    {
    	GENERATED_BODY()
    public:
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Graph",meta=(ToolTip="Controls dependency validation and preview conventions. Cave fields use negative values for void.")) EVWVGraphDomain Domain=EVWVGraphDomain::Surface;
    	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Compiled Graph", meta=(ToolTip="Runtime instruction sequence generated from the editable graph. Recompile after editing nodes.")) TArray<FVWVGraphInstruction> Instructions;
    	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Compiled Graph", meta=(ToolTip="Instruction index that supplies the final terrain height output.")) int32 HeightOutputIndex = INDEX_NONE;
    	/** Compiled instruction index that supplies the graph's biome-selection output, or INDEX_NONE when absent. */
    	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Compiled Graph") int32 BiomesOutputIndex=INDEX_NONE;
    	/** Biome definition table used by compiled biome indices in this graph. Recompilation maintains these references. */
    	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Compiled Graph") TArray<TObjectPtr<UVWVBiomeDefinition>> ReferencedBiomes;
    	/** Serialized CPU texture-channel snapshots referenced by compiled instructions. Rebuilt by graph compilation and available in packaged runtime builds. */
    	UPROPERTY() TArray<FVWVGraphTextureMask> TextureMasks;
    	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Compiled Graph", meta=(ToolTip="True when the editable graph has compiled into a usable runtime program.")) bool bIsCompiled = false;
    	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Compiled Graph", meta=(ToolTip="Result or error from the most recent graph compilation.")) FString CompileStatus = TEXT("Graph has not been compiled.");
    #if WITH_EDITORONLY_DATA
    	/** Editor-only editable node graph owned by this asset. Runtime evaluation uses compiled instructions rather than editor graph classes. */
    	UPROPERTY() TObjectPtr<UObject> EditorGraph;
    #endif
    	/** Evaluate the compiled height output at voxel XY using WorldSeed. Returns false for an uncompiled/invalid output; on success writes terrain elevation in voxel Z to OutHeight. */
    	UFUNCTION(BlueprintPure, Category="Voxel Graph") bool EvaluateHeight(int32 WorldX, int32 WorldY, int32 WorldSeed, float& OutHeight) const;
    	/** Evaluate one compiled node identified by NodeId at voxel XY. Returns false when the node or its dependencies cannot be evaluated; OutValue carries the typed result. */
    	UFUNCTION(BlueprintPure, Category="Voxel Graph") bool EvaluateNode(FGuid NodeId, int32 WorldX, int32 WorldY, int32 WorldSeed, FVWVGraphValue& OutValue) const;
    	/** Thread-safe evaluator for an immutable compiled instruction snapshot. */
    	static bool EvaluateCompiledHeight(const TArray<FVWVGraphInstruction>& Program, int32 OutputIndex,
    		int32 WorldX, int32 WorldY, int32 WorldSeed, float& OutHeight,
    		float BoundaryNoiseScale=0.0f, float BoundaryNoiseStrength=0.0f,const FVWVGraphEvaluationContext* Context=nullptr);
    	/** Evaluate a compiled 2D biome output into BiomeCount weights without graph UObject access. */
    	static bool EvaluateCompiledBiomes(const TArray<FVWVGraphInstruction>& Program,int32 OutputIndex,int32 BiomeCount,
    		int32 X,int32 Y,int32 Seed,TArray<float>& OutWeights);
    	/** Evaluate a scalar field at voxel XYZ with optional context; false indicates invalid output/dependencies. */
    	static bool EvaluateCompiledField(const TArray<FVWVGraphInstruction>& Program,int32 OutputIndex,const FVector& Position,int32 Seed,float& OutValue,const FVWVGraphEvaluationContext* Context=nullptr);
    	/** Build/validate a native dependency schedule, rejecting invalid references and cycles. */
    	static bool PrepareExecutionPlan(TArray<FVWVGraphInstruction>& Program,int32 OutputIndex);
    	/** Evaluate a compiled 3D biome output with optional underground/surface context, without UObjects. */
    	static bool EvaluateCompiledBiomes3D(const TArray<FVWVGraphInstruction>& Program,int32 OutputIndex,int32 BiomeCount,const FVector& Position,int32 Seed,TArray<float>& OutWeights,const FVWVGraphEvaluationContext* Context=nullptr);
    	/** Evaluate one compiled node identified by NodeId at a three-dimensional voxel-space position. Returns false for an invalid/uncompiled node; OutValue carries the typed result. */
    	UFUNCTION(BlueprintPure,Category="Voxel Graph") bool EvaluateNode3D(FGuid NodeId,FVector WorldPosition,int32 WorldSeed,FVWVGraphValue& OutValue) const;
    	void RefreshRuntimeResources();
    	/** Restore native runtime-only graph resources after deserialization. */
    	virtual void PostLoad() override;
    	/** Rebind native runtime-only resources after Unreal duplicates this graph asset. */
    	virtual void PostDuplicate(EDuplicateMode::Type DuplicateMode) override;
    	/** Return the stable primary asset identity used by Unreal asset management; independent of transient voxel palette indices. */
    	virtual FPrimaryAssetId GetPrimaryAssetId() const override;
    };
    ```
