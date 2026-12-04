"""Refresh the documentation's imported guides and source-derived public API. No UE required."""
from pathlib import Path
import hashlib
import json
import re
import shutil
import tomllib

SITE = Path(__file__).resolve().parents[1]
ROOT = SITE.parent
PLUGIN = ROOT / 'Plugins/UltimateVoxelWorlds'
CONTENT = SITE / 'content'
GUIDES = {
    'GettingStarted': 'getting-started', 'ReleaseIntegration': 'integration',
    'ReleaseLimitations': 'limitations', 'BiomeGraph': 'biome-graph',
    'ShorelinesAndUnderwaterBlocks': 'shorelines',
    'FeatureShapeDesigner_20261117': 'feature-designer',
    'FeatureActors_20261117': 'feature-actors', 'TreesAndVillages': 'trees-and-villages',
    'Playground': 'playground', 'PinkBlossomGrove': 'pink-blossom-grove',
    'BlockMaterials': 'block-materials',
    'MeshDecorations': 'mesh-decorations', 'BlockPlacementOccupancy': 'placement-occupancy',
    'FluidFlow': 'fluid-flow', 'FluidReactions': 'fluid-reactions',
    'FluidInteraction': 'fluid-interaction', 'FluidNetworking': 'fluid-networking',
    'MultiplayerFoundation': 'multiplayer', 'ChunkNetworkRelevancy': 'network-relevancy',
    'WorldChangeSaving': 'world-saving', 'StartupPreload': 'startup-preload',
    'Minimap': 'minimap', 'WorldDataAndMaps': 'world-data',
    'ChunkStreaming': 'chunk-streaming', 'StreamingBudgets': 'streaming-budgets',
    'Performance': 'performance', 'WaterMaterial': 'water-material',
    'StylizedSky': 'sky', 'BlockClouds': 'clouds', 'RayTracingControls': 'ray-tracing',
    'Milestone3': 'underground',
}


def write(relative, text):
    path = CONTENT / relative
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text.rstrip() + '\n', encoding='utf-8')


def masked(source):
    """Mask comments and literals without moving source offsets."""
    return re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'',
                  lambda m: ''.join('\n' if c == '\n' else ' ' for c in m[0]),
                  source, flags=re.S)


def closing(text, start, left='(', right=')'):
    depth = 0
    for i in range(start, len(text)):
        if text[i] == left:
            depth += 1
        elif text[i] == right:
            depth -= 1
            if not depth:
                return i + 1
    raise ValueError(f'Unbalanced {left} at {start}')


def comment_before(source, pos):
    match = re.search(r'/\*\*((?:(?!/\*).)*?)\*/\s*$', source[:pos], re.S)
    if not match:
        return ''
    return re.sub(r'^\s*\* ?', '', match[1], flags=re.M).strip()


def scopes(source, clean):
    """Find class/struct bodies, retaining immediate access and type ownership."""
    rows = []
    for m in re.finditer(r'\b(class|struct)\s+(?:\w+_API\s+)?(\w+)\s*(?:\bfinal\b\s*)?(?::[^;{}]+)?\{', clean):
        start = clean.index('{', m.start(), m.end())
        rows.append((m[2], start, closing(clean, start, '{', '}'), m[1]))
    return rows


def owner_access(clean, containers, pos):
    candidates = [s for s in containers if s[1] < pos < s[2]]
    if not candidates:
        return '', 'public'
    name, start, _, kind = max(candidates, key=lambda s: s[1])
    access = 'public' if kind == 'struct' else 'private'
    depth = 0
    # Access labels inside inline bodies or nested types must not affect the parent.
    for t in re.finditer(r'[{}]|\b(public|protected|private)\s*:', clean[start + 1:pos]):
        if t[0] == '{': depth += 1
        elif t[0] == '}': depth -= 1
        elif depth == 0: access = t[1]
    return name, access


def declaration(source, clean, start):
    """Read a declaration, omitting an inline function's body, preserving defaults."""
    parens = brackets = 0
    for i in range(start, len(clean)):
        c = clean[i]
        if c == '(': parens += 1
        elif c == ')': parens -= 1
        elif c == '[': brackets += 1
        elif c == ']': brackets -= 1
        elif not parens and not brackets:
            if c == ';': return source[start:i + 1].strip()
            if c == '{': return source[start:i].strip() + ';'
    return source[start:].strip()


