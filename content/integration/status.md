# Version and validation

This website is generated from the working source checkout, with source hashes in
the [API manifest](../reference/api-manifest.json). The descriptor currently says
**1.0.0-rc.3**. Older archives do not include every newer source addition.

## Package versus source

The December 4 rc.3 candidate passed UE 5.8.2 Win64 Editor, Development and Shipping
plugin builds. Its clean customer installation passed **100 automation tests**, with
zero warnings, failures or unrun tests. The content audit loaded **579 assets** and
found **54 compiled graph programs**, no missing assets and no external project-content
dependencies. A focused Blueprint torch-input test also passed.

The full host Editor target built successfully. All four demo maps cooked and packaged.
A short normal-windowed D3D12 cooked startup check loaded 338 chunks, opened the actual
Blueprint palette, toggled the torch off/on, wrote screenshots and exited normally.
This is not a long gameplay, multiplayer soak or FPS benchmark. Owner visual acceptance
and final Fab upload/submission remain separate steps.

An earlier launch of the same demo with `-RenderOffscreen` reset its D3D12 device.
The later windowed pass does not establish the reset's cause or long-session GPU
stability. A non-Nanite virtual-shadow-map marking-queue warning remains. Quality and
ray-tracing settings were not reduced to obtain a pass.

## Performance limits

A recorded 1080p RX 6800M standalone run at a 20-chunk radius measured roughly
50 FPS looking ahead and 59 looking down. This is historical hardware-specific
evidence, not a 60-FPS guarantee. Rendering/shadow workload and content matter alongside
generation budgets. Do not compare editor and standalone timings as equivalent.

## Website verification is separate

A strict documentation build and local link/anchor checks establish that the site
builds and its links resolve. They do not establish Unreal compilation, gameplay
correctness, multiplayer scale or visual acceptance. The [current limits](../guides/limitations.md)
remain applicable. Building this website does not update the Fab listing or download
archives. Its public documentation repository is separate from the Unreal host project.

Free distribution is the publisher's pricing choice; it does not imply an open-source
license. Copyright 2026 ParallelBeamStudio. All Rights Reserved.
