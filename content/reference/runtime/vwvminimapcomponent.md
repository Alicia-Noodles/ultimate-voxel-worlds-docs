# VWVMinimapComponent

**Module:** `UltimateVoxelWorldsRuntime` · **Header:** `VWVMinimapComponent.h`

[Download exact header](../headers/runtime/VWVMinimapComponent.h)

Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.

## UVWVMinimapComponent { #uvwvminimapcomponent }

`CLASS` · source line 12

Client-local surface map. UI lives in Blueprint; no scene capture or extra voxel chunks.

```cpp
class ULTIMATEVOXELWORLDSRUNTIME_API UVWVMinimapComponent : public UActorComponent;
```

??? info "Unreal metadata"

    ```cpp
    UCLASS(ClassGroup=(VoxelWorld),meta=(BlueprintSpawnableComponent))
    ```

## UVWVMinimapComponent::VoxelWorld { #uvwvminimapcomponent-voxelworld }

`PROPERTY` · source line 20

Voxel world this component operates on. Configure explicitly when automatic resolution would be ambiguous.

```cpp
TObjectPtr<AVWVWorldActor> VoxelWorld;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Minimap")
    ```

## UVWVMinimapComponent::FollowActor { #uvwvminimapcomponent-followactor }

`PROPERTY` · source line 22

Optional actor whose location centers the client-local minimap when following is enabled.

```cpp
TObjectPtr<AActor> FollowActor;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Minimap")
    ```

## UVWVMinimapComponent::bFollowPlayer { #uvwvminimapcomponent-bfollowplayer }

`PROPERTY` · source line 24

Follow the configured actor or local player instead of using a fixed MapCenterWorld.

```cpp
bool bFollowPlayer=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Minimap")
    ```

## UVWVMinimapComponent::MapCenterWorld { #uvwvminimapcomponent-mapcenterworld }

`PROPERTY` · source line 26

Fixed world-space map center used when automatic following is disabled.

```cpp
FVector MapCenterWorld=FVector::ZeroVector;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Minimap")
    ```

## UVWVMinimapComponent::Resolution { #uvwvminimapcomponent-resolution }

`PROPERTY` · source line 28

Width and height in pixels of the generated square minimap texture.

```cpp
int32 Resolution=256;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Minimap",meta=(ClampMin="32",ClampMax="1024"))
    ```

## UVWVMinimapComponent::VoxelsPerPixel { #uvwvminimapcomponent-voxelsperpixel }

`PROPERTY` · source line 30

Number of horizontal voxels represented by one map pixel; higher values show a larger area with less detail.

```cpp
int32 VoxelsPerPixel=1;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Minimap",meta=(ClampMin="1",ClampMax="64"))
    ```

## UVWVMinimapComponent::UpdateInterval { #uvwvminimapcomponent-updateinterval }

`PROPERTY` · source line 32

Seconds between minimap update scheduling opportunities; does not spawn scene captures or extra terrain chunks.

```cpp
float UpdateInterval=.1f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Minimap",meta=(ClampMin="0.05"))
    ```

## UVWVMinimapComponent::TilesPerUpdate { #uvwvminimapcomponent-tilesperupdate }

`PROPERTY` · source line 34

Maximum cached/generated raster tiles processed during one minimap update.

```cpp
int32 TilesPerUpdate=8;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Minimap",meta=(ClampMin="1"))
    ```

## UVWVMinimapComponent::NewRequestsPerUpdate { #uvwvminimapcomponent-newrequestsperupdate }

`PROPERTY` · source line 36

Maximum new raster-tile requests issued in an update; zero prevents new requests while retaining cached presentation.

```cpp
int32 NewRequestsPerUpdate=2;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Minimap",meta=(ClampMin="0"))
    ```

## UVWVMinimapComponent::RasterCacheMB { #uvwvminimapcomponent-rastercachemb }

`PROPERTY` · source line 38

Memory budget in megabytes for client-local minimap raster tile caching.

```cpp
int32 RasterCacheMB=16;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Minimap",meta=(ClampMin="1"))
    ```

## UVWVMinimapComponent::MaxVisibleTiles { #uvwvminimapcomponent-maxvisibletiles }

`PROPERTY` · source line 40

Maximum tile count considered for the current map view, bounding raster requests and composition work.

```cpp
int32 MaxVisibleTiles=1024;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Minimap",meta=(ClampMin="1",ClampMax="4096"))
    ```

## UVWVMinimapComponent::bPauseNewRequestsWhileStreaming { #uvwvminimapcomponent-bpausenewrequestswhilestreaming }