def member_name(decl, kind):
    if kind == 'FUNCTION':
        match = re.search(r'(\w+)\s*\(', decl)
    else:
        match = re.search(r'(\w+)\s*(?:\[[^]]*\])?\s*(?:=|;|\{)', decl)
    return match[1] if match else 'Declaration'


def import_guides():
    omitted = []
    for stem, slug in GUIDES.items():
        path = PLUGIN / ('Documentation/Milestone3.md' if stem == 'Milestone3' else f'Docs/{stem}.md')
        body = path.read_text(encoding='utf-8-sig')
        # Imported engineering notes have historical verification sections. The website
        # centralizes candidate status instead of presenting those as current certification.
        body = re.split(r'(?mi)^## (?:Validation(?: scope)?|Verification(?:.*)?|Camera navigation follow-up|Scope and validation)\s*$', body)[0]
        def link(match):
            label, target = match[1], match[2]
            if re.match(r'https?://|mailto:|#', target):
                return match[0]
            name = Path(target.split('#')[0]).stem
            fragment = '#' + target.split('#', 1)[1] if '#' in target else ''
            if name in GUIDES:
                return f'[{label}]({GUIDES[name]}.md{fragment})'
            if name == 'ReleaseValidation':
                return f'[{label}](../integration/status.md)'
            omitted.append({'guide': slug, 'label': label, 'target': target})
            return label  # Historical log/source paths are not public web destinations.
        body = re.sub(r'\[([^\]]+)\]\(([^)]+)\)', link, body)
        body += '\n\n---\n\n[Version and validation](../integration/status.md) · [API reference](../reference/index.md)\n'
        if stem == 'WorldChangeSaving':
            body = body.replace('does not automatically create a save slot or write to disk.',
                                'does not automatically create a save slot or write to disk. For the explicit synchronous SaveGame-slot convenience API, see [Saving example](../examples/saving.md).')
            body = body.replace('Full fluid replication is still outside that networking pass.',
                                'Fluid networking is covered by the later [fluid networking guide](fluid-networking.md).')
        if stem == 'GettingStarted':
            body = body.replace('then spawn/possess your character at the returned location.',
                                'then choose a safe grounded spawn and possess your character. The returned location is the requested preload anchor, not a verified dry floor or capsule-clear spawn.')
        write(f'guides/{slug}.md', body)
    return omitted


