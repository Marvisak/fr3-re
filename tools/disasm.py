"""Disassemble original functions, call targets labelled with names from docs/functions.csv.
Usage: python tools/disasm.py <hex address> [number of functions]"""
import csv, pathlib, sys
import capstone, pefile

ROOT = pathlib.Path(__file__).resolve().parent.parent
pe = pefile.PE(str(ROOT / 'ghidra' / 'fr3.exe'))
img, base = pe.get_memory_mapped_image(), pe.OPTIONAL_HEADER.ImageBase
rows = list(csv.DictReader(open(ROOT / 'docs' / 'functions.csv')))
names = {int(r['address'], 16): r['name'] for r in rows}
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)

start, n = int(sys.argv[1], 16), int(sys.argv[2]) if len(sys.argv) > 2 else 1
todo = [r for r in rows if int(r['address'], 16) >= start][:n]
for r in todo:
    a, size = int(r['address'], 16), int(r['size'])
    print(f'\n{r["name"]} @ 0x{a:x} ({size} bytes, {r["status"]})')
    for i in md.disasm(img[a - base:a - base + size], a):
        op = i.op_str
        if i.mnemonic in ('call', 'jmp') and op.startswith('0x') and int(op, 16) in names:
            op += f'  <{names[int(op, 16)]}>'
        print(f'  {i.address:06x}  {i.bytes.hex():18} {i.mnemonic:6} {op}')