`PROPERTY` · source line 42

Defer new minimap raster requests while terrain streaming is busy; already cached map data can still be shown.

```cpp
bool bPauseNewRequestsWhileStreaming=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Minimap")
    ```

## UVWVMinimapComponent::UnknownColor { #uvwvminimapcomponent-unknowncolor }

`PROPERTY` · source line 44

Color used for map regions without a resolved raster tile/sample.

```cpp
FLinearColor UnknownColor=FLinearColor(.025f,.035f,.05f,1);
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Minimap")
    ```

## UVWVMinimapComponent::HeightShading { #uvwvminimapcomponent-heightshading }

`PROPERTY` · source line 46

Multiplier controlling how strongly terrain elevation changes the minimap's shading.

```cpp
float HeightShading=.002f;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Minimap",meta=(ClampMin="0"))
    ```

## UVWVMinimapComponent::MapTexture { #uvwvminimapcomponent-maptexture }

`PROPERTY` · source line 48

Transient client-local texture produced for Blueprint UI. Bind it to an image/material rather than editing its pixels externally.

```cpp
TObjectPtr<UTexture2D> MapTexture;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Transient,Category="Minimap")
    ```

## UVWVMinimapComponent::OnTextureUpdated { #uvwvminimapcomponent-ontextureupdated }

`PROPERTY` · source line 50

Raised after the minimap texture content updates; Blueprint UI can refresh its image binding here.

```cpp
FVWVMinimapTextureUpdated OnTextureUpdated;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintAssignable,Category="Minimap")
    ```

## UVWVMinimapComponent::CachedTiles { #uvwvminimapcomponent-cachedtiles }

`PROPERTY` · source line 52

Number of raster tiles currently held in this minimap's client-local cache.

```cpp
int32 CachedTiles=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Minimap|Debug")
    ```

## UVWVMinimapComponent::TilesRasterized { #uvwvminimapcomponent-tilesrasterized }

`PROPERTY` · source line 54

Number of raster tiles generated by this minimap, for performance diagnostics.

```cpp
int32 TilesRasterized=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Minimap|Debug")
    ```

## UVWVMinimapComponent::MapRequests { #uvwvminimapcomponent-maprequests }

`PROPERTY` · source line 56

Number of map-tile requests issued by this minimap, for diagnostics.

```cpp
int32 MapRequests=0;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Minimap|Debug")
    ```

## UVWVMinimapComponent::bHasPendingTiles { #uvwvminimapcomponent-bhaspendingtiles }

`PROPERTY` · source line 58

True while tiles needed for the current map view are still pending or unresolved.

```cpp
bool bHasPendingTiles=true;
```

??? info "Unreal metadata"

    ```cpp
    UPROPERTY(BlueprintReadOnly,Category="Minimap|Debug")
    ```

## UVWVMinimapComponent::CreateForPlayer { #uvwvminimapcomponent-createforplayer }

`FUNCTION` · source line 60

Return the existing minimap component on a local Player Controller, or create and register one. Returns null for a missing or nonlocal controller; does not create UI or extra voxel chunks.

```cpp
static UVWVMinimapComponent* CreateForPlayer(APlayerController* Player);
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="Voxel World|Minimap")
    ```

## UVWVMinimapComponent::RefreshMap { #uvwvminimapcomponent-refreshmap }

`FUNCTION` · source line 62

Cancel pending map work and discard raster results on the next update. Rebuilds only map presentation; does not regenerate voxel terrain or discard player edits.

```cpp
void RefreshMap();
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintCallable,Category="Minimap")
    ```

## UVWVMinimapComponent::GetMapTexture { #uvwvminimapcomponent-getmaptexture }

`FUNCTION` · source line 64

Return the transient client-local surface texture, or null until the world snapshot and first map frame are available. Display it in Blueprint UI.

```cpp
UTexture2D* GetMapTexture() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="Minimap")
    ```

## UVWVMinimapComponent::WorldToMap { #uvwvminimapcomponent-worldtomap }

`FUNCTION` · source line 66

Convert a world-space position in centimeters to normalized coordinates of the last displayed map: +X north is up and +Y east is right. Values outside 0..1 are off-map; returns the center when no usable world is configured.

```cpp
FVector2D WorldToMap(FVector WorldPosition) const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="Minimap")
    ```

## UVWVMinimapComponent::GetPlayerMarkerOffset { #uvwvminimapcomponent-getplayermarkeroffset }

`FUNCTION` · source line 68

Return the followed actor/pawn offset from the displayed map center, in UI units for DisplaySize. Use as a centered marker render translation; returns zero without a target.

