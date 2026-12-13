"""Decompile every function that references a string (substring match) in the ghidra/ project.
Usage: tools/.venv-mcp/Scripts/python tools/ghidra_xref.py "<text>" [max_funcs]"""
import os, sys
import pyghidra

os.environ.setdefault('GHIDRA_INSTALL_DIR', os.path.join(os.path.dirname(__file__), 'ghidra_12.2_PUBLIC'))
pyghidra.start()
from ghidra.app.decompiler import DecompInterface
from ghidra.program.util import DefinedStringIterator

needle, limit = sys.argv[1], int(sys.argv[2]) if len(sys.argv) > 2 else 5
with pyghidra.open_program('ghidra/fr3.exe', project_location='ghidra', project_name='fr3', analyze=False) as api:
    prog = api.getCurrentProgram()
    dec = DecompInterface(); dec.openProgram(prog)
    seen = []
    for s in DefinedStringIterator.forProgram(prog):
        if needle not in str(s.getValue()):
            continue
        for ref in prog.getReferenceManager().getReferencesTo(s.getAddress()):
            fn = prog.getFunctionManager().getFunctionContaining(ref.getFromAddress())
            if fn and fn not in seen and len(seen) < limit:
                seen.append(fn)
                print(f'// {fn.getName()} @ {fn.getEntryPoint()} refs "{s.getValue()}"')
                print(dec.decompileFunction(fn, 60, None).getDecompiledFunction().getC())
