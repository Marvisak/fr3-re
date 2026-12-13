"""Read the .mdebug (ECOFF symbolic) section of a MIPS ELF, such as FR2's PS2 build SLUS_207.88.
GCC keeps stabs inside it, so besides file and function names there are local variables and type definitions.
Usage: python tools/mdebug.py <elf> files            source files with their functions (address, name)
       python tools/mdebug.py <elf> stabs <file substr>  every symbol/stab string of matching source files
       python tools/mdebug.py <elf> dump <out dir>       one readable file per source file: types, globals,
                                                         functions with parameters and locals (git-ignored ref/)"""
import struct, sys
from elftools.elf.elffile import ELFFile

HDRR = ('magic vstamp ilineMax cbLine cbLineOffset idnMax cbDnOffset ipdMax cbPdOffset isymMax cbSymOffset ioptMax '
        'cbOptOffset iauxMax cbAuxOffset issMax cbSsOffset issExtMax cbSsExtOffset ifdMax cbFdOffset crfd cbRfdOffset '
        'iextMax cbExtOffset').split()
ST = {0: 'nil', 1: 'global', 2: 'static', 3: 'param', 4: 'local', 5: 'label', 6: 'proc', 7: 'block', 8: 'end',
      9: 'member', 10: 'typedef', 11: 'file', 14: 'staticproc', 15: 'constant'}


class Mdebug:
    def __init__(self, path):
        self.data = open(path, 'rb').read()
        elf = ELFFile(open(path, 'rb'))
        sec = elf.get_section_by_name('.mdebug')
        off = sec['sh_offset']
        vals = struct.unpack_from('<hh' + 'i' * 23, self.data, off)
        self.h = dict(zip(HDRR, vals))
        self.fds = [self.fdr(i) for i in range(self.h['ifdMax'])]

    def string(self, o):
        return self.data[o:self.data.index(b'\0', o)].decode('latin1')

    def fdr(self, i):
        # FDR (72 bytes): adr, rss, issBase, cbSs, isymBase, csym, ilineBase, cline, ioptBase, copt, ipdFirst(short),
        # cpd(short), iauxBase, caux, rfdBase, crfd, bits, cbLineOffset, cbLine
        o = self.h['cbFdOffset'] + i * 72
        f = struct.unpack_from('<IiiiiiiiiiHHiiiiIii', self.data, o)
        names = 'adr rss issBase cbSs isymBase csym ilineBase cline ioptBase copt ipdFirst cpd iauxBase caux rfdBase crfd bits cbLineOffset cbLine'.split()
        d = dict(zip(names, f))
        d['name'] = self.string(self.h['cbSsOffset'] + d['issBase'] + d['rss']) if d['rss'] >= 0 else '?'
        return d

    def syms(self, fd):
        """Local symbols of a file: (name, value, st, sc, index)."""
        for k in range(fd['csym']):
            o = self.h['cbSymOffset'] + (fd['isymBase'] + k) * 12
            iss, value, bits = struct.unpack_from('<iiI', self.data, o)
            st, sc, index = bits & 0x3f, (bits >> 6) & 0x1f, bits >> 12
            name = self.string(self.h['cbSsOffset'] + fd['issBase'] + iss) if iss >= 0 else ''
            yield name, value, st, sc, index


def main():
    md = Mdebug(sys.argv[1])
    cmd = sys.argv[2] if len(sys.argv) > 2 else 'files'
    if cmd == 'files':
        for fd in md.fds:
            procs = [(v, n) for n, v, st, sc, i in md.syms(fd) if st in (6, 14)]
            print(f'{fd["name"]}  ({len(procs)} functions, {fd["csym"]} symbols)')
            for v, n in procs:
                print(f'    0x{v:08x} {n}')
    elif cmd == 'dump':
        import pathlib, re
        out = pathlib.Path(sys.argv[3])
        out.mkdir(parents=True, exist_ok=True)
        seen_types = set()
        index = []
        for k, fd in enumerate(md.fds):
            lines, funcs = [], []
            for n, v, st, sc, i in md.syms(fd):
                if not n or n.startswith(('$L', '$LM', '$LB', '$LE')) or st == 5 and ':' not in n:
                    continue
                if st in (6, 14):
                    funcs.append(n)
                    lines.append(f'\nFUNCTION 0x{v:08x} {n}')
                elif ':' in n:
                    name, desc = n.split(':', 1)
                    kind = desc[:1]
                    if kind in 'tT':  # type definition: only the first time across all files
                        if n in seen_types:
                            continue
                        seen_types.add(n)
                        lines.append(f'TYPE {n}')
                    elif kind in 'pPrv':
                        lines.append(f'    param {n}')
                    elif kind in 'FfGSV':
                        lines.append(f'  {"global" if kind == "G" else "static" if kind in "SV" else "func"} {n}')
                    elif desc[:1].isdigit() or kind in '(':
                        lines.append(f'    local {n} (frame {v})')
                    else:
                        lines.append(f'    {n}')
            safe = re.sub(r'[^\w.-]+', '_', fd['name']).strip('_')
            fn = out / f'{k:03d}_{safe}.txt'
            fn.write_text(f'// {fd["name"]}\n' + '\n'.join(lines) + '\n')
            index.append(f'{k:03d} {fd["name"]}: ' + ', '.join(funcs))
        (out / 'INDEX.txt').write_text('\n'.join(index) + '\n')
        print(len(index), 'files written to', out)
    elif cmd == 'stabs':
        for fd in md.fds:
            if sys.argv[3] in fd['name']:
                print('==', fd['name'])
                for n, v, st, sc, i in md.syms(fd):
                    print(f'  {ST.get(st, st):10} 0x{v:08x} {n}')


if __name__ == '__main__':
    main()
