// Copyright 2026 ParallelBeamStudio. All Rights Reserved.
#pragma once

#include "Modules/ModuleManager.h"

class FUltimateVoxelWorldsEditorModule : public IModuleInterface
{
public:
	/** Register this module services and asset integrations during Unreal module startup. */
	virtual void StartupModule() override;
	/** Unregister this module services and release its registrations before module unload. */
	virtual void ShutdownModule() override;
};
