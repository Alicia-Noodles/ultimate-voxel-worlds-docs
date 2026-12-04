// Copyright 2026 ParallelBeamStudio. All Rights Reserved.
#pragma once

#include "AssetTypeActions_Base.h"

class FVWVWorldGraphAssetTypeActions : public FAssetTypeActions_Base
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
	virtual void OpenAssetEditor(const TArray<UObject*>& InObjects,TSharedPtr<IToolkitHost> EditWithinLevelEditor) override;
};
