# Interactive feature shape designer — November 17, 2026

## Using it

1. Open an existing Voxel Feature Shape data asset using its normal Shape Designer editor.
2. Choose the part and variation in the selectors. `+ Part` creates an empty part with its first variation; `+ Variation` adds an alternative to the selected part. Rename them and adjust weights in Details.
3. Choose a voxel block data asset in the block picker, then enable painting. The chosen variation is displayed explicitly while painting; the other parts remain visible using the preview seed. Disabling painting restores the ordinary weighted preview.
4. Paint: left-click a visible block face to add an adjacent block. Right-click erases a block from the active variation. Erase mode makes left-click erase too. Other parts/variations are not edited.
5. Empty space uses the horizontal `Plane Z` in voxel coordinates. The grid shows that construction plane; a yellow outline shows the current target. Plane Z can be negative. The displayed grid is a guide, not an editing boundary.
6. Box Fill / Box Erase: click the first corner, then the opposite corner. The yellow outline previews the inclusive box. Change Plane Z between the two clicks to construct a taller box from empty space. Escape cancels the pending box. A right-click still erases a single block.
7. `Max cells / box` limits each operation (initially 4096); rejected operations show an explanation and do not change the asset. The brush fills/replaces only the active variation. Painting an existing coordinate replaces its block without adding duplicates.
8. Undo/Redo buttons or Ctrl+Z/Ctrl+Y restore asset changes. Alt+left drag orbits, middle drag pans, and the wheel zooms. Painting updates do not reset the camera. Clicks are individual undo operations; this first version does not provide continuous drag strokes.
9. Save using the asset editor’s normal Save control. No runtime regeneration format or feature placement configuration changes are needed.

The coordinate arrays remain available in Details for precise adjustments. Painting is initially disabled to protect existing assets from accidental clicks. Box mode or an adjustable plane is the initial construction toolset; symmetry, copy/paste, flood fill, and world-selection capture are not included in this first increment.

## Integration

Edits write the existing `Parts[Part].Variants[Variant].Voxels` offsets and block references. Other parts, variants, weights, shape identity and bottom-gap filling settings remain intact. Each operation participates in Unreal’s transaction system, marks the package dirty and refreshes the existing preview. The palette choice is strongly held for the editor session to survive garbage collection before the first painted voxel.

The preview uses analytic voxel-box ray picking, so no new physics mesh or collision cook is required for authoring. The existing preview mesh, environment and orbit controls are reused. Unreal UObject edits occur on the editor thread. No gameplay UI or runtime generation code is added.

## Files

- `Private/VWVFeatureShapeAssetEditor.h/.cpp`: authoring controls, asset selection, part/variation creation and undo refresh.
- `Private/VWVFeatureShapePreviewViewport.h/.cpp`: picking, construction-plane grid, target/box outline, brush operations and camera preservation.
- `Private/VWVFeatureShapeBrush.h`: shared editor-only bounded inclusive box edit.
- `Private/Tests/VWVFeatureShapeBrushTests.cpp`: focused regression coverage.



---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
