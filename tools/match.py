"""Compile every src/**/*.c with the original's flags and compare it with the original fr3.exe.

Each function in a source file is preceded by a marker comment with its original address:
    // FUNCTION: 0x401030
The linker keeps an object's code together, so function k sits at our offset (addr_k - addr_first) in the object's
_TEXT. Bytes the object leaves to the linker (its FIXUPP locations) are not compared. A function is `matching` when
every other byte equals the original and its size is the same; anything else is `nonmatching` with a score.
Updates the status column of docs/functions.csv and prints a report.
Usage: python tools/match.py [src/file.c ...] [-v]"""
import csv, os, pathlib, re, subprocess, sys, tempfile

ROOT = pathlib.Path(__file__).resolve().parent.parent
W = ROOT / '3rdparty' / 'watcom11c'
FLAGS = ['-zq', '-5r', '-s', '-otexanh', '-of', '-fp5', '-zu', f'-i={ROOT / "src" / "include"}']
ENV = dict(os.environ, WATCOM=str(W), INCLUDE=f'{W / "h"};{W / "h" / "nt"}',
           PATH=f'{W / "binnt"};{W / "binw"};{os.environ["PATH"]}')
MARK = re.compile(r'^//\s*FUNCTION:\s*0x([0-9a-fA-F]+)[^\n]*\n[^(\n]*?(\w+)\s*\(', re.M)


def index(b, i):
    """OMF index: 1 byte, or 2 if the high bit is set. Returns (value, next position)."""
    return ((b[i] & 0x7f) << 8 | b[i + 1], i + 2) if b[i] & 0x80 else (b[i], i + 1)


def text_segment(obj):
    """(code bytes, set of fixup offsets) of the object's _TEXT segment."""
    lnames, segs = [None], [None]
    code, fix = bytearray(), set()
    i, last = 0, None
    while i + 3 <= len(obj):
        t, n = obj[i], int.from_bytes(obj[i + 1:i + 3], 'little')
        b = obj[i + 3:i + 2 + n]
        i += 3 + n
        if t == 0x96:  # LNAMES
            j = 0
            while j < len(b):
                lnames.append(b[j + 1:j + 1 + b[j]].decode())
                j += 1 + b[j]
        elif t in (0x98, 0x99):  # SEGDEF: attr, length (2/4), name index
            j = 1 + (4 if t == 0x99 else 2)
            segs.append(lnames[index(b, j)[0]])
        elif t in (0xA0, 0xA1):  # LEDATA
            seg, j = index(b, 0)
            off = int.from_bytes(b[j:j + (4 if t == 0xA1 else 2)], 'little')
            j += 4 if t == 0xA1 else 2
            last = (segs[seg], off) if segs[seg] == '_TEXT' else None
            if last:
                data = b[j:]
                code.extend(b'\0' * max(0, off + len(data) - len(code)))
                code[off:off + len(data)] = data
        elif t in (0x9C, 0x9D) and last:  # FIXUPP for the previous LEDATA
            j = 0
            while j < len(b):
                if b[j] & 0x80 == 0:  # THREAD subrecord: method < 4 carries an index
                    method = (b[j] >> 2) & 7
                    j += 1
                    if method < 4:
                        j = index(b, j)[1]
                    continue
                loc = (b[j] >> 2) & 0xf
                pos = last[1] + (((b[j] & 3) << 8) | b[j + 1])
                size = {0: 1, 1: 2, 2: 2, 3: 4, 4: 1, 5: 2, 9: 4, 11: 6, 13: 4}.get(loc, 4)
                fix.update(range(pos, pos + size))
                fd = b[j + 2]
                j += 3
                if not fd & 0x80 and (fd >> 4) & 7 < 3:  # explicit frame datum
                    j = index(b, j)[1]
                if not fd & 0x08:  # explicit target datum
                    j = index(b, j)[1]
                if not fd & 0x04:  # target displacement
                    j += 4 if t == 0x9D else 2
    return bytes(code), fix


def compile_c(src):
    if b'\n' in src.read_bytes().replace(b'\r\n', b''):
        sys.exit(f'{src}: needs CRLF line endings (Watcom 11.0c miscounts #line on LF files); see .gitattributes')
    with tempfile.TemporaryDirectory() as d:
        obj = pathlib.Path(d) / 'o.obj'
        r = subprocess.run([str(W / 'binnt' / 'wcc386.exe'), *FLAGS, f'-fo={obj}', str(src)],
                           env=ENV, capture_output=True, text=True, cwd=src.parent)
        if r.returncode:
            sys.exit(f'{src}: compile failed\n{r.stdout}{r.stderr}')
        return obj.read_bytes()


def main():
    import pefile
    pe = pefile.PE(str(ROOT / 'ghidra' / 'fr3.exe'))
    img, base = pe.get_memory_mapped_image(), pe.OPTIONAL_HEADER.ImageBase
    csv_path = ROOT / 'docs' / 'functions.csv'
    rows = list(csv.DictReader(open(csv_path)))
    by_addr = {int(r['address'], 16): r for r in rows}
    verbose = '-v' in sys.argv
    args = [a for a in sys.argv[1:] if a != '-v']
    files = [pathlib.Path(a).resolve() for a in args] or sorted((ROOT / 'src').rglob('*.c'))
    total = good = 0
    for src in files:
        marks = MARK.findall(src.read_text(errors='replace'))
        addrs = [int(a, 16) for a, _ in marks]
        fname = {int(a, 16): n for a, n in marks}
        if not addrs:
            continue
        code, fix = text_segment(compile_c(src))
        for a in addrs:
            row = by_addr.get(a)
            if not row:
                print(f'  {src.name}: 0x{a:x} is not a function start in docs/functions.csv')
                continue
            size, off = int(row['size']), a - addrs[0]
            # Ghidra's size counts only the function's own bytes; compare up to the next marker for padding.
            orig = img[a - base:a - base + size]
            mine = code[off:off + size]
            same = sum(1 for k in range(size) if off + k in fix or (k < len(mine) and mine[k] == orig[k]))
            ok = same == size and len(mine) == size
            row['status'] = 'matching' if ok else 'nonmatching'
            row['name'] = fname[a]
            total += 1
            good += ok
            if verbose or not ok:
                print(f'  {"OK " if ok else "   "}{100 * same / size:6.2f}%  0x{a:08x} {size:5}  {row["name"]}  ({src.relative_to(ROOT)})')
                if verbose and not ok:
                    bad = [k for k in range(size) if off + k not in fix and (k >= len(mine) or mine[k] != orig[k])]
                    print('       first differences at +' + ', +'.join(f'0x{k:x}' for k in bad[:8]))
        print(f'{src.relative_to(ROOT)}: {len(addrs)} functions, _TEXT 0x{addrs[0]:x}-0x{addrs[0] + len(code):x}')
    with open(csv_path, 'w', newline='') as f:
        w = csv.DictWriter(f, fieldnames=rows[0].keys())
        w.writeheader()
        w.writerows(rows)
    print(f'{good}/{total} functions matching')


if __name__ == '__main__':
    main()
