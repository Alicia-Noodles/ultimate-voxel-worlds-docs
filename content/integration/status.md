# Version and validation

This website is generated from the working source checkout, with source hashes in
the [API manifest](../reference/api-manifest.json). The descriptor currently says
**1.0.0-rc.2**, but older archives with that label do not include every newer source addition.

## Package versus source

The earlier rc.2 package passed its clean UE 5.8.2 Win64 plugin builds, clean-demo
automation and cook/stage checks. Its release report recorded 97 automation passes.
Those results do not qualify a package rebuilt from later source changes.

The newer terrain-adaptive village source has a successful full host build and three
focused feature checks, plus bounded generated-world captures. No new packaged
multiplayer soak or FPS benchmark was run for that village revision. Owner visual
acceptance and refreshed distribution archives remain separate steps.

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
