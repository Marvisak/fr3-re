"""Print decompilation progress from docs/functions.csv and write the README card docs/progress/fr3.svg.
status: todo (no source), matching (compiles to the original bytes), nonmatching (source exists, bytes differ),
library (Watcom runtime, located by tools/libsyms.py; not counted, like mafia-re leaves out the C runtime).
Bar = matching bytes / all bytes. Implemented = functions with source.
Exact = byte-exact share of implemented bytes: a function counts only when it matches completely, weighted by size.
Average = mean per-function score over implemented functions (score column, written by match.py: 100 for a match,
reccmp-style instruction similarity otherwise), like mafia-re's Accuracy: partial credit, every function equal.
Also rewrites the Functions/Matching columns of docs/file-map.md and the per-file table in README.md (between the
`<!-- files -->` markers), so nobody edits those by hand."""
import collections, csv, pathlib, re

ROOT = pathlib.Path(__file__).resolve().parent.parent
allrows = list(csv.DictReader(open(ROOT / 'docs' / 'functions.csv')))
rows = [r for r in allrows if r['status'] != 'library']
print(f"library      {len(allrows) - len(rows):5} functions  (Watcom runtime, not counted)")
size = collections.Counter()
count = collections.Counter(r['status'] for r in rows)
for r in rows:
    size[r['status']] += int(r['size'])
total = sum(size.values())
for status in sorted(count):
    print(f'{status:12} {count[status]:5} functions  {size[status]:8} bytes  {100 * size[status] / total:5.1f}%')

impl_n = count['matching'] + count['nonmatching']
impl_b = size['matching'] + size['nonmatching']
done = 100 * size['matching'] / total
acc = 100 * size['matching'] / impl_b if impl_b else 0
scores = [float(r.get('score') or 0) for r in rows if r['status'] in ('matching', 'nonmatching')]
avg = sum(scores) / len(scores) if scores else 0
print(f'exact {acc:.2f}% of implemented bytes, average {avg:.2f}% per function')

# Per object (file-map.md ranges): function count and how many match.
fmap = ROOT / 'docs' / 'file-map.md'
fm = fmap.read_bytes().decode()
by_addr = sorted((int(r['address'], 16), r['status']) for r in allrows)
objects = []  # (number, functions, matching, library, source)
def object_row(m):
    lo, hi = int(m[2], 16), int(m[3], 16)
    st = [s for a, s in by_addr if lo <= a <= hi]
    ok = st.count('matching')
    objects.append((int(m[1]), len(st), ok, st.count('library') == len(st), m[4].strip()))
    return f'| {m[1]} | `{m[2]}-{m[3]}` | {len(st)} | {ok or ''} |'
fm = re.sub(r'^\| (\d+) \| `([0-9a-f]+)-([0-9a-f]+)` \| \d+ \| \d* \|(?=.*\| ([^|]*) \|\r?$)', object_row, fm, flags=re.M)
fmap.write_bytes(fm.encode())
code_objects = [o for o in objects if not o[3]]
complete = sum(1 for o in code_objects if o[2] == o[1])

