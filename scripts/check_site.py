"""Validate the built site's local links, fragments, API coverage and source freshness."""
from html.parser import HTMLParser
from pathlib import Path
from urllib.parse import unquote, urlsplit
import hashlib
import json
import sys

SITE = Path(__file__).resolve().parents[1]
OUTPUT = SITE / 'docs'


class Page(HTMLParser):
    def __init__(self, path):
        super().__init__(convert_charrefs=True)
        self.path, self.ids, self.links = path, set(), []
        self.feed(path.read_text(encoding='utf-8'))

    def handle_starttag(self, tag, attributes):
        attrs = dict(attributes)
        if 'id' in attrs: self.ids.add(attrs['id'])
        for key in ('href', 'src'):
            if key in attrs: self.links.append(attrs[key])


def main():
    errors = []
    pages = {p.resolve(): Page(p) for p in OUTPUT.rglob('*.html')}
    checked = 0
    for path, page in pages.items():
        for target in page.links:
            url = urlsplit(target)
            if url.scheme or url.netloc or target.startswith('data:'): continue
            # 404 templates intentionally contain root-relative hosting links.
            if path.name == '404.html': continue
            linkpath = unquote(url.path)
            dest = ((OUTPUT / linkpath.lstrip('/')) if linkpath.startswith('/')
                    else path.parent / linkpath).resolve() if linkpath else path
            if dest.is_dir(): dest /= 'index.html'
            if not dest.exists():
                errors.append(f'{path.relative_to(OUTPUT)} -> missing {target}')
            elif url.fragment and dest.suffix == '.html':
                other = pages.get(dest)
                if other and unquote(url.fragment) not in other.ids:
                    errors.append(f'{path.relative_to(OUTPUT)} -> missing anchor {target}')
            checked += 1
    manifest = json.loads((SITE / 'content/reference/api-manifest.json').read_text(encoding='utf-8'))
    source_root = SITE.parent / 'Plugins/UltimateVoxelWorlds/Source'
    source_available = source_root.is_dir()
    expected = sorted(source_root.glob('*/Public/*.h')) if source_available else []
    actual = {h['source'] for h in manifest['headers']}
    if source_available and actual != {p.relative_to(SITE.parent).as_posix() for p in expected}:
        errors.append('Public header coverage differs from source.')
    count = 0
    for header in manifest['headers']:
        src = SITE.parent / header['source']
        if source_available and hashlib.sha256(src.read_bytes()).hexdigest() != header['sha256']:
            errors.append(f'Stale API header: {header["header"]}; regenerate.')
        output = OUTPUT / header['page'].removeprefix('reference/').removesuffix('.md')
        output = OUTPUT / 'reference' / output.relative_to(OUTPUT) / 'index.html'
        html = pages.get(output.resolve())
        if not html:
            errors.append(f'Missing API output: {output}')
            continue
        for member in header['members']:
            if member['anchor'] not in html.ids:
                errors.append(f'Missing member anchor: {header["header"]}::{member["name"]}')
            count += 1
    if not (OUTPUT / '.nojekyll').exists(): errors.append('Missing docs/.nojekyll for GitHub Pages.')
    result = {'htmlPages': len(pages), 'localLinksChecked': checked,
              'publicHeaders':len(manifest['headers']), 'sourceFreshnessChecked':source_available,
              'reflectedEntries':count, 'errors':errors}
    (SITE / 'check-report.json').write_text(json.dumps(result, indent=2), encoding='utf-8')
    print(json.dumps(result, indent=2))
    return bool(errors)


if __name__ == '__main__':
    sys.exit(main())
