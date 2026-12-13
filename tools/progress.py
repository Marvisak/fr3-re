"""Print decompilation progress from docs/functions.csv and write the README card docs/progress/fr3.svg.
status: todo (no source), matching (compiles to the original bytes), nonmatching (source exists, bytes differ),
library (Watcom runtime, located by tools/libsyms.py; not counted, like mafia-re leaves out the C runtime).
Bar = matching bytes / all bytes. Implemented = functions with source.
Exact = byte-exact share of implemented bytes: a function counts only when it matches completely, weighted by size.
Average = mean per-function score over implemented functions (score column, written by match.py: 100 for a match,
reccmp-style instruction similarity otherwise), like mafia-re's Accuracy: partial credit, every function equal."""
import collections, csv, pathlib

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

SVG = '''<svg xmlns="http://www.w3.org/2000/svg" width="400" height="144" viewBox="0 0 400 144" role="img" aria-label="fr3.exe: {done:.2f}% decompiled">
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
<rect class="card" x="4.5" y="4.5" width="391" height="135" rx="6"/>
<text x="24" y="38" font-size="18" font-weight="600">fr3.exe</text>
<text x="376" y="38" font-size="18" font-weight="600" text-anchor="end">{done:.2f}%</text>
<rect class="track" x="24" y="50" width="352" height="8" rx="4"/>
<rect class="bar" x="24" y="50" width="{bar:.2f}" height="8" rx="4"/>
<text class="muted" x="24" y="86" font-size="13">Implemented</text>
<text x="376" y="86" font-size="13" text-anchor="end">{impl:.2f}% ({impl_n:,} / {n:,})</text>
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
out.write_text(SVG.format(done=done, bar=bar, impl=100 * impl_n / len(rows), impl_n=impl_n, n=len(rows), acc=acc, avg=avg))
print('wrote', out.relative_to(ROOT))