def generate_api():
    manifest = {'schema': 1, 'scope': 'Public runtime/editor headers; public reflected members. Native declarations remain in header downloads.', 'headers': []}
    all_members, types = [], []
    nav = {'Runtime': [], 'Editor': []}
    for module, folder in [('Runtime', 'UltimateVoxelWorldsRuntime'), ('Editor', 'UltimateVoxelWorldsEditor')]:
        for header in sorted((PLUGIN / 'Source' / folder / 'Public').glob('*.h')):
            source = header.read_text(encoding='utf-8-sig')
            clean = masked(source)
            containers = scopes(source, clean)
            slug = f'{module.lower()}/{header.stem.lower()}'
            relative = f'reference/{slug}.md'
            parts = [f'# {header.stem}', '', f'**Module:** `{folder}` · **Header:** `{header.name}`', '',
                     f'[Download exact header](../headers/{module.lower()}/{header.name})', '',
                     'Reflected entries below are public declarations. Editor APIs require an editor module; do not include them in packaged runtime code.', '']
            entries = []
            for m in re.finditer(r'\bU(CLASS|STRUCT|ENUM|PROPERTY|FUNCTION)\s*\(', clean):
                end = closing(clean, clean.index('(', m.start(), m.end()))
                meta = source[m.start():end]
                kind = m[1]
                line = source.count('\n', 0, m.start()) + 1
                owner, access = owner_access(clean, containers, m.start())
                if kind in ('PROPERTY', 'FUNCTION'):
                    if access != 'public': continue
                    decl = declaration(source, clean, end)
                    name = member_name(decl, kind)
                else:
                    tail = clean[end:]
                    mm = re.search(r'\b(?:class|struct|enum)\s+(?:class\s+)?(?:\w+_API\s+)?(\w+)', tail)
                    if not mm: continue
                    name = mm[1]
                    decl_start = end + mm.start()
                    brace = clean.find('{', decl_start)
                    if kind == 'ENUM':
                        decl = source[decl_start:closing(clean, brace, '{', '}')] + ';'
                    else:
                        decl = source[decl_start:brace].strip() + ';'
                    types.append({'name': name, 'page': relative, 'kind': kind})
                description = comment_before(source, m.start())
                tooltip = re.search(r'\bToolTip\s*=\s*"((?:\\.|[^"\\])*)"', meta)
                if tooltip: description = tooltip[1].replace('\\n', '\n').replace('\\"', '"')
                anchor = re.sub(r'[^a-z0-9_-]', '-', (owner + '-' + name if owner else name).lower())
                entry = {'name': name, 'owner': owner, 'kind': kind, 'line': line,
                         'description': description, 'declaration': decl, 'metadata': meta,
                         'anchor': anchor, 'page': relative}
                entries.append(entry)
                parts += [f'## {owner + "::" if owner and kind in ("PROPERTY", "FUNCTION") else ""}{name} {{ #{anchor} }}', '',
                          f'`{kind}` · source line {line}', '', description or
                          'No source description is supplied. Consult the declaration and implementation before use.', '',
                          '```cpp', decl, '```', '', '??? info "Unreal metadata"', '',
                          '    ```cpp', *('    ' + l for l in meta.splitlines()), '    ```', '']
            delegates = []
            for m in re.finditer(r'\bDECLARE_(?:DYNAMIC_)?(?:MULTICAST_)?DELEGATE\w*\s*\(', clean):
                end = closing(clean, clean.index('(', m.start(), m.end()))
                delegates.append(source[m.start():end] + ';')
            if delegates:
                parts += ['## Delegate signatures', '', '```cpp', '\n'.join(delegates), '```', '']
            if not entries:
                parts += ['## Native helpers', '', 'This header exposes native helpers rather than reflected Blueprint members. The full declaration below is authoritative.', '']
            parts += ['## Header declarations', '',
                      'The complete source includes native helpers and implementation details. Private declarations are not supported public API.', '',
                      '??? info "Expand source header"', '', '    ```cpp',
                      *('    ' + line for line in source.splitlines()), '    ```', '']
            write(relative, '\n'.join(parts))
            target = CONTENT / f'reference/headers/{module.lower()}/{header.name}'
            target.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(header, target)
            row = {'header': header.name, 'module': folder, 'source': header.relative_to(ROOT).as_posix(),
                   'sha256': hashlib.sha256(header.read_bytes()).hexdigest(), 'page': relative,
                   'members': entries, 'delegates': delegates}
            manifest['headers'].append(row)
            nav[module].append({header.stem: relative})
            all_members.extend(entries)
    total = len(all_members)
    write('reference/api-manifest.json', json.dumps(manifest, indent=2))
    lines = ['# API reference', '', f'Source-derived reference for **{len(manifest["headers"])} public headers** and **{total} reflected declarations** (types, enum definitions, functions and properties).', '',
             'Use the search box for a type, Blueprint function name or property. Each entry preserves the C++ signature, Unreal metadata, source comment and header line. Header downloads retain native methods, enums and helpers.', '',
             '## Common entry points', '',
             '| System | Header |', '| --- | --- |']
    for name, title in [('VWVWorldActor','World lifecycle, streaming, edits and save events'), ('VWVBlockEditComponent','Player-owned multiplayer requests'),
                        ('VWVWorldGraph','Graph operations and runtime data'), ('VWVBiomeDefinition','Biome and feature settings'),
                        ('VWVFeatureShapeAsset','Voxel shapes, variations and actor entries'), ('VWVBlockDistributionGraph','Block/ore distribution'),
                        ('VWVFluidDefinition','Fluid configuration'), ('VWVFluidInteractionComponent','Contact events'),
                        ('VWVBuoyancyComponent','Rigid-body float points'), ('VWVMinimapComponent','Map texture and marker helpers'),
                        ('VWVFeatureActorComponent','Generated actor lifecycle/persistence')]:
        lines.append(f'| {title} | [{name}](runtime/{name.lower()}.md) |')
    lines += ['', '## Public types', '', '| Type | Kind |', '| --- | --- |']
    for item in sorted(types, key=lambda t:t['name']):
        lines.append(f'| [{item["name"]}]({item["page"].removeprefix("reference/")}) | {item["kind"]} |')
    lines += ['', '## Header index', '']
    for module, pages in nav.items():
        lines += [f'### {module}', '']
        for page in pages:
            name, url = next(iter(page.items()))
            lines.append(f'- [{name}]({url.removeprefix("reference/")})')
        lines.append('')
    lines += ['## Scope', '',
              'This generator is a balanced-token source index, not Unreal Header Tool or a full C++ parser. Inherited Unreal members, generated RPC thunks, private/protected reflected members and local variables are excluded from the member catalogue. Native signatures remain in the full header sections. Missing source descriptions are explicitly labelled. Source-description coverage does not prove semantic correctness.', '',
              '[Machine-readable API manifest](api-manifest.json) · [C++ setup](../integration/cpp.md)']
    write('reference/index.md', '\n'.join(lines))
    graph = next(h for h in manifest['headers'] if h['header'] == 'VWVWorldGraph.h')
    ops = next(e for e in graph['members'] if e['name'] == 'EVWVGraphOp')['declaration']
    write('reference/graph-operations.md', '# Graph operations\n\nThe append-only operation enum below comes directly from `VWVWorldGraph.h`. Operations share one graph framework; domains and compiler dependencies constrain where they are valid. Enum membership does not mean every node is suitable in every domain.\n\n```cpp\n' + ops + '\n```\n\nSee [biome authoring](../guides/biome-graph.md), [underground authoring](../guides/underground.md) and [graph API](runtime/vwvworldgraph.md) for usage and settings.\n')
    return nav, {'headers': len(manifest['headers']), 'reflectedEntries': total,
                 'missingPublicDescriptions': sum(not e['description'] for e in all_members if e['kind'] in ('PROPERTY','FUNCTION'))}