# README: one row per object that has a source file, the rest summed up.
started = [o for o in code_objects if o[4]]
rest = [o for o in code_objects if not o[4]]
lines = ['| # | Source | Matching | |', '| ---: | --- | ---: | --- |']
for num, n, ok, _, source in started:
    pct = 100 * ok / n
    blocks = int(pct // 10)  # rounded down: an unfinished object never shows a full bar
    links = ', '.join(f'[{s}](src/{s})' for s in source.split(', '))
    lines.append(f'| {num} | {links} | {ok} / {n} | {'█' * blocks}{'░' * (10 - blocks)} {'✅' if ok == n else f'{pct:.0f}%'} |')
lines.append(f'| | {len(rest)} objects without source | {sum(o[2] for o in rest)} / {sum(o[1] for o in rest):,} | |')
readme = ROOT / 'README.md'
rt = readme.read_bytes().decode()
eol = '\r\n' if '\r\n' in rt else '\n'
rt = re.sub(r'(<!-- files -->).*?(<!-- /files -->)', lambda m: m[1] + eol + eol.join(lines) + eol + m[2], rt, flags=re.S)
readme.write_bytes(rt.encode())
print(f'objects      {complete} of {len(code_objects)} complete, {len(started)} with source')

SVG = '''<svg xmlns="http://www.w3.org/2000/svg" width="400" height="164" viewBox="0 0 400 164" role="img" aria-label="fr3.exe: {done:.2f}% decompiled">
<style>
  .card {{ fill: #ffffff; stroke: #d0d7de; }}
  .track {{ fill: #eaeef2; }}
  .bar {{ fill: #1a7f37; }}
  text {{ font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Helvetica, Arial, sans-serif; fill: #1f2328; font-variant-numeric: tabular-nums; }}
  .muted {{ fill: #59636e; }}
  @media (prefers-color-scheme: dark) {{
    .card {{ fill: #0d1117; stroke: #3d444d; }}
    .track {{ fill: #262c36; }}
    .bar {{ fill: #3fb950; }}
    text {{ fill: #f0f6fc; }}
    .muted {{ fill: #9198a1; }}
  }}
</style>
<rect class="card" x="4.5" y="4.5" width="391" height="155" rx="6"/>
<text x="24" y="38" font-size="18" font-weight="600">fr3.exe</text>
<text x="376" y="38" font-size="18" font-weight="600" text-anchor="end">{done:.2f}%</text>
<rect class="track" x="24" y="50" width="352" height="8" rx="4"/>
<rect class="bar" x="24" y="50" width="{bar:.2f}" height="8" rx="4"/>
<text class="muted" x="24" y="86" font-size="13">Implemented</text>
<text x="376" y="86" font-size="13" text-anchor="end">{impl:.2f}% ({impl_n:,} / {n:,})</text>
<text class="muted" x="24" y="146" font-size="13">Object files complete</text>
<text x="376" y="146" font-size="13" text-anchor="end">{complete:,} / {objects:,}</text>
<text class="muted" x="24" y="106" font-size="13">Accuracy, exact (by bytes)</text>
<text x="376" y="106" font-size="13" text-anchor="end">{acc:.2f}%</text>
<text class="muted" x="24" y="126" font-size="13">Accuracy, average (per function)</text>
<text x="376" y="126" font-size="13" text-anchor="end">{avg:.2f}%</text>
</svg>
'''
out = ROOT / 'docs' / 'progress' / 'fr3.svg'
out.parent.mkdir(exist_ok=True)
# A sliver of progress still shows as a visible dot (the bar's rounded ends need at least 8px).
bar = 352 * done / 100 and max(352 * done / 100, 8)
out.write_text(SVG.format(done=done, bar=bar, impl=100 * impl_n / len(rows), impl_n=impl_n, n=len(rows), acc=acc, avg=avg, complete=complete, objects=len(code_objects)))
print('wrote', out.relative_to(ROOT))

# docs/progress/files.svg: every code object as a square (link order), then one bar per object with a source file.
from xml.sax.saxutils import escape
W, COLS, CELL = 800, 50, 14
grid_rows = -(-len(code_objects) // COLS)
grid_top = 60
list_top = grid_top + grid_rows * CELL + 36
height = list_top + 22 * len(started) + 44
parts = [f'''<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{height}" viewBox="0 0 {W} {height}" role="img" aria-label="fr3.exe object files: {complete} of {len(code_objects)} complete">
<style>
  .card {{ fill: #ffffff; stroke: #d0d7de; }}
  .track {{ fill: #eaeef2; }}
  .done {{ fill: #1a7f37; }}
  .part {{ fill: #bf8700; }}
  text {{ font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Helvetica, Arial, sans-serif; fill: #1f2328; font-variant-numeric: tabular-nums; }}
  .muted {{ fill: #59636e; }}
  @media (prefers-color-scheme: dark) {{
    .card {{ fill: #0d1117; stroke: #3d444d; }}
    .track {{ fill: #262c36; }}
    .done {{ fill: #3fb950; }}
    .part {{ fill: #d29922; }}
    text {{ fill: #f0f6fc; }}
    .muted {{ fill: #9198a1; }}
  }}
</style>
<rect class="card" x="4.5" y="4.5" width="{W - 9}" height="{height - 9}" rx="6"/>
<text x="24" y="38" font-size="18" font-weight="600">Object files</text>
<text x="{W - 24}" y="38" font-size="13" text-anchor="end"><tspan class="done">■</tspan> complete {complete}   <tspan class="part">■</tspan> in progress {len(started) - sum(1 for o in started if o[2] == o[1])}   <tspan class="track">■</tspan> not started {len(rest)}</text>''']
for i, (num, n, ok, _, source) in enumerate(code_objects):
    cls = 'done' if ok == n else 'part' if source or ok else 'track'
    x, y = 24 + (i % COLS) * CELL, grid_top + (i // COLS) * CELL
    parts.append(f'<rect class="{cls}" x="{x}" y="{y}" width="{CELL - 3}" height="{CELL - 3}" rx="2"><title>#{num} {escape(source or "no source")}: {ok} / {n}</title></rect>')
parts.append(f'<text x="24" y="{list_top - 12}" font-size="14" font-weight="600">With source</text>')
BAR_X, BAR_W = 400, 290
for i, (num, n, ok, _, source) in enumerate(started):
    y = list_top + 22 * i
    w = BAR_W * ok / n
    parts.append(f'<text class="muted" x="56" y="{y + 11}" font-size="13" text-anchor="end">{num}</text>')
    parts.append(f'<text x="68" y="{y + 11}" font-size="13">{escape(source)}</text>')
    parts.append(f'<rect class="track" x="{BAR_X}" y="{y + 2}" width="{BAR_W}" height="10" rx="5"/>')
    if ok:
        parts.append(f'<rect class="{"done" if ok == n else "part"}" x="{BAR_X}" y="{y + 2}" width="{max(w, 10):.1f}" height="10" rx="5"/>')
    parts.append(f'<text x="{W - 24}" y="{y + 11}" font-size="13" text-anchor="end">{ok} / {n}</text>')
y = list_top + 22 * len(started) + 16
parts.append(f'<text class="muted" x="68" y="{y}" font-size="13">{len(rest)} objects without source</text>')
parts.append(f'<text class="muted" x="{W - 24}" y="{y}" font-size="13" text-anchor="end">{sum(o[2] for o in rest)} / {sum(o[1] for o in rest):,}</text>')
parts.append('</svg>')
files_svg = ROOT / 'docs' / 'progress' / 'files.svg'
files_svg.write_text('\n'.join(parts) + '\n', encoding='utf-8')
print('wrote', files_svg.relative_to(ROOT))
