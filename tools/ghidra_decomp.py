"""Print Ghidra's decompilation of functions starting at an address.
Usage: tools/.venv-mcp/Scripts/python tools/ghidra_decomp.py <hex address> [number of functions]"""
import os, sys
import pyghidra

os.environ.setdefault('GHIDRA_INSTALL_DIR', os.path.join(os.path.dirname(__file__), 'ghidra_12.2_PUBLIC'))
pyghidra.start()
from ghidra.app.decompiler import DecompInterface

start, n = int(sys.argv[1], 16), int(sys.argv[2]) if len(sys.argv) > 2 else 1
with pyghidra.open_program('ghidra/fr3.exe', project_location='ghidra', project_name='fr3', analyze=False) as api:
    prog = api.getCurrentProgram()
    dec = DecompInterface()
    dec.openProgram(prog)
    it = prog.getFunctionManager().getFunctions(prog.getAddressFactory().getAddress(hex(start)), True)
    for _ in range(n):
        if not it.hasNext():
            break
        fn = it.next()
        print(f'// {fn.getName()} @ {fn.getEntryPoint()} ({fn.getBody().getNumAddresses()} bytes)')
        print(dec.decompileFunction(fn, 60, None).getDecompiledFunction().getC())
