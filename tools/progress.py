"""Print decompilation progress from docs/functions.csv."""
import csv, collections, pathlib

rows = list(csv.DictReader(open(pathlib.Path(__file__).parent.parent / 'docs' / 'functions.csv')))
total = sum(int(r['size']) for r in rows)
by = collections.Counter()
for r in rows:
    by[r['status']] += int(r['size'])
for status, size in sorted(by.items()):
    n = sum(r['status'] == status for r in rows)
    print(f'{status:12} {n:5} functions  {size:8} bytes  {100 * size / total:5.1f}%')
