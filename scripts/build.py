"""Reproducible strict build, GitHub Pages marker and local validation."""
from pathlib import Path
import subprocess
import sys

site = Path(__file__).resolve().parents[1]
if (site.parent / 'Plugins/UltimateVoxelWorlds/Source').is_dir():
    subprocess.run([sys.executable, str(site / 'scripts/generate.py')], cwd=site, check=True)
else:
    print('Documentation-only checkout: building committed guides/API. Refresh source-derived pages from the Unreal project checkout.', flush=True)
subprocess.run([sys.executable, '-m', 'zensical', 'build', '--clean', '--strict'], cwd=site, check=True)
# Zensical intentionally omits dotfiles from the content copy.
(site / 'docs/.nojekyll').touch()
subprocess.run([sys.executable, str(site / 'scripts/check_site.py')], cwd=site, check=True)
