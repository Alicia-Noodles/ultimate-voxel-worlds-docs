# Ultimate Voxel Worlds documentation website

Uses the same Zensical 0.1.5 / static GitHub Pages workflow as Ultimate Mass Projectiles.
No Unreal launch, asset edits or native build is required.

Website: https://alicia-noodles.github.io/ultimate-voxel-worlds-docs/

Repository: https://github.com/Alicia-Noodles/ultimate-voxel-worlds-docs

From this directory, with Python 3.12:

```powershell
python -m venv .venv
.venv/Scripts/python -m pip install -r requirements.txt
.venv/Scripts/python scripts/build.py
.venv/Scripts/zensical serve
```

Open the address printed by `serve`. `docs/index.html` is the built entry point,
but serve the site over HTTP for search and directory navigation.

Edit the authored pages in `content/`. `generate.py` refreshes `content/guides/`,
`content/reference/`, graph operations, bundled screenshots and `zensical.toml`
from this checkout. It does not overwrite the authored home, examples or integration pages.
The API reference records header hashes and source locations in `api-manifest.json`.
It covers public headers, public reflected members, enum values and delegate
signatures. Header downloads also retain native declarations. This is a source
reference, not a compiler-generated ABI or a claim that all native helpers are
supported extension points.

In a documentation-only clone, `build.py` builds the committed content without
requiring Unreal or plugin sources. In the host project checkout it also refreshes
the imported guides and API. Website-only edits to imported guides may be replaced
by that next source refresh; make lasting guide corrections in the plugin's Docs too.

## Publishing using the Mass Projectiles method

1. Create a dedicated documentation repository (do not push this host project).
2. Set `site_url` in `zensical.toml` to its actual Pages URL. The generator preserves it.
3. Run `scripts/build.py` to regenerate, build strictly, check links and create `docs/.nojekyll`.
4. Commit this directory's Markdown, scripts, configuration and generated `docs/`.
5. In GitHub Settings → Pages choose **Deploy from a branch**, **main**, **/docs**.

The initial publication uses the dedicated repository above, authorized by the publisher.
Markdown edits become live only after rebuilding and committing the generated `docs/`.
Free distribution does not grant an open-source license; retain the plugin's notices.

Copyright 2026 ParallelBeamStudio. All Rights Reserved.
