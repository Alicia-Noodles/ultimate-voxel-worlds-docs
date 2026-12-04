# API reference

Source-derived reference for **53 public headers** and **882 reflected declarations** (types, enum definitions, functions and properties).

Use the search box for a type, Blueprint function name or property. Each entry preserves the C++ signature, Unreal metadata, source comment and header line. Header downloads retain native methods, enums and helpers.

## Common entry points

| System | Header |
| --- | --- |
| World lifecycle, streaming, edits and save events | [VWVWorldActor](runtime/vwvworldactor.md) |
| Player-owned multiplayer requests | [VWVBlockEditComponent](runtime/vwvblockeditcomponent.md) |
| Graph operations and runtime data | [VWVWorldGraph](runtime/vwvworldgraph.md) |
| Biome and feature settings | [VWVBiomeDefinition](runtime/vwvbiomedefinition.md) |
| Voxel shapes, variations and actor entries | [VWVFeatureShapeAsset](runtime/vwvfeatureshapeasset.md) |
| Block/ore distribution | [VWVBlockDistributionGraph](runtime/vwvblockdistributiongraph.md) |
| Fluid configuration | [VWVFluidDefinition](runtime/vwvfluiddefinition.md) |
| Contact events | [VWVFluidInteractionComponent](runtime/vwvfluidinteractioncomponent.md) |
| Rigid-body float points | [VWVBuoyancyComponent](runtime/vwvbuoyancycomponent.md) |
| Map texture and marker helpers | [VWVMinimapComponent](runtime/vwvminimapcomponent.md) |
| Generated actor lifecycle/persistence | [VWVFeatureActorComponent](runtime/vwvfeatureactorcomponent.md) |

## Public types

