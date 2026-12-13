"""Per-module check of how much of an OMF .lib/.obj's code appears in an exe. Each LEDATA record is matched whole,
its zero bytes (unrelocated fixups) as wildcards. A module the exe links scores ~100%; a partial score means a
different build of that module (or a record with an unlucky zero-free anchor).
Usage: python tools/omfmatch.py <exe> <lib_or_obj> [-v]"""
import re, sys

def modules(buf):
    """Yield (module name, [LEDATA data...]) for each module in a .lib or .obj."""
    page = int.from_bytes(buf[1:3], 'little') + 3 if buf[0] == 0xF0 else 1
    i = page if buf[0] == 0xF0 else 0
    name, data = None, []
    while i + 3 <= len(buf):
        t, n = buf[i], int.from_bytes(buf[i + 1:i + 3], 'little')
        body = buf[i + 3:i + 2 + n]
        i += 3 + n
        if t == 0x80:  # THEADR
            name, data = body[1:1 + body[0]].decode(errors='replace'), []
        elif t in (0xA0, 0xA1):  # LEDATA: seg index (1-2 bytes), offset (2/4), data
            j = (2 if body[0] & 0x80 else 1) + (4 if t == 0xA1 else 2)
            data.append(body[j:])
        elif t in (0x8A, 0x8B):  # MODEND
            yield name, data
            i = (i + page - 1) // page * page
        elif t == 0xF1:  # library end
            break

def found(exe, d):
    """d occurs in exe, its zero bytes (unrelocated fixups) matching anything; anchored on the longest zero-free run."""
    runs = [m for m in re.finditer(rb'[^\0]+', d)]
    a = max(runs, key=lambda m: len(m.group()))
    pat = re.compile(b''.join(b'.' if c == 0 else re.escape(bytes([c])) for c in d), re.S)
    i = exe.find(a.group())
    while i >= 0:
        if pat.fullmatch(exe, i - a.start(), i - a.start() + len(d)):
            return True
        i = exe.find(a.group(), i + 1)
    return False

if __name__ == '__main__':
    exe = open(sys.argv[1], 'rb').read()
    full = part = 0
    for name, data in modules(open(sys.argv[2], 'rb').read()):
        recs = [d for d in data if len(d) >= 16 and len(max(re.findall(rb'[^\0]+', d) or [b''], key=len)) >= 6]
        if len(recs) < 1 or sum(map(len, recs)) < 32:
            continue
        r = sum(found(exe, d) for d in recs) / len(recs)
        if r >= 0.9: full += 1
        elif r >= 0.3: part += 1
        if '-v' in sys.argv and r >= 0.3:
            print(f'  {r:6.1%} {len(recs):4} {name}')
    print(f'{sys.argv[2]}: {full} modules fully present, {part} partially')
