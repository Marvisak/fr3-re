"""Import + auto-analyse a binary into ghidra/ (gitignored) and write a function list CSV.
Usage: tools/.venv-mcp/Scripts/python tools/ghidra_baseline.py <exe> <out.csv>"""
import csv, os, sys
import pyghidra

os.environ.setdefault('GHIDRA_INSTALL_DIR', os.path.join(os.path.dirname(__file__), 'ghidra_12.2_PUBLIC'))
pyghidra.start()
with pyghidra.open_program(sys.argv[1], project_location='ghidra', project_name='fr3', analyze=True,
                          language='x86:LE:32:default', compiler='watcom') as api:
    fm = api.getCurrentProgram().getFunctionManager()
    with open(sys.argv[2], 'w', newline='') as f:
        w = csv.writer(f)
        w.writerow(['address', 'size', 'name', 'status'])
        for fn in fm.getFunctions(True):
            w.writerow([f'0x{fn.getEntryPoint().getOffset():08x}', fn.getBody().getNumAddresses(), fn.getName(), 'todo'])
    print(fm.getFunctionCount(), 'functions')