```cpp
FVector2D GetPlayerMarkerOffset(FVector2D DisplaySize=FVector2D(256,256)) const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="Minimap")
    ```

## UVWVMinimapComponent::GetPlayerHeading { #uvwvminimapcomponent-getplayerheading }

`FUNCTION` · source line 70

Return the followed actor/pawn heading in degrees relative to voxel-world +X north. Zero points up; positive angles turn toward +Y east. Returns zero without a target/world.

```cpp
float GetPlayerHeading() const;
```

??? info "Unreal metadata"

    ```cpp
    UFUNCTION(BlueprintPure,Category="Minimap")
    ```

## Delegate signatures

```cpp
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FVWVMinimapTextureUpdated);
```

## Header declarations

The complete source includes native helpers and implementation details. Private declarations are not supported public API.

??? info "Expand source header"

    ```cpp
    // Copyright 2026 ParallelBeamStudio. All Rights Reserved.
    #pragma once
    #include "CoreMinimal.h"
    #include "Components/ActorComponent.h"
    #include "VWVMinimapComponent.generated.h"
    class AVWVWorldActor;
    class APlayerController;
    class UTexture2D;
    struct FVWVMapRasterCache;
    DECLARE_DYNAMIC_MULTICAST_DELEGATE(FVWVMinimapTextureUpdated);
    /** Client-local surface map. UI lives in Blueprint; no scene capture or extra voxel chunks. */
    UCLASS(ClassGroup=(VoxelWorld),meta=(BlueprintSpawnableComponent))
    class ULTIMATEVOXELWORLDSRUNTIME_API UVWVMinimapComponent : public UActorComponent
    {
     GENERATED_BODY()
    /** Initialize a nonreplicated local map with bounded low-frequency background scheduling. */
    public:
     UVWVMinimapComponent();
     /** Voxel world this component operates on. Configure explicitly when automatic resolution would be ambiguous. */
     UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Minimap") TObjectPtr<AVWVWorldActor> VoxelWorld;
     /** Optional actor whose location centers the client-local minimap when following is enabled. */
     UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Minimap") TObjectPtr<AActor> FollowActor;
     /** Follow the configured actor or local player instead of using a fixed MapCenterWorld. */
     UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Minimap") bool bFollowPlayer=true;
     /** Fixed world-space map center used when automatic following is disabled. */
     UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Minimap") FVector MapCenterWorld=FVector::ZeroVector;
     /** Width and height in pixels of the generated square minimap texture. */
     UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Minimap",meta=(ClampMin="32",ClampMax="1024")) int32 Resolution=256;
     /** Number of horizontal voxels represented by one map pixel; higher values show a larger area with less detail. */
     UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Minimap",meta=(ClampMin="1",ClampMax="64")) int32 VoxelsPerPixel=1;
     /** Seconds between minimap update scheduling opportunities; does not spawn scene captures or extra terrain chunks. */
     UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Minimap",meta=(ClampMin="0.05")) float UpdateInterval=.1f;
     /** Maximum cached/generated raster tiles processed during one minimap update. */
     UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Minimap",meta=(ClampMin="1")) int32 TilesPerUpdate=8;
     /** Maximum new raster-tile requests issued in an update; zero prevents new requests while retaining cached presentation. */
     UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Minimap",meta=(ClampMin="0")) int32 NewRequestsPerUpdate=2;
     /** Memory budget in megabytes for client-local minimap raster tile caching. */
     UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Minimap",meta=(ClampMin="1")) int32 RasterCacheMB=16;
     /** Maximum tile count considered for the current map view, bounding raster requests and composition work. */
     UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Minimap",meta=(ClampMin="1",ClampMax="4096")) int32 MaxVisibleTiles=1024;
     /** Defer new minimap raster requests while terrain streaming is busy; already cached map data can still be shown. */
     UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Minimap") bool bPauseNewRequestsWhileStreaming=true;
     /** Color used for map regions without a resolved raster tile/sample. */
     UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Minimap") FLinearColor UnknownColor=FLinearColor(.025f,.035f,.05f,1);
     /** Multiplier controlling how strongly terrain elevation changes the minimap's shading. */
     UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Minimap",meta=(ClampMin="0")) float HeightShading=.002f;
     /** Transient client-local texture produced for Blueprint UI. Bind it to an image/material rather than editing its pixels externally. */
     UPROPERTY(BlueprintReadOnly,Transient,Category="Minimap") TObjectPtr<UTexture2D> MapTexture;
     /** Raised after the minimap texture content updates; Blueprint UI can refresh its image binding here. */
     UPROPERTY(BlueprintAssignable,Category="Minimap") FVWVMinimapTextureUpdated OnTextureUpdated;
     /** Number of raster tiles currently held in this minimap's client-local cache. */
     UPROPERTY(BlueprintReadOnly,Category="Minimap|Debug") int32 CachedTiles=0;
     /** Number of raster tiles generated by this minimap, for performance diagnostics. */
     UPROPERTY(BlueprintReadOnly,Category="Minimap|Debug") int32 TilesRasterized=0;
     /** Number of map-tile requests issued by this minimap, for diagnostics. */
     UPROPERTY(BlueprintReadOnly,Category="Minimap|Debug") int32 MapRequests=0;
     /** True while tiles needed for the current map view are still pending or unresolved. */
     UPROPERTY(BlueprintReadOnly,Category="Minimap|Debug") bool bHasPendingTiles=true;
     /** Return the existing minimap component on a local Player Controller, or create and register one. Returns null for a missing or nonlocal controller; does not create UI or extra voxel chunks. */
     UFUNCTION(BlueprintCallable,Category="Voxel World|Minimap") static UVWVMinimapComponent* CreateForPlayer(APlayerController* Player);
     /** Cancel pending map work and discard raster results on the next update. Rebuilds only map presentation; does not regenerate voxel terrain or discard player edits. */
     UFUNCTION(BlueprintCallable,Category="Minimap") void RefreshMap();
     /** Return the transient client-local surface texture, or null until the world snapshot and first map frame are available. Display it in Blueprint UI. */
     UFUNCTION(BlueprintPure,Category="Minimap") UTexture2D* GetMapTexture() const {return MapTexture;}
     /** Convert a world-space position in centimeters to normalized coordinates of the last displayed map: +X north is up and +Y east is right. Values outside 0..1 are off-map; returns the center when no usable world is configured. */
     UFUNCTION(BlueprintPure,Category="Minimap") FVector2D WorldToMap(FVector WorldPosition) const;
     /** Return the followed actor/pawn offset from the displayed map center, in UI units for DisplaySize. Use as a centered marker render translation; returns zero without a target. */
     UFUNCTION(BlueprintPure,Category="Minimap") FVector2D GetPlayerMarkerOffset(FVector2D DisplaySize=FVector2D(256,256)) const;
     /** Return the followed actor/pawn heading in degrees relative to voxel-world +X north. Zero points up; positive angles turn toward +Y east. Returns zero without a target/world. */
     UFUNCTION(BlueprintPure,Category="Minimap") float GetPlayerHeading() const;
     virtual void TickComponent(float DeltaTime,ELevelTick TickType,FActorComponentTickFunction* TickFunction) override;
     /** Cancel map jobs before the player/world ends play. */
     virtual void EndPlay(const EEndPlayReason::Type Reason) override;
     /** Cancel native work so stale callbacks cannot publish a destroyed component texture. */
     virtual void OnComponentDestroyed(bool bDestroyingHierarchy) override;
    private:
     /** Native raster/view cache pinned by in-flight jobs; contains no UObject references. */
     TSharedPtr<FVWVMapRasterCache,ESPMode::ThreadSafe> Cache;
     /** Source actor used by the current raster cache, detecting source switches. */
     TWeakObjectPtr<AVWVWorldActor> SnapshotWorld;
     /** Captured source revision and last displayed texture resolution/voxels-per-pixel. */
     int32 SnapshotRevision=INDEX_NONE,DisplayResolution=256,DisplayScale=1;
     /** Last accepted voxel XY view center and most recently scheduled center for stationary-view suppression. */
     FIntPoint DisplayCenter=FIntPoint::ZeroValue,LastRequestedCenter=FIntPoint(MAX_int32);
     /** Cancellation epoch and palette/shading signature rejecting stale presentation work. */
     uint32 Epoch=0,StyleHash=0;
     /** One raster job in flight and changed CPU pixels waiting for a texture resource respectively. */
     bool Busy=false,UploadPending=false;
     /** Monotonic next scheduling deadline in seconds. */
     double NextUpdate=0;
     /** Last accepted CPU frame retained until the texture-region upload is queued. */
     TArray<FColor> DisplayPixels;
     /** Resolve the configured actor, controller pawn or owner without spawning anything. */
     AActor* PlayerTarget() const;
     /** Create/reuse and update the transient texture on the game thread with safe render-thread buffer cleanup. */
     void Upload();
     /** Cancel the current raster epoch and detach in-flight results without waiting for workers. */
     void CancelWork();
    };
    ```
