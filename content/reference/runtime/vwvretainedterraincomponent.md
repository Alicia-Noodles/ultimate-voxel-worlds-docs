# VWVRetainedTerrainComponent

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVRetainedTerrainComponent.h`

[Download exact header](../headers/runtime/VWVRetainedTerrainComponent.h)

Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.

## UVWVRetainedTerrainComponent { #uvwvretainedterraincomponent }

`CLASS` · source line 13

Experimental retained terrain renderer. PMC sections remain authoritative for collision and edits.

```cpp
class ULTIMATEVOXELWORLDSRUNTIME_API UVWVRetainedTerrainComponent : public UProceduralMeshComponent;
```

??? info "Unreal metadata"

    ```cpp
    UCLASS(NotBlueprintable, Transient)
    ```

## Header declarations

The complete source includes native helpers and implementation details. Private declarations are not supported public API.

??? info "Expand source header"

    ```cpp
    // Copyright 2026 ParallelBeamStudio. All Rights Reserved.
    #pragma once
    #include "ProceduralMeshComponent.h"
    #include "VWVRetainedTerrainComponent.generated.h"
    
    class UStaticMesh;
    class UStaticMeshComponent;
    
    /** Cancel pending render conversions before the runtime module unloads. */
    void ShutdownVWVRetainedTerrainRendering();
    
    /** Experimental retained terrain renderer. PMC sections remain authoritative for collision and edits. */
    UCLASS(NotBlueprintable, Transient)
    class ULTIMATEVOXELWORLDSRUNTIME_API UVWVRetainedTerrainComponent : public UProceduralMeshComponent
    {
        GENERATED_BODY()
    public:
        /** Publish final section geometry after the existing safe mesh/collision transaction. Game thread only. */
        bool SynchronizeRetainedRendering(bool bGeometryChanged = false);
        /** Mirror visibility, materials' primitive flags and ray-tracing participation to the retained renderer. */
        void UpdateRetainedRenderFlags();
        /** Native diagnostic access to the current immutable rendering asset, or null for legacy rendering. */
        UStaticMesh* GetRetainedMesh() const { return RetainedMesh; }
        /** Native diagnostic access to the collision-free rendering component. */
        UStaticMeshComponent* GetRetainedRenderComponent() const { return RetainedRenderComponent; }
        virtual FPrimitiveSceneProxy* CreateSceneProxy() override;
        virtual void OnComponentDestroyed(bool bDestroyingHierarchy) override;
    protected:
        virtual void OnVisibilityChanged() override;
        virtual void OnHiddenInGameChanged() override;
    private:
        /** Immutable transient render buffers; replaced on edits, never mutated while a proxy can reference them. */
        UPROPERTY(Transient) TObjectPtr<UStaticMesh> RetainedMesh;
        /** Engine static-mesh proxy provides retained raster, shadow and ray-tracing commands; collision stays on this PMC. */
        UPROPERTY(Transient) TObjectPtr<UStaticMeshComponent> RetainedRenderComponent;
        /** Release the optional renderer and resume the ordinary PMC scene proxy. */
        void ReleaseRetainedRendering();
    };
    ```