| Type | Kind |
| --- | --- |
| [AVWVWorldActor](runtime/vwvworldactor.md) | CLASS |
| [EVWVCutawayAxis](runtime/vwvworldactor.md) | ENUM |
| [EVWVFeatureAttachment](runtime/vwvfeatureshapeasset.md) | ENUM |
| [EVWVFeaturePartSurfaceMode](runtime/vwvfeatureshapeasset.md) | ENUM |
| [EVWVFeaturePlacementRuleMode](runtime/vwvbiomedefinition.md) | ENUM |
| [EVWVFluidReactionCell](runtime/vwvfluidreactionrule.md) | ENUM |
| [EVWVGraphDomain](runtime/vwvworldgraph.md) | ENUM |
| [EVWVGraphOp](runtime/vwvworldgraph.md) | ENUM |
| [EVWVGraphValueType](runtime/vwvworldgraph.md) | ENUM |
| [EVWVOreExposure](runtime/vwvblockdistributiongraph.md) | ENUM |
| [EVWVOreShape](runtime/vwvblockdistributiongraph.md) | ENUM |
| [EVWVSampleTerrainPreset](editor/vwvworldgraphfactory.md) | ENUM |
| [EVWVTerrainPreloadState](runtime/vwvworldactor.md) | ENUM |
| [EVWVTextureMaskChannel](runtime/vwvworldgraph.md) | ENUM |
| [FVWVBiomeFeaturePlacement](runtime/vwvbiomedefinition.md) | STRUCT |
| [FVWVBiomeNeighborPreference](runtime/vwvbiomedefinition.md) | STRUCT |
| [FVWVBiomeTransitionRule](runtime/vwvbiomedefinition.md) | STRUCT |
| [FVWVBlockDecorationOverride](runtime/vwvmeshdecoration.md) | STRUCT |
| [FVWVBlockDistributionEntry](runtime/vwvblockdistributiongraph.md) | STRUCT |
| [FVWVBlockDistributionRuntimeEntry](runtime/vwvblockdistributiongraph.md) | STRUCT |
| [FVWVBlockEditResult](runtime/vwvnetworktypes.md) | STRUCT |
| [FVWVBuoyancyPoint](runtime/vwvbuoyancycomponent.md) | STRUCT |
| [FVWVBuoyancyPointState](runtime/vwvbuoyancycomponent.md) | STRUCT |
| [FVWVCaveLayer](runtime/vwvcavegeneration.md) | STRUCT |
| [FVWVChunkDecorationComponents](runtime/vwvmeshdecoration.md) | STRUCT |
| [FVWVDecorationMeshResource](runtime/vwvmeshdecoration.md) | STRUCT |
| [FVWVFeatureActorSaveRecord](runtime/vwvworldsavetypes.md) | STRUCT |
| [FVWVFeatureShapeActor](runtime/vwvfeatureshapeasset.md) | STRUCT |
| [FVWVFeatureShapePart](runtime/vwvfeatureshapeasset.md) | STRUCT |
| [FVWVFeatureShapeVariant](runtime/vwvfeatureshapeasset.md) | STRUCT |
| [FVWVFeatureShapeVoxel](runtime/vwvfeatureshapeasset.md) | STRUCT |
| [FVWVFluidEditPage](runtime/vwvfluiddefinition.md) | STRUCT |
| [FVWVFluidEditStorageStats](runtime/vwvworldactor.md) | STRUCT |
| [FVWVFluidImmersionState](runtime/vwvfluidinteractiontypes.md) | STRUCT |
| [FVWVFluidPointSample](runtime/vwvfluidinteractiontypes.md) | STRUCT |
| [FVWVFluidReactionEvent](runtime/vwvfluidreactionrule.md) | STRUCT |
| [FVWVFluidVoxelData](runtime/vwvfluiddefinition.md) | STRUCT |
| [FVWVGenerationStats](runtime/vwvworldactor.md) | STRUCT |
| [FVWVGraphBiomeWeight](runtime/vwvworldgraph.md) | STRUCT |
| [FVWVGraphInstruction](runtime/vwvworldgraph.md) | STRUCT |
| [FVWVGraphShapeSettings](runtime/vwvworldgraph.md) | STRUCT |
| [FVWVGraphTextureMask](runtime/vwvworldgraph.md) | STRUCT |
| [FVWVGraphValue](runtime/vwvworldgraph.md) | STRUCT |
| [FVWVMeshDecorationVariant](runtime/vwvmeshdecoration.md) | STRUCT |
| [FVWVNetworkBlockState](runtime/vwvnetworktypes.md) | STRUCT |
| [FVWVNetworkWorldState](runtime/vwvnetworktypes.md) | STRUCT |
| [FVWVOreRule](runtime/vwvblockdistributiongraph.md) | STRUCT |
| [FVWVRayTracingParticipation](runtime/vwvworldactor.md) | STRUCT |
| [FVWVSavedFluidCell](runtime/vwvfluiddefinition.md) | STRUCT |
| [FVWVTerrainRenderStats](runtime/vwvworldactor.md) | STRUCT |
| [FVWVVoxelSaveRecord](runtime/vwvworldsavetypes.md) | STRUCT |
| [FVWVWorldMapSample](runtime/vwvworldactor.md) | STRUCT |
| [FVWVWorldSaveBatch](runtime/vwvworldsavetypes.md) | STRUCT |
| [UVWVBiomeDefinition](runtime/vwvbiomedefinition.md) | CLASS |
| [UVWVBlockDefinition](runtime/vwvblockdefinition.md) | CLASS |
| [UVWVBlockDistributionGraph](runtime/vwvblockdistributiongraph.md) | CLASS |
| [UVWVBlockEditComponent](runtime/vwvblockeditcomponent.md) | CLASS |
| [UVWVBuoyancyComponent](runtime/vwvbuoyancycomponent.md) | CLASS |
| [UVWVCaveGraph](runtime/vwvcavegeneration.md) | CLASS |
| [UVWVCaveGraphFactory](editor/vwvworldgraphfactory.md) | CLASS |
| [UVWVEdGraph](editor/vwvgrapheditortypes.md) | CLASS |
| [UVWVEdGraphNode](editor/vwvgrapheditortypes.md) | CLASS |
| [UVWVEdGraphSchema](editor/vwvgrapheditortypes.md) | CLASS |
| [UVWVFeatureActorComponent](runtime/vwvfeatureactorcomponent.md) | CLASS |
| [UVWVFeatureShapeAsset](runtime/vwvfeatureshapeasset.md) | CLASS |
| [UVWVFluidDefinition](runtime/vwvfluiddefinition.md) | CLASS |
| [UVWVFluidInteractionComponent](runtime/vwvfluidinteractioncomponent.md) | CLASS |
| [UVWVFluidReactionRule](runtime/vwvfluidreactionrule.md) | CLASS |
| [UVWVMeshDecorationPreset](runtime/vwvmeshdecoration.md) | CLASS |
| [UVWVMinimapComponent](runtime/vwvminimapcomponent.md) | CLASS |
| [UVWVMinimapExampleBuilder](editor/vwvminimapexamplebuilder.md) | CLASS |
| [UVWVPlaygroundExampleBuilder](editor/vwvplaygroundexamplebuilder.md) | CLASS |
| [UVWVRetainedTerrainComponent](runtime/vwvretainedterraincomponent.md) | CLASS |
| [UVWVShareDemoBuilder](editor/vwvsharedemobuilder.md) | CLASS |
| [UVWVUndergroundBiomeDefinition](runtime/vwvundergroundgeneration.md) | CLASS |
| [UVWVWorldChangesSaveGame](runtime/vwvworldchangessavegame.md) | CLASS |
| [UVWVWorldGenerationProfile](runtime/vwvbiomedefinition.md) | CLASS |
| [UVWVWorldGraph](runtime/vwvworldgraph.md) | CLASS |
| [UVWVWorldGraphFactory](editor/vwvworldgraphfactory.md) | CLASS |

## Header index

### Runtime

