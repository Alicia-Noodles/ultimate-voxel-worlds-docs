// Copyright 2026 ParallelBeamStudio. All Rights Reserved.
#pragma once

#include "CoreMinimal.h"
#include "EdGraph/EdGraph.h"
#include "EdGraph/EdGraphNode.h"
#include "EdGraph/EdGraphSchema.h"
#include "VWVWorldGraph.h"
#include "VWVGraphEditorTypes.generated.h"

UCLASS()
class ULTIMATEVOXELWORLDSEDITOR_API UVWVEdGraph : public UEdGraph { GENERATED_BODY() };

UCLASS()
class ULTIMATEVOXELWORLDSEDITOR_API UVWVEdGraphNode : public UEdGraphNode
{
	GENERATED_BODY()
public:
	/** Three-dimensional constant/parameter read by the selected graph operation. Its coordinate interpretation follows that operation. */
	UPROPERTY(EditAnywhere,Category="3D",meta=(EditCondition="Op == EVWVGraphOp::ConstantVector3D",EditConditionHides)) FVector Vector3Value=FVector::ZeroVector;
	/** Named context or biome identifier used by the selected graph operation; must match the identity that operation expects. */
	UPROPERTY(EditAnywhere,Category="Region",meta=(EditCondition="Op == EVWVGraphOp::SurfaceBiomeMask || Op == EVWVGraphOp::UndergroundBiomeMask",EditConditionHides)) FName ContextId=NAME_None;
	/** Parameters of the bounded procedural cave/ore shape used by this graph operation, with distances in voxels. */
	UPROPERTY(EditAnywhere,Category="Regional Shape",meta=(EditCondition="Op == EVWVGraphOp::TunnelNetwork || Op == EVWVGraphOp::LargeChamber || Op == EVWVGraphOp::VerticalShaft || Op == EVWVGraphOp::UndergroundRavine || Op == EVWVGraphOp::NoiseCavities || Op == EVWVGraphOp::OreVein || Op == EVWVGraphOp::OreCluster",EditConditionHides)) FVWVGraphShapeSettings Shape;
	UPROPERTY(EditAnywhere, Category="Node", meta=(ToolTip="Selects the calculation this node performs and determines its input and output pins.")) EVWVGraphOp Op = EVWVGraphOp::ConstantFloat;
	UPROPERTY(EditAnywhere,Category="Biome",meta=(EditCondition="Op == EVWVGraphOp::BiomeReference || Op == EVWVGraphOp::BiomesOutput",EditConditionHides,ToolTip="Biome Data Asset for a Biome node; fallback biome for Biomes Output when all branch weights are zero.")) TObjectPtr<UVWVBiomeDefinition> Biome=nullptr;
	/** Source texture baked into a CPU-sampled mask when this graph is compiled; runtime generation does not read GPU texture pixels. */
	UPROPERTY(EditAnywhere,Category="Texture Mask",meta=(EditCondition="Op == EVWVGraphOp::TextureMask",EditConditionHides)) TObjectPtr<UTexture2D> Texture=nullptr;
	/** Texture channel converted into scalar mask samples during graph compilation. */
	UPROPERTY(EditAnywhere,Category="Texture Mask",meta=(EditCondition="Op == EVWVGraphOp::TextureMask",EditConditionHides)) EVWVTextureMaskChannel TextureChannel=EVWVTextureMaskChannel::Red;
	UPROPERTY(EditAnywhere,Category="Texture Mask",meta=(EditCondition="Op == EVWVGraphOp::TextureMask",EditConditionHides,ToolTip="Voxel XY position of the texture's lower UV corner.")) FVector2D TextureOrigin=FVector2D::ZeroVector;
	UPROPERTY(EditAnywhere,Category="Texture Mask",meta=(EditCondition="Op == EVWVGraphOp::TextureMask",EditConditionHides,ClampMin="0.001",ToolTip="Texture coverage in voxel XY. Source pixels are baked into the graph at compile time.")) FVector2D TextureWorldSize=FVector2D(256.0,256.0);
	/** Repeat the mask outside its authored footprint instead of clamping to its edges. */
	UPROPERTY(EditAnywhere,Category="Texture Mask",meta=(EditCondition="Op == EVWVGraphOp::TextureMask",EditConditionHides)) bool bTextureTile=false;
	UPROPERTY(EditAnywhere, Category="Noise", meta=(ToolTip="Scales world coordinates before noise sampling. Higher frequency creates smaller, more frequent features.", EditCondition="Op == EVWVGraphOp::PerlinNoise || Op == EVWVGraphOp::ValueNoise || Op == EVWVGraphOp::RidgedNoise || Op == EVWVGraphOp::FractalNoise || Op == EVWVGraphOp::CellularNoise || Op == EVWVGraphOp::DomainWarp || Op == EVWVGraphOp::PerlinNoise3D || Op == EVWVGraphOp::ValueNoise3D || Op == EVWVGraphOp::RidgedNoise3D || Op == EVWVGraphOp::FractalNoise3D || Op == EVWVGraphOp::CellularNoise3D || Op == EVWVGraphOp::DomainWarp3D || Op == EVWVGraphOp::NoiseCavities", EditConditionHides)) float Frequency = 0.01f;
	UPROPERTY(EditAnywhere, Category="Noise", meta=(ToolTip="Scales the sampled noise value before it reaches the output.", EditCondition="Op == EVWVGraphOp::PerlinNoise || Op == EVWVGraphOp::ValueNoise || Op == EVWVGraphOp::RidgedNoise || Op == EVWVGraphOp::FractalNoise || Op == EVWVGraphOp::CellularNoise || Op == EVWVGraphOp::DomainWarp || Op == EVWVGraphOp::PerlinNoise3D || Op == EVWVGraphOp::ValueNoise3D || Op == EVWVGraphOp::RidgedNoise3D || Op == EVWVGraphOp::FractalNoise3D || Op == EVWVGraphOp::CellularNoise3D || Op == EVWVGraphOp::DomainWarp3D || Op == EVWVGraphOp::NoiseCavities", EditConditionHides)) float Amplitude = 16.0f;
	UPROPERTY(EditAnywhere, Category="Noise", meta=(ToolTip="Added to the world seed for this node, allowing its noise pattern to vary independently.", EditCondition="Op == EVWVGraphOp::PerlinNoise || Op == EVWVGraphOp::ValueNoise || Op == EVWVGraphOp::RidgedNoise || Op == EVWVGraphOp::FractalNoise || Op == EVWVGraphOp::CellularNoise || Op == EVWVGraphOp::DomainWarp || Op == EVWVGraphOp::PerlinNoise3D || Op == EVWVGraphOp::ValueNoise3D || Op == EVWVGraphOp::RidgedNoise3D || Op == EVWVGraphOp::FractalNoise3D || Op == EVWVGraphOp::CellularNoise3D || Op == EVWVGraphOp::DomainWarp3D || Op == EVWVGraphOp::NoiseCavities || Op == EVWVGraphOp::TunnelNetwork || Op == EVWVGraphOp::LargeChamber || Op == EVWVGraphOp::VerticalShaft || Op == EVWVGraphOp::UndergroundRavine || Op == EVWVGraphOp::OreVein || Op == EVWVGraphOp::OreCluster", EditConditionHides)) int32 SeedOffset = 0;
	UPROPERTY(EditAnywhere, Category="Noise", meta=(ToolTip="Number of noise layers combined to form the fractal. More layers add detail and cost more to evaluate.", EditCondition="Op == EVWVGraphOp::FractalNoise || Op == EVWVGraphOp::FractalNoise3D", EditConditionHides)) int32 Octaves = 4;
	UPROPERTY(EditAnywhere, Category="Noise", meta=(ToolTip="Frequency multiplier applied to each successive fractal layer.", EditCondition="Op == EVWVGraphOp::FractalNoise || Op == EVWVGraphOp::FractalNoise3D", EditConditionHides)) float Lacunarity = 2.0f;
	UPROPERTY(EditAnywhere, Category="Noise", meta=(ToolTip="Amplitude multiplier applied to each successive fractal layer.", EditCondition="Op == EVWVGraphOp::FractalNoise || Op == EVWVGraphOp::FractalNoise3D", EditConditionHides)) float Persistence = 0.5f;
	UPROPERTY(EditAnywhere, Category="Parameters", meta=(ToolTip="Primary scalar parameter: constant value, lower bound, input minimum, or threshold depending on the operation.", DisplayName="Value / Threshold / Input Minimum", EditCondition="Op == EVWVGraphOp::ConstantFloat || Op == EVWVGraphOp::Clamp || Op == EVWVGraphOp::Remap || Op == EVWVGraphOp::SmoothStep || Op == EVWVGraphOp::HeightThreshold || Op == EVWVGraphOp::NoiseThreshold || Op == EVWVGraphOp::SmoothMask || Op == EVWVGraphOp::CurveRemap || Op == EVWVGraphOp::OceanRegionMask || Op == EVWVGraphOp::WaterRegionMask || Op == EVWVGraphOp::LakeRegion || Op == EVWVGraphOp::DepthMask || Op == EVWVGraphOp::SurfaceDistanceMask || Op == EVWVGraphOp::SmoothUnion || Op == EVWVGraphOp::SmoothSubtraction", EditConditionHides)) float ValueA = 0.0f;
	UPROPERTY(EditAnywhere, Category="Parameters", meta=(ToolTip="Secondary scalar parameter: upper bound, input maximum, smooth-step edge, or mask transition width depending on the operation.", DisplayName="Upper Bound / Transition Width", EditCondition="Op == EVWVGraphOp::Clamp || Op == EVWVGraphOp::Remap || Op == EVWVGraphOp::SmoothStep || Op == EVWVGraphOp::SmoothMask || Op == EVWVGraphOp::CurveRemap || Op == EVWVGraphOp::DomainWarp || Op == EVWVGraphOp::OceanRegionMask || Op == EVWVGraphOp::WaterRegionMask || Op == EVWVGraphOp::LakeRegion || Op == EVWVGraphOp::DepthMask || Op == EVWVGraphOp::SurfaceDistanceMask || Op == EVWVGraphOp::SmoothUnion || Op == EVWVGraphOp::SmoothSubtraction", EditConditionHides)) float ValueB = 1.0f;
	UPROPERTY(EditAnywhere, Category="Parameters", meta=(ToolTip="Additional scalar parameter: output minimum or warp sampling frequency depending on the operation.", DisplayName="Output Minimum / Warp Frequency", EditCondition="Op == EVWVGraphOp::Remap || Op == EVWVGraphOp::CurveRemap || Op == EVWVGraphOp::DomainWarp || Op == EVWVGraphOp::DomainWarp3D || Op == EVWVGraphOp::DepthMask || Op == EVWVGraphOp::SurfaceDistanceMask", EditConditionHides)) float ValueC = 0.5f;
	UPROPERTY(EditAnywhere, Category="Parameters", meta=(ToolTip="Output maximum for Remap and Curve Remap operations.", EditCondition="Op == EVWVGraphOp::Remap || Op == EVWVGraphOp::CurveRemap", EditConditionHides)) float ValueD = 1.0f;
	UPROPERTY(EditAnywhere, Category="Parameters", meta=(ToolTip="Constant X and Y vector output for a Constant Vector 2D node.", EditCondition="Op == EVWVGraphOp::ConstantVector2D", EditConditionHides)) FVector2D VectorValue = FVector2D::ZeroVector;
	UPROPERTY(EditAnywhere, Category="Parameters", meta=(ToolTip="Constant added to the connected input value.", EditCondition="Op == EVWVGraphOp::Add", EditConditionHides, ClampMin="-1000000", ClampMax="1000000")) float AddValue = 0.0f;
	/** Create typed operation inputs/outputs without changing serialized operation IDs. */
	virtual void AllocateDefaultPins() override;
	/** Return an operation title including a referenced biome identity when relevant. */
	virtual FText GetNodeTitle(ENodeTitleType::Type TitleType) const override;
	/** Describe actual runtime math, coordinate units, mask/field conventions and fallbacks. */
	virtual FText GetTooltipText() const override;
	/** Allow authored node deletion; subsequent compilation validates required outputs. */
	virtual bool CanUserDeleteNode() const override { return true; }
	/** Reconstruct typed pins after operation changes and notify the graph. */
	virtual void PostEditChangeProperty(FPropertyChangedEvent& Event) override;
	/** Return the operation scalar, vector or biome-weight pin type. */
	FEdGraphPinType GetOutputType() const;
};

UCLASS()
class ULTIMATEVOXELWORLDSEDITOR_API UVWVEdGraphSchema : public UEdGraphSchema
{
	GENERATED_BODY()
public:
	/** Populate the shared graph editor menu with surface/underground operations. */
	virtual void GetGraphContextActions(FGraphContextMenuBuilder& ContextMenuBuilder) const override;
	/** Validate direction/types, single-input links and acyclic dependencies. */
	virtual const FPinConnectionResponse CanCreateConnection(const UEdGraphPin* A, const UEdGraphPin* B) const override;
	/** Choose the editor scalar/vector/biome pin color. */
	virtual FLinearColor GetPinTypeColor(const FEdGraphPinType& PinType) const override;
};
