"""Import + auto-analyse the target into the ghidra/ project (gitignored) with the Watcom compiler spec.
Run tools/ghidra_fixup.py afterwards: it fixes imports and writes docs/functions.csv.
Usage: tools/.venv-mcp/Scripts/python tools/ghidra_baseline.py <exe>"""
import os, sys
import pyghidra

os.environ.setdefault('GHIDRA_INSTALL_DIR', os.path.join(os.path.dirname(__file__), 'ghidra_12.2_PUBLIC'))
pyghidra.start()
with pyghidra.open_program(sys.argv[1], project_location='ghidra', project_name='fr3', analyze=True,
                          language='x86:LE:32:default', compiler='watcom') as api:
    print(api.getCurrentProgram().getFunctionManager().getFunctionCount(), 'functions')
