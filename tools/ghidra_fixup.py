"""Post-analysis fixes for the Watcom-compiled exe in the ghidra/ project:
1. Imports: Ghidra's PE loader skips this exe's import table (Watcom writes VirtualSize 0 and no IAT directory), so the
   IAT slots get external references here, and `jmp dword ptr [IAT]` stubs become thunks of their import.
2. Win32 API signatures (stdcall) come from Ghidra's Windows type archive.
3. Known engine helpers get names and prototypes (variadic ones must be __cdecl).
Usage: tools/.venv-mcp/Scripts/python tools/ghidra_fixup.py"""
import os
import pefile, pyghidra

os.environ.setdefault('GHIDRA_INSTALL_DIR', os.path.join(os.path.dirname(__file__), 'ghidra_12.2_PUBLIC'))
pyghidra.start()
from ghidra.app.cmd.function import ApplyFunctionDataTypesCmd
from ghidra.app.util.cparser.C import CParserUtils
from ghidra.program.model.data import FileDataTypeManager
from ghidra.program.model.data import PointerDataType
from ghidra.program.model.symbol import RefType, SourceType
from ghidra.app.services import DataTypeManagerService
from jpype import JObject
from ghidra.util.task import TaskMonitor
from java.io import File
from java.util import List as JList

KNOWN = {  # address: C prototype
    0x40a580: 'void ErrorSetLocation(char *file, int line, int flags);',
    0x40a640: 'void __cdecl ErrorPrintf(char *fmt, ...);',
    0x401030: 'void AsyncAddUpdate(void *fn, void *data);',
}

with pyghidra.open_program('ghidra/fr3.exe', project_location='ghidra', project_name='fr3', analyze=False) as api:
    prog = api.getCurrentProgram()
    fm, listing, refs = prog.getFunctionManager(), prog.getListing(), prog.getReferenceManager()
    space = prog.getAddressFactory().getDefaultAddressSpace()
    tx = prog.startTransaction('fr3 fixup')
    try:
        pe = pefile.PE('ghidra/fr3.exe')
        ext_at = {}
        for e in pe.DIRECTORY_ENTRY_IMPORT:
            for imp in e.imports:
                name = imp.name.decode() if imp.name else f'Ordinal_{imp.ordinal}'
                slot = space.getAddress(imp.address)
                loc = prog.getExternalManager().addExtFunction(e.dll.decode().upper(), name, None, SourceType.IMPORTED)
                listing.clearCodeUnits(slot, slot.add(3), False)
                listing.createData(slot, PointerDataType())
                refs.addExternalReference(slot, e.dll.decode().upper(), name, None, SourceType.IMPORTED, 0, RefType.DATA)
                prog.getSymbolTable().createLabel(slot, '__imp_' + name, SourceType.IMPORTED)
                ext_at[imp.address] = loc.getFunction()
        thunks = 0
        for fn in fm.getFunctions(True):
            ins = listing.getInstructionAt(fn.getEntryPoint())
            if ins is None or ins.getMnemonicString() != 'JMP' or fn.getBody().getNumAddresses() != 6:
                continue
            for r in refs.getReferencesFrom(ins.getAddress()):
                efn = ext_at.get(r.getToAddress().getOffset())
                if efn:
                    fn.setThunkedFunction(efn)
                    thunks += 1
        print(thunks, 'import thunks linked')

        archive = File(os.environ['GHIDRA_INSTALL_DIR'] + '/Ghidra/Features/Base/data/typeinfo/win32/windows_vs12_32.gdt')
        dtm = FileDataTypeManager.openFileArchive(archive, False)
        ApplyFunctionDataTypesCmd(JList.of(dtm), None, SourceType.ANALYSIS, True, True).applyTo(prog, TaskMonitor.DUMMY)
        dtm.close()

        for addr, proto in KNOWN.items():
            fn = fm.getFunctionAt(space.getAddress(addr))
            sig = CParserUtils.parseSignature(JObject(None, DataTypeManagerService), prog, proto)
            from ghidra.app.cmd.function import ApplyFunctionSignatureCmd
            ApplyFunctionSignatureCmd(fn.getEntryPoint(), sig, SourceType.USER_DEFINED).applyTo(prog)
            fn.setName(sig.getName(), SourceType.USER_DEFINED)
        print(len(KNOWN), 'helpers named')
    finally:
        prog.endTransaction(tx, True)
