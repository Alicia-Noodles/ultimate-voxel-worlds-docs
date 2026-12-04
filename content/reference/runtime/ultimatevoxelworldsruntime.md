# UltimateVoxelWorldsRuntime

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `UltimateVoxelWorldsRuntime.h`

[Download exact header](../headers/runtime/UltimateVoxelWorldsRuntime.h)

Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.

## Native helpers

This header exposes native helpers rather than reflected Blueprint members. The full declaration below is authoritative.

## Header declarations

The complete source includes native helpers and implementation details. Private declarations are not supported public API.

??? info "Expand source header"

    ```cpp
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
    ```
