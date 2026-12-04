# VWVFluidDefinition

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVFluidDefinition.h`

[Download exact header](../headers/runtime/VWVFluidDefinition.h)

Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.

## FVWVFluidVoxelData { #fvwvfluidvoxeldata }

`STRUCT` · source line 16

Compact fluid cell representation. FluidId zero means empty. State packs a
4-bit level, a source bit, and a 3-bit direction/reservoir kind. Directions
0..5 are +X,-X,+Y,-Y,+Z,-Z; 6 is an ocean reservoir and 7 is stationary.

```cpp
struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVFluidVoxelData;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT(BlueprintType)
    ```

## FVWVFluidVoxelData::FluidId { #fvwvfluidvoxeldata-fluidid }

`PROPERTY` · source line 33

Palette-local fluid index stored in this cell. Resolve through the current world fluid palette; it is not a stable saved fluid name.

```cpp
uint8 FluidId=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Fluid")
    ```

## FVWVFluidVoxelData::State { #fvwvfluidvoxeldata-state }

`PROPERTY` · source line 35

Packed cell fill-level/source state used by the fluid voxel encoding; use the fluid helpers to interpret or construct it.

```cpp
uint8 State=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Fluid")
    ```

## FVWVSavedFluidCell { #fvwvsavedfluidcell }

`STRUCT` · source line 63

Saved IDs remain stable when the runtime fluid palette is rebuilt.

```cpp
struct FVWVSavedFluidCell;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT()
    ```

## FVWVSavedFluidCell::FluidId { #fvwvsavedfluidcell-fluidid }

`PROPERTY` · source line 68

Stable saved fluid definition name. None records an explicitly cleared fluid override rather than an untouched procedural cell.

```cpp
FName FluidId=NAME_None;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(SaveGame)
    ```

## FVWVSavedFluidCell::State { #fvwvsavedfluidcell-state }

`PROPERTY` · source line 70

Saved compact fill/source/direction byte. Decode using the fluid cell helpers; source, stationary and ocean-reservoir states remain distinct.

```cpp
uint8 State=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(SaveGame)
    ```

## FVWVFluidEditPage { #fvwvfluideditpage }

`STRUCT` · source line 77

Fixed 16^3 world-voxel page, independent of editable streaming chunk dimensions.
Sparse: sorted uint16 local indices + uint32 packed values. Dense after 1024 edits.
Packed values use the world's stable saved-name palette in the upper 24 bits and
fluid state in the low byte. Zero is an explicit empty override, not "unmodified".

```cpp
struct FVWVFluidEditPage;
```

??? info "Unreal metadata"

    ```cpp
    USTRUCT()
    ```

## FVWVFluidEditPage::Indices { #fvwvfluideditpage-indices }

`PROPERTY` · source line 86

Sorted sparse voxel indices inside this fixed 16-cubed edit page. Empty when Values is a dense 4096-entry page.

```cpp
TArray<uint16> Indices;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(SaveGame)
    ```

## FVWVFluidEditPage::Values { #fvwvfluideditpage-values }

`PROPERTY` · source line 88

Packed saved-name-palette ID and cell state values, aligned with sparse Indices or directly indexed in dense mode. Zero is explicit empty; Unmodified means no override.

```cpp
TArray<uint32> Values;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(SaveGame)
    ```

## FVWVFluidEditPage::Count { #fvwvfluideditpage-count }

`PROPERTY` · source line 90

Number of explicitly overridden voxels in the page, including empty overrides. Used to promote sparse storage to dense representation.

```cpp
int32 Count=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(SaveGame)
    ```

## UVWVFluidDefinition { #uvwvfluiddefinition }

`CLASS` · source line 131

Shared static/flowing fluid metadata. Use a translucent material for visible water.

```cpp
class ULTIMATEVOXELWORLDSRUNTIME_API UVWVFluidDefinition : public UPrimaryDataAsset;
```

??? info "Unreal metadata"

    ```cpp
    UCLASS(BlueprintType)
    ```

## UVWVFluidDefinition::FluidId { #uvwvfluiddefinition-fluidid }

`PROPERTY` · source line 139

Stable fluid definition name; None indicates no fluid where supported.

```cpp
FName FluidId=TEXT("Water");
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Fluid")
    ```

## UVWVFluidDefinition::DisplayName { #uvwvfluiddefinition-displayname }

`PROPERTY` · source line 141

Human-readable label shown to creators or players; does not change the stable identity used by rules and saves.

```cpp
FText DisplayName;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Fluid")
    ```

## UVWVFluidDefinition::Material { #uvwvfluiddefinition-material }

`PROPERTY` · source line 142

Assign a translucent or masked material suitable for fluid surfaces.

```cpp
TObjectPtr<UMaterialInterface> Material=nullptr;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Rendering",meta=(ToolTip="Assign a translucent or masked material suitable for fluid surfaces."))
    ```

## UVWVFluidDefinition::DebugColor { #uvwvfluiddefinition-debugcolor }

`PROPERTY` · source line 144

Color used to distinguish this fluid in diagnostics and debug presentation.

```cpp
FLinearColor DebugColor=FLinearColor(0.08f,0.42f,0.75f,0.55f);
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Rendering",meta=(ClampMin="0",ClampMax="1"))
    ```

## UVWVFluidDefinition::bCollision { #uvwvfluiddefinition-bcollision }

`PROPERTY` · source line 145

Static water normally has no collision. Enable this only if the fluid mesh should block queries or physics.

```cpp
bool bCollision=false;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Collision",meta=(ToolTip="Static water normally has no collision. Enable this only if the fluid mesh should block queries or physics."))
    ```

## UVWVFluidDefinition::GameplayTags { #uvwvfluiddefinition-gameplaytags }

`PROPERTY` · source line 147

Gameplay classification tags attached to this fluid definition, for game-specific queries/adapters.

```cpp
FGameplayTagContainer GameplayTags;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Tags")
    ```

## UVWVFluidDefinition::bEnableFlow { #uvwvfluiddefinition-benableflow }

`PROPERTY` · source line 148

Allow this fluid to fall and spread when voxel fluid simulation is enabled. Existing source cells act as reservoirs.

```cpp
bool bEnableFlow=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Flow",meta=(ToolTip="Allow this fluid to fall and spread when voxel fluid simulation is enabled. Existing source cells act as reservoirs."))
    ```

## UVWVFluidDefinition::HorizontalLevelLoss { #uvwvfluiddefinition-horizontallevelloss }

`PROPERTY` · source line 149

Level lost per horizontal cell. Larger values spread a shorter distance. Downward flow retains full height.

```cpp
int32 HorizontalLevelLoss=2;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Flow",meta=(ClampMin="1",ClampMax="15",ToolTip="Level lost per horizontal cell. Larger values spread a shorter distance. Downward flow retains full height."))
    ```

## UVWVFluidDefinition::bAllowGreedyMeshing { #uvwvfluiddefinition-ballowgreedymeshing }

`PROPERTY` · source line 150

Merge coplanar full-height stationary fluid faces. UV0 repeats per voxel; disable for custom materials requiring a separate 0..1 UV island per cell. Flowing/sloped faces are never merged. Regenerate after changing.

```cpp
bool bAllowGreedyMeshing=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Rendering",meta=(ToolTip="Merge coplanar full-height stationary fluid faces. UV0 repeats per voxel; disable for custom materials requiring a separate 0..1 UV island per cell. Flowing/sloped faces are never merged. Regenerate after changing."))
    ```

## UVWVFluidDefinition::bSupportsBuoyancy { #uvwvfluiddefinition-bsupportsbuoyancy }

`PROPERTY` · source line 151

Allow VWV Buoyancy components to apply lift in this fluid. Detection/events still work when disabled.

```cpp
bool bSupportsBuoyancy=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Interaction",meta=(ToolTip="Allow VWV Buoyancy components to apply lift in this fluid. Detection/events still work when disabled."))
    ```

## UVWVFluidDefinition::Density { #uvwvfluiddefinition-density }

`PROPERTY` · source line 152

Mass density in kg per cubic metre, used for displaced-volume lift. Water is approximately 1000 kg per cubic metre. Does not change voxel flow.

```cpp
float Density=1000.f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Interaction",meta=(ClampMin="0",ToolTip="Mass density in kg per cubic metre, used for displaced-volume lift. Water is approximately 1000 kg per cubic metre. Does not change voxel flow."))
    ```

## UVWVFluidDefinition::LinearDrag { #uvwvfluiddefinition-lineardrag }

`PROPERTY` · source line 153

Linear velocity damping rate per second at full immersion for VWV Buoyancy components. Independent of lift.

```cpp
float LinearDrag=1.5f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Interaction",meta=(ClampMin="0",ToolTip="Linear velocity damping rate per second at full immersion for VWV Buoyancy components. Independent of lift."))
    ```

## UVWVFluidDefinition::AngularDrag { #uvwvfluiddefinition-angulardrag }

`PROPERTY` · source line 154

Angular velocity damping rate per second at full immersion for VWV Buoyancy components.

```cpp
float AngularDrag=1.f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Interaction",meta=(ClampMin="0",ToolTip="Angular velocity damping rate per second at full immersion for VWV Buoyancy components."))
    ```

## UVWVFluidDefinition::CurrentSpeed { #uvwvfluiddefinition-currentspeed }

`PROPERTY` · source line 155

Optional current speed along a flowing cell's stored direction, used by buoyancy drag. Zero disables current. An authored speed, not a measured simulation velocity; stationary/source cells have no current.

```cpp
float CurrentSpeed=0.f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Interaction",meta=(ClampMin="0",Units="cm/s",ToolTip="Optional current speed along a flowing cell's stored direction, used by buoyancy drag. Zero disables current. An authored speed, not a measured simulation velocity; stationary/source cells have no current."))
    ```

## Header declarations

The complete source includes native helpers and implementation details. Private declarations are not supported public API.

??? info "Expand source header"

    ```cpp
    // Copyright 2026 ParallelBeamStudio. All Rights Reserved.
    #pragma once
    
    #include "CoreMinimal.h"
    #include "Engine/DataAsset.h"
    #include "GameplayTagContainer.h"
    #include "VWVFluidDefinition.generated.h"
    
    class UMaterialInterface;
    
    /**
     * Compact fluid cell representation. FluidId zero means empty. State packs a
     * 4-bit level, a source bit, and a 3-bit direction/reservoir kind. Directions
     * 0..5 are +X,-X,+Y,-Y,+Z,-Z; 6 is an ocean reservoir and 7 is stationary.
     */
    USTRUCT(BlueprintType)
    struct ULTIMATEVOXELWORLDSRUNTIME_API FVWVFluidVoxelData
    {
    	GENERATED_BODY()
    	/** Low four bits encoding cell fill level. */
    	static constexpr uint8 LevelMask=0x0f;
    	/** State bit marking a full source cell. */
    	static constexpr uint8 SourceMask=0x10;
    	/** High three state bits encoding flow direction, ocean reservoir or stationary state. */
    	static constexpr uint8 DirectionMask=0xe0;
    	/** Maximum encoded full-cell level, fifteen. */
    	static constexpr uint8 FullLevel=15;
    	// 0..5 are face directions. 6 marks water connected to the ocean head.
    	static constexpr uint8 OceanReservoir=6;
    	/** Stationary direction sentinel, distinct from the six axes and ocean reservoir. */
    	static constexpr uint8 NoDirection=7;
    	/** Palette-local fluid index stored in this cell. Resolve through the current world fluid palette; it is not a stable saved fluid name. */
    	UPROPERTY(BlueprintReadOnly,Category="Fluid") uint8 FluidId=0;
    	/** Packed cell fill-level/source state used by the fluid voxel encoding; use the fluid helpers to interpret or construct it. */
    	UPROPERTY(BlueprintReadOnly,Category="Fluid") uint8 State=0;
    	/** True when the runtime fluid palette index is zero. */
    	bool IsEmpty() const { return FluidId==0; }
    	/** Procedural cave-water classification is pending; this is distinct from proven dry air. Never persisted as a player edit. */
    	bool IsUnresolved() const {return FluidId==0&&State==1;}
    	/** Reserve an otherwise unused empty-ID encoding for pending static water data. */
    	static FVWVFluidVoxelData Unresolved(){FVWVFluidVoxelData R;R.State=1;return R;}
    	/** Decode the low four state bits as cell level 0..15. */
    	uint8 GetLevel() const { return State&LevelMask; }
    	/** Read the source flag without inferring flow or ocean connectivity. */
    	bool IsSource() const { return (State&SourceMask)!=0; }
    	/** Decode 0..5 as axis neighbors, 6 as ocean reservoir, and 7 as stationary. */
    	uint8 GetFlowDirection() const { return (State&DirectionMask)>>5; }
    	/** Encode a palette ID, clamped level, source flag and direction; empty ID/level produces an empty cell and sources use full level. */
    	static FVWVFluidVoxelData Make(uint8 Id,uint8 Level,bool bSource=false,uint8 Direction=NoDirection)
    	{
    		FVWVFluidVoxelData R;if(Id&&Level){R.FluidId=Id;R.State=(bSource?FullLevel:FMath::Min(Level,FullLevel))|(bSource?SourceMask:0)|((Direction&7)<<5);}return R;
    	}
    	bool operator==(const FVWVFluidVoxelData& Other) const {return FluidId==Other.FluidId&&State==Other.State;}
    	bool operator!=(const FVWVFluidVoxelData& Other) const {return !(*this==Other);}
    	/** Encode a full stationary source for a nonzero runtime fluid palette ID. */
    	static FVWVFluidVoxelData MakeFullSource(uint8 InFluidId)
    	{
    		FVWVFluidVoxelData Result; Result.FluidId=InFluidId; Result.State=FullLevel|SourceMask|(NoDirection<<5); return Result;
    	}
    };
    
    /** Saved IDs remain stable when the runtime fluid palette is rebuilt. */
    USTRUCT()
    struct FVWVSavedFluidCell
    {
    	GENERATED_BODY()
    	/** Stable saved fluid definition name. None records an explicitly cleared fluid override rather than an untouched procedural cell. */
    	UPROPERTY(SaveGame) FName FluidId=NAME_None;
    	/** Saved compact fill/source/direction byte. Decode using the fluid cell helpers; source, stationary and ocean-reservoir states remain distinct. */
    	UPROPERTY(SaveGame) uint8 State=0;
    };
    
    /** Fixed 16^3 world-voxel page, independent of editable streaming chunk dimensions.
     * Sparse: sorted uint16 local indices + uint32 packed values. Dense after 1024 edits.
     * Packed values use the world's stable saved-name palette in the upper 24 bits and
     * fluid state in the low byte. Zero is an explicit empty override, not "unmodified". */
    USTRUCT()
    struct FVWVFluidEditPage
    {
    	GENERATED_BODY()
    	/** Fixed page side, 4096-cell volume and sparse-to-dense promotion count respectively. */
    	static constexpr int32 Side=16,Volume=4096,SparseLimit=1024;
    	/** Dense page sentinel for untouched procedural fluid; zero instead records an explicit empty override. */
    	static constexpr uint32 Unmodified=MAX_uint32;
    	/** Sorted sparse voxel indices inside this fixed 16-cubed edit page. Empty when Values is a dense 4096-entry page. */
    	UPROPERTY(SaveGame) TArray<uint16> Indices;
    	/** Packed saved-name-palette ID and cell state values, aligned with sparse Indices or directly indexed in dense mode. Zero is explicit empty; Unmodified means no override. */
    	UPROPERTY(SaveGame) TArray<uint32> Values;
    	/** Number of explicitly overridden voxels in the page, including empty overrides. Used to promote sparse storage to dense representation. */
    	UPROPERTY(SaveGame) int32 Count=0;
    	/** True when the page uses direct 4096-cell storage rather than sorted sparse indices. */
    	bool IsDense() const {return Indices.IsEmpty()&&Values.Num()==Volume;}
    	/** Return a local voxel index search/insertion offset in sorted sparse Indices. */
    	int32 LowerBound(uint16 Index) const
    	{
    		int32 L=0,R=Indices.Num();while(L<R){const int32 M=L+(R-L)/2;if(Indices[M]<Index)L=M+1;else R=M;}return L;
    	}
    	/** Read an explicit page override; false means untouched, distinct from a returned explicit empty value zero. */
    	bool Find(uint16 Index,uint32& Value) const
    	{
    		if(Index>=Volume)return false;
    		if(IsDense()){Value=Values[Index];return Value!=Unmodified;}
    		const int32 I=LowerBound(Index);if(!Indices.IsValidIndex(I)||Indices[I]!=Index||!Values.IsValidIndex(I))return false;
    		Value=Values[I];return Value!=Unmodified;
    	}
    	/** Returns true only for a newly overridden voxel. Updates keep one entry. */
    	bool Set(uint16 Index,uint32 Value)
    	{
    		if(Index>=Volume||Value==Unmodified)return false;
    		if(IsDense()){const bool bNew=Values[Index]==Unmodified;Values[Index]=Value;Count+=bNew?1:0;return bNew;}
    		const int32 I=LowerBound(Index);
    		if(Indices.IsValidIndex(I)&&Indices[I]==Index){Values[I]=Value;return false;}
    		Indices.Insert(Index,I);Values.Insert(Value,I);++Count;
    		if(Count>=SparseLimit)
    		{
    			TArray<uint32> Dense;Dense.Init(Unmodified,Volume);
    			for(int32 J=0;J<Indices.Num();++J)Dense[Indices[J]]=Values[J];
    			Indices.Empty();Values=MoveTemp(Dense);
    		}
    		return true;
    	}
    	/** Visit explicitly overridden local indices/packed values in either sparse or dense mode. */
    	template<typename Visitor> void ForEach(Visitor&& Visit) const
    	{
    		if(IsDense()){for(int32 I=0;I<Volume;++I)if(Values[I]!=Unmodified)Visit(uint16(I),Values[I]);}
    		else for(int32 I=0;I<Indices.Num();++I)if(Values.IsValidIndex(I)&&Values[I]!=Unmodified)Visit(Indices[I],Values[I]);
    	}
    };
    
    /** Shared static/flowing fluid metadata. Use a translucent material for visible water. */
    UCLASS(BlueprintType)
    class ULTIMATEVOXELWORLDSRUNTIME_API UVWVFluidDefinition : public UPrimaryDataAsset
    {
    	GENERATED_BODY()
    /** Initialize fluid asset rendering, collision and interaction defaults. */
    public:
    	UVWVFluidDefinition();
    	/** Stable fluid definition name; None indicates no fluid where supported. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Fluid") FName FluidId=TEXT("Water");
    	/** Human-readable label shown to creators or players; does not change the stable identity used by rules and saves. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Fluid") FText DisplayName;
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Rendering",meta=(ToolTip="Assign a translucent or masked material suitable for fluid surfaces.")) TObjectPtr<UMaterialInterface> Material=nullptr;
    	/** Color used to distinguish this fluid in diagnostics and debug presentation. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Rendering",meta=(ClampMin="0",ClampMax="1")) FLinearColor DebugColor=FLinearColor(0.08f,0.42f,0.75f,0.55f);
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Collision",meta=(ToolTip="Static water normally has no collision. Enable this only if the fluid mesh should block queries or physics.")) bool bCollision=false;
    	/** Gameplay classification tags attached to this fluid definition, for game-specific queries/adapters. */
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Tags") FGameplayTagContainer GameplayTags;
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Flow",meta=(ToolTip="Allow this fluid to fall and spread when voxel fluid simulation is enabled. Existing source cells act as reservoirs.")) bool bEnableFlow=true;
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Flow",meta=(ClampMin="1",ClampMax="15",ToolTip="Level lost per horizontal cell. Larger values spread a shorter distance. Downward flow retains full height.")) int32 HorizontalLevelLoss=2;
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Rendering",meta=(ToolTip="Merge coplanar full-height stationary fluid faces. UV0 repeats per voxel; disable for custom materials requiring a separate 0..1 UV island per cell. Flowing/sloped faces are never merged. Regenerate after changing.")) bool bAllowGreedyMeshing=true;
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Interaction",meta=(ToolTip="Allow VWV Buoyancy components to apply lift in this fluid. Detection/events still work when disabled.")) bool bSupportsBuoyancy=true;
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Interaction",meta=(ClampMin="0",ToolTip="Mass density in kg per cubic metre, used for displaced-volume lift. Water is approximately 1000 kg per cubic metre. Does not change voxel flow.")) float Density=1000.f;
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Interaction",meta=(ClampMin="0",ToolTip="Linear velocity damping rate per second at full immersion for VWV Buoyancy components. Independent of lift.")) float LinearDrag=1.5f;
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Interaction",meta=(ClampMin="0",ToolTip="Angular velocity damping rate per second at full immersion for VWV Buoyancy components.")) float AngularDrag=1.f;
    	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Interaction",meta=(ClampMin="0",Units="cm/s",ToolTip="Optional current speed along a flowing cell's stored direction, used by buoyancy drag. Zero disables current. An authored speed, not a measured simulation velocity; stationary/source cells have no current.")) float CurrentSpeed=0.f;
    	/** Return the stable primary asset identity used by Unreal asset management; independent of transient voxel palette indices. */
    	virtual FPrimaryAssetId GetPrimaryAssetId() const override;
    };
    ```
