// Copyright 2026 ParallelBeamStudio. All Rights Reserved.
#pragma once

#include "Modules/ModuleManager.h"

class FUltimateVoxelWorldsRuntimeModule : public IModuleInterface
{
public:
	/** Runtime module startup hook; intentionally no global registration or editor service dependency. */
	virtual void StartupModule() override;
	/** Cancel pending retained-render conversions before unloading; generation jobs remain owned by world actors. */
	virtual void ShutdownModule() override;
};
