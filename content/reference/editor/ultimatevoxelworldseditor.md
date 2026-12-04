# UltimateVoxelWorldsEditor

**Module:** `UltimateVoxelWorldsEditor` · **Header:** `UltimateVoxelWorldsEditor.h`

[Download exact header](../headers/editor/UltimateVoxelWorldsEditor.h)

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
    
    class FUltimateVoxelWorldsEditorModule : public IModuleInterface
    {
    public:
    	/** Register this module services and asset integrations during Unreal module startup. */
    	virtual void StartupModule() override;
    	/** Unregister this module services and release its registrations before module unload. */
    	virtual void ShutdownModule() override;
    };
    ```
