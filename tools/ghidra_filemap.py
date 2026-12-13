"""Map code to original source files: every function that references a `__FILE__` string ("\\modules5\\..." or
"\\fr3\\source\\...") belongs to that file. Writes docs/file-map.csv (function address, size, file or empty).
Usage: tools/.venv-mcp/Scripts/python tools/ghidra_filemap.py"""
import csv, os, re
import pyghidra

os.environ.setdefault('GHIDRA_INSTALL_DIR', os.path.join(os.path.dirname(__file__), 'ghidra_12.2_PUBLIC'))
pyghidra.start()
from ghidra.program.util import DefinedStringIterator

PATH = re.compile(r'^[A-Za-z]?:?(\\[\w.]+)+\.(c|h)$')
with pyghidra.open_program('ghidra/fr3.exe', project_location='ghidra', project_name='fr3', analyze=False) as api:
    prog = api.getCurrentProgram()
    fm, rm = prog.getFunctionManager(), prog.getReferenceManager()
    owner = {}
    for s in DefinedStringIterator.forProgram(prog):
        v = str(s.getValue())
        if not PATH.match(v):
            continue
        v = v[v.index('\\'):].lower()
        for ref in rm.getReferencesTo(s.getAddress()):
            fn = fm.getFunctionContaining(ref.getFromAddress())
            if fn:
                owner.setdefault(fn.getEntryPoint().getOffset(), set()).add(v)
    with open('docs/file-map.csv', 'w', newline='') as f:
        w = csv.writer(f)
        w.writerow(['address', 'size', 'file'])
        for fn in fm.getFunctions(True):
            a = fn.getEntryPoint().getOffset()
            w.writerow([f'0x{a:08x}', fn.getBody().getNumAddresses(), ';'.join(sorted(owner.get(a, ())))])
    print(len(owner), 'functions tied to a source file')