def main():
    omitted = import_guides()
    nav, counts = generate_api()
    for original, name in [('ActualWorldVillage.png', 'actual-village.png'), ('Village.png', 'village.png'), ('Trees.png', 'trees.png')]:
        src = ROOT / 'Saved/TreeVillage_20261203' / original
        dest = CONTENT / 'assets' / name
        dest.parent.mkdir(parents=True, exist_ok=True)
        if src.exists(): shutil.copyfile(src, dest)
        elif not dest.exists(): raise FileNotFoundError(src)
    old = SITE / 'zensical.toml'
    url = tomllib.loads(old.read_text(encoding='utf-8')).get('project', {}).get('site_url') if old.exists() else None
    navigation = [{'Home':'index.md'}, {'Start here':[
        {'Getting started':'guides/getting-started.md'}, {'Integration':'guides/integration.md'},
        {'C++ setup':'integration/cpp.md'}, {'Version and validation':'integration/status.md'}, {'Limitations':'guides/limitations.md'}]},
        {'Guides': [{key.replace('-', ' ').title():f'guides/{key}.md'} for key in GUIDES.values() if key not in ('getting-started','integration','limitations')]},
        {'Examples': [{title:f'examples/{page}.md'} for title,page in [('Overview','index'),('Trees and villages','settlements'),('Caves and ores','underground'),('Water and lava','fluids'),('Multiplayer edits','multiplayer'),('Saving changes','saving')]]},
        {'API reference':[{'Overview':'reference/index.md'}, {'Graph operations':'reference/graph-operations.md'}, *({module:pages} for module,pages in nav.items())]}]
    text = '[project]\n'
    if url: text += 'site_url = ' + json.dumps(url) + '\n'
    text += 'docs_dir = "content"\nsite_dir = "docs"\nsite_name = "Ultimate Voxel Worlds"\nsite_author = "ParallelBeamStudio"\nsite_description = "Guides, procedural examples and Blueprint/C++ API reference for Ultimate Voxel Worlds"\ncopyright = "Copyright 2026 ParallelBeamStudio. All Rights Reserved."\n'
    text += 'nav = ' + json.dumps(navigation, ensure_ascii=False).replace(': ', ' = ') + '\n'
    text += '\n[project.theme]\nfeatures = ["navigation.tabs", "navigation.sections", "navigation.top", "navigation.indexes", "search.suggest", "search.highlight", "content.code.copy"]\n\n[project.theme.palette]\nprimary = "teal"\naccent = "cyan"\n'
    text += '\n[project.markdown_extensions]\nadmonition = {}\nattr_list = {}\n"pymdownx.details" = {}\n"pymdownx.superfences" = {}\n'
    old.write_text(text, encoding='utf-8')
    write('.nojekyll', '')
    report = {**counts, 'importedGuides':len(GUIDES), 'historicalLinksRenderedAsPlainText':omitted}
    (SITE / 'generation-report.json').write_text(json.dumps(report, indent=2), encoding='utf-8')
    print(json.dumps({k:v for k,v in report.items() if k != 'historicalLinksRenderedAsPlainText'}))


if __name__ == '__main__':
    main()
