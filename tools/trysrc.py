"""Try source alternatives for one function: replace a snippet of a file with each candidate, compile, and print how
many bytes of the function differ. Snippets may contain \\n, or be `@file` to read them from a file; the file is left untouched.
Usage: python tools/trysrc.py <src/file.c> <hex function address> "<snippet>" "<alternative>" ["<alternative>" ...]"""
import csv, os, pathlib, sys
sys.path.insert(0, os.path.dirname(__file__))
import pefile
import match

ROOT = pathlib.Path(__file__).resolve().parent.parent
src, addr = pathlib.Path(sys.argv[1]).resolve(), int(sys.argv[2], 16)
def arg(a):  # `@path` reads the snippet from a file (long snippets don't fit a command line)
    return pathlib.Path(a[1:]).read_text() if a.startswith('@') else a.replace('\\n', '\n')


old, alts = arg(sys.argv[3]), [arg(a) for a in sys.argv[4:]]
text = src.read_bytes().decode().replace('\r\n', '\n')
if old not in text:
    sys.exit('snippet not found')
img = pefile.PE(str(ROOT / 'ghidra' / 'fr3.exe')).get_memory_mapped_image()
size = next(int(r['size']) for r in csv.DictReader(open(ROOT / 'docs' / 'functions.csv')) if int(r['address'], 16) == addr)
tmp = src.with_name('_try_' + src.name)
try:
    for alt in [old] + alts:
        t = text.replace(old, alt)
        tmp.write_bytes(t.replace('\n', '\r\n').encode())
        first = int(match.MARK.search(t).group(1), 16)
        code, fix = match.text_segment(match.compile_c(tmp))
        off = addr - first
        bad = sum(1 for k in range(size) if off + k not in fix and (off + k >= len(code) or code[off + k] != img[addr - 0x400000 + k]))
        print(f'{bad:4} differ | {alt[:110]!r}')
finally:
    tmp.unlink(missing_ok=True)
    tmp.with_suffix('.err').unlink(missing_ok=True)
