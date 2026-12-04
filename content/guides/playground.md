# Blueprint playground

Enable **Show Plugin Content**, open `/UltimateVoxelWorlds/Maps/M_Playground`, and press Play in standalone mode. This independent example needs no survival plugin. Its editable pawn, GameMode and CommonUI widget live in `/UltimateVoxelWorlds/Samples/Playground`.

| Control | Action |
| --- | --- |
| WASD / mouse | Fly / look |
| E / Q | Fly up / down |
| Tab | Open the block and liquid palette |
| Left mouse | Dig the picked block or remove its liquid |
| Right mouse | Place the selected block or liquid in the adjacent cell |
| F | Toggle the camera-mounted torch |

Select an entry in the palette to return to the world. **Return to world** closes it without changing your selection. Editing uses loaded-voxel ray queries with a configurable `EditReach` (default 1,200 cm). The map registers the palette's block definitions, including ores, village materials and pink-grove blocks; liquid entries use the existing fluid registry and simulation settings.

The torch is a movable Spotlight component named `Torch` on `BP_VWVPlaygroundPawn`, attached to `ViewCamera`. Change its intensity, color, range, cone or shadow settings in that Blueprint. It starts enabled, illuminates approximately 20 metres, and follows the view during cave exploration. It does not place persistent torch blocks. Its lighting cost depends on the scene and shadow settings.

All pawn input, palette selection and torch toggling are editable Blueprint graphs. The editor-only `VWVPlaygroundExampleBuilder` authors these assets; the packaged game does not call that authoring utility. The widget derives from `CommonUserWidget`. No native pawn or widget subclass was added.

This is a **standalone editing example**. For a multiplayer game, route input through the owning player's `VWVBlockEditComponent` request API and apply the existing server validation; direct world setters in this teaching pawn are not a multiplayer request layer. It has no inventory, permissions UI, save-slot UI, swimming or survival dependency.

The playground uses a six-chunk horizontal runtime radius for quick exploration startup. The original `M_Test` map and its world graph are retained. Change streaming radii on the playground's voxel world actor as needed; this example does not establish a 60 fps performance guarantee.

Its fluid step allows up to 128 queued updates, using the plugin's standard setting. The original test map's custom four-update budget is retained there. Adjust **Max Fluid Updates Per Step** and **Fluid Simulation Budget Ms** on the world actor to trade response speed against CPU work.


---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
