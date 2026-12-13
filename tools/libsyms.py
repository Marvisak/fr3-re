"""Find Watcom runtime-library modules in fr3.exe and name their functions (docs/library.csv).

For each module of the given .lib files, its _TEXT code (fixup bytes as wildcards) is searched in the exe; when it
occurs exactly once, every public symbol in that _TEXT gets its address. These functions are the runtime, not game
code: tools/ghidra_fixup.py names them and docs/functions.csv marks them `library`.
Usage: python tools/libsyms.py [lib ...]   (default: 11.0c clib3r.lib, math387r.lib, math3r.lib)"""
import csv, os, pathlib, re, sys
sys.path.insert(0, os.path.dirname(__file__))
import pefile
from match import index, text_segment

ROOT = pathlib.Path(__file__).resolve().parent.parent
L = ROOT / '3rdparty' / 'watcom11c' / 'lib386'


def module_slices(lib):
    """Raw bytes of each module (THEADR..MODEND) in an OMF library."""
    page = int.from_bytes(lib[1:3], 'little') + 3
    i = page
    while i + 3 <= len(lib) and lib[i] == 0x80:
        j = i
        while lib[j] not in (0x8A, 0x8B):
            j += 3 + int.from_bytes(lib[j + 1:j + 3], 'little')
        j += 3 + int.from_bytes(lib[j + 1:j + 3], 'little')
        yield lib[i:j]
        i = (j + page - 1) // page * page


def text_publics(obj):
    """{name: offset} of public symbols defined in the module's _TEXT segment."""
    lnames, segs, pubs = [None], [None], {}
    i = 0
    while i + 3 <= len(obj):
        t, n = obj[i], int.from_bytes(obj[i + 1:i + 3], 'little')
        b = obj[i + 3:i + 2 + n]
        i += 3 + n
        if t == 0x96:
            j = 0
            while j < len(b):
                lnames.append(b[j + 1:j + 1 + b[j]].decode())
                j += 1 + b[j]
        elif t in (0x98, 0x99):
            segs.append(lnames[index(b, 1 + (4 if t == 0x99 else 2))[0]])
        elif t in (0x90, 0x91, 0xB6, 0xB7):  # PUBDEF / LPUBDEF
            _, j = index(b, 0)
            seg, j = index(b, j)
            if seg == 0:
                j += 2
            while j < len(b):
                name = b[j + 1:j + 1 + b[j]].decode(errors='replace')
                j += 1 + b[j]
                off = int.from_bytes(b[j:j + (4 if t & 1 else 2)], 'little')
                j += 4 if t & 1 else 2
                _, j = index(b, j)
                if segs[seg] == '_TEXT':
                    pubs[name] = off
    return pubs


def find(exe, code, fix):
    """Unique position of code in exe, fixup bytes matching anything; None if absent or ambiguous."""
    pat = re.compile(b''.join(b'.' if k in fix else re.escape(code[k:k + 1]) for k in range(len(code))), re.S)
    hits = [m.start() for m in pat.finditer(exe)]
    return hits[0] if len(hits) == 1 else None


def main():
    pe = pefile.PE(str(ROOT / 'ghidra' / 'fr3.exe'))
    img, base = pe.get_memory_mapped_image(), pe.OPTIONAL_HEADER.ImageBase
    libs = sys.argv[1:] or [L / 'nt' / 'clib3r.lib', L / 'math387r.lib', L / 'math3r.lib']
    hits = []  # (address in exe, code length, module label, publics)
    for lib in libs:
        lib = pathlib.Path(lib)
        for mod in module_slices(lib.read_bytes()):
            name = mod[4:4 + mod[3]].decode(errors='replace')
            code, fix = text_segment(mod)
            if len(code) < 8 or len(fix) == len(code):
                continue
            at = find(img, code, fix)
            if at is None:
                continue
            hits.append((base + at, len(code), f'{lib.name}:{name}', text_publics(mod)))
    # The runtime is linked after the game as one block. Tiny modules (a few instructions) can also match a game
    # function by chance, so only matches at or after the first sizeable module count.
    start = min(a for a, n, _, _ in hits if n >= 64)
    out, found_mods = {}, 0
    for a, n, label, pubs in hits:
        if a < start:
            continue
        found_mods += 1
        for sym, off in pubs.items():
            out.setdefault(a + off, {})[sym] = (label, f'0x{a:08x}', f'0x{a + n:08x}')
    with open(ROOT / 'docs' / 'library.csv', 'w', newline='') as f:
        w = csv.writer(f)
        w.writerow(['address', 'name', 'module', 'module_start', 'module_end'])
        for a in sorted(out):
            for sym, rest in out[a].items():  # every public at this address: aliases such as malloc_/_nmalloc_
                w.writerow([f'0x{a:08x}', sym, *rest])
    print(found_mods, 'modules located,', len(out), 'library symbols -> docs/library.csv')


if __name__ == '__main__':
    main()
