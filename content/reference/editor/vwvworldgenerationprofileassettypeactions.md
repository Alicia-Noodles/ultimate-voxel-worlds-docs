# VWVWorldGenerationProfileAssetTypeActions

**Module:** `UltimateVoxelWorldsEditor` · **Header:** `VWVWorldGenerationProfileAssetTypeActions.h`

[Download exact header](../headers/editor/VWVWorldGenerationProfileAssetTypeActions.h)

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
    #include "AssetTypeActions_Base.h"
    
    class FVWVWorldGenerationProfileAssetTypeActions : public FAssetTypeActions_Base
    {
    public:
    	/** Return the Content Browser display name of this asset type. */
    	virtual FText GetName() const override;
    	/** Return the Content Browser asset-type tint, independent of generated biome/material colors. */
    	virtual FColor GetTypeColor() const override;
    	/** Return the UObject asset class handled by this asset action. */
    	virtual UClass* GetSupportedClass() const override;
    	/** Return the Content Browser category flags for this asset type. */
    	virtual uint32 GetCategories() override;
    	/** Open compatible selected assets in their existing voxel editor toolkit. */
    	virtual void OpenAssetEditor(const TArray<UObject*>& Objects,TSharedPtr<IToolkitHost> Host) override;
    };
    ```
