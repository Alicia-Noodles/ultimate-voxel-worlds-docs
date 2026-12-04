# C++ integration

Depend on `UltimateVoxelWorldsRuntime` from your game or adapter module. Include only
the public headers you need. Runtime code must not depend on `UltimateVoxelWorldsEditor`.

```csharp
// YourGame.Build.cs
PublicDependencyModuleNames.AddRange(new string[] {
    "Core", "CoreUObject", "Engine", "UltimateVoxelWorldsRuntime"
});
```

```cpp
#include "VWVWorldActor.h"
#include "VWVChunkCoordinates.h"

// Invoke on the game thread with a valid authority-side world and registered ID.
bool PlaceBlock(AVWVWorldActor* World, FIntVector Cell, FName BlockId)
{
    return IsValid(World) && World->HasAuthority()
        && World->SetVoxelBlockAt(Cell, BlockId);
}

// Mathematical floor division is essential at negative coordinates.
FIntVector Chunk, Local;
const bool bValid = VWVChunkCoordinates::ToChunkAndLocal(
    FIntVector(-1, 0, -17), FIntVector(16, 16, 16), Chunk, Local);
// bValid=true; Chunk=(-1,0,-2), Local=(15,0,15).
```

This is integration sample code, not a separately compiled test target. Network
clients submit player-owned edit requests instead of calling the authority setter.
Use the world's coordinate/trace helpers for Unreal-space hit results; integer
voxel coordinates are not centimetres. Transform and Voxel Size matter.

Generation workers consume immutable native snapshots. UObject/render component
operations and Blueprint callbacks belong on the game thread. Do not make worker
tasks read mutable Data Assets or edit live render components.

Use [world API](../reference/runtime/vwvworldactor.md),
[chunk coordinate helpers](../reference/runtime/vwvchunkcoordinates.md) and
[network editing](../reference/runtime/vwvblockeditcomponent.md) for signatures.