- [UltimateVoxelWorldsRuntime](runtime/ultimatevoxelworldsruntime.md)
- [VWVBiomeDefinition](runtime/vwvbiomedefinition.md)
- [VWVBiomeTerrain](runtime/vwvbiometerrain.md)
- [VWVBlockDefinition](runtime/vwvblockdefinition.md)
- [VWVBlockDistributionGraph](runtime/vwvblockdistributiongraph.md)
- [VWVBlockEditComponent](runtime/vwvblockeditcomponent.md)
- [VWVBuoyancyComponent](runtime/vwvbuoyancycomponent.md)
- [VWVCaveGeneration](runtime/vwvcavegeneration.md)
- [VWVChunkCoordinates](runtime/vwvchunkcoordinates.md)
- [VWVChunkMesher](runtime/vwvchunkmesher.md)
- [VWVChunkPriority](runtime/vwvchunkpriority.md)
- [VWVChunkWorkScheduler](runtime/vwvchunkworkscheduler.md)
- [VWVConnectedWater](runtime/vwvconnectedwater.md)
- [VWVFeatureActorComponent](runtime/vwvfeatureactorcomponent.md)
- [VWVFeatureActorPersistence](runtime/vwvfeatureactorpersistence.md)
- [VWVFeatureCandidateCache](runtime/vwvfeaturecandidatecache.md)
- [VWVFeatureShapeAsset](runtime/vwvfeatureshapeasset.md)
- [VWVFluidDefinition](runtime/vwvfluiddefinition.md)
- [VWVFluidEditMeshCache](runtime/vwvfluideditmeshcache.md)
- [VWVFluidInteractionComponent](runtime/vwvfluidinteractioncomponent.md)
- [VWVFluidInteractionTypes](runtime/vwvfluidinteractiontypes.md)
- [VWVFluidReactionRule](runtime/vwvfluidreactionrule.md)
- [VWVMeshCommitBatch](runtime/vwvmeshcommitbatch.md)
- [VWVMeshDecoration](runtime/vwvmeshdecoration.md)
- [VWVMeshUpdateSafety](runtime/vwvmeshupdatesafety.md)
- [VWVMinimapComponent](runtime/vwvminimapcomponent.md)
- [VWVMinimapData](runtime/vwvminimapdata.md)
- [VWVNetworkTypes](runtime/vwvnetworktypes.md)
- [VWVOceanCaveConnectivity](runtime/vwvoceancaveconnectivity.md)
- [VWVOceanOpeningCache](runtime/vwvoceanopeningcache.md)
- [VWVOceanRefreshPolicy](runtime/vwvoceanrefreshpolicy.md)
- [VWVPlayerEditPolicy](runtime/vwvplayereditpolicy.md)
- [VWVRetainedTerrainComponent](runtime/vwvretainedterraincomponent.md)
- [VWVSurfaceSpawnSearch](runtime/vwvsurfacespawnsearch.md)
- [VWVTerrainEditMeshCache](runtime/vwvterraineditmeshcache.md)
- [VWVUndergroundFieldCache](runtime/vwvundergroundfieldcache.md)
- [VWVUndergroundGeneration](runtime/vwvundergroundgeneration.md)
- [VWVUndergroundWater](runtime/vwvundergroundwater.md)
- [VWVWaterGeneration](runtime/vwvwatergeneration.md)
- [VWVWorldActor](runtime/vwvworldactor.md)
- [VWVWorldChangesSaveGame](runtime/vwvworldchangessavegame.md)
- [VWVWorldDataCache](runtime/vwvworlddatacache.md)
- [VWVWorldGraph](runtime/vwvworldgraph.md)
- [VWVWorldSaveTypes](runtime/vwvworldsavetypes.md)

### Editor

- [UltimateVoxelWorldsEditor](editor/ultimatevoxelworldseditor.md)
- [VWVBlockDistributionGraphAssetTypeActions](editor/vwvblockdistributiongraphassettypeactions.md)
- [VWVGraphEditorTypes](editor/vwvgrapheditortypes.md)
- [VWVMinimapExampleBuilder](editor/vwvminimapexamplebuilder.md)
- [VWVPlaygroundExampleBuilder](editor/vwvplaygroundexamplebuilder.md)
- [VWVShareDemoBuilder](editor/vwvsharedemobuilder.md)
- [VWVWorldGenerationProfileAssetTypeActions](editor/vwvworldgenerationprofileassettypeactions.md)
- [VWVWorldGraphAssetTypeActions](editor/vwvworldgraphassettypeactions.md)
- [VWVWorldGraphFactory](editor/vwvworldgraphfactory.md)

## Scope

This generator is a balanced-token source index, not Unreal Header Tool or a full C++ parser. Inherited Unreal members, generated RPC thunks, private/protected reflected members and local variables are excluded from the member catalogue. Native signatures remain in the full header sections. Missing source descriptions are explicitly labelled. Source-description coverage does not prove semantic correctness.

[Machine-readable API manifest](api-manifest.json) · [C++ setup](../integration/cpp.md)
