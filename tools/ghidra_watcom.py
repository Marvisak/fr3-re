"""Install a "Watcom" compiler spec into tools/ghidra_12.2_PUBLIC (idempotent).
Copies Ghidra's x86win.cspec, replaces its default prototype with Watcom's register convention (__watcall) and keeps
__cdecl/__stdcall/__fastcall/__thiscall for variadic and Win32 API functions.
__watcall: args EAX, EDX, EBX, ECX then stack; callee pops stack args; returns EAX / EDX:EAX / ST0 (x87);
callee preserves every register except EAX."""
import pathlib, re

LANG = pathlib.Path(__file__).parent / 'ghidra_12.2_PUBLIC/Ghidra/Processors/x86/data/languages'

WATCALL = '''  <default_proto>
    <prototype name="__watcall" extrapop="unknown" stackshift="4">
      <input>
        <pentry minsize="1" maxsize="4"><register name="EAX"/></pentry>
        <pentry minsize="1" maxsize="4"><register name="EDX"/></pentry>
        <pentry minsize="1" maxsize="4"><register name="EBX"/></pentry>
        <pentry minsize="1" maxsize="4"><register name="ECX"/></pentry>
        <pentry minsize="1" maxsize="500" align="4"><addr offset="4" space="stack"/></pentry>
      </input>
      <output killedbycall="true">
        <pentry minsize="4" maxsize="10" metatype="float" extension="float"><register name="ST0"/></pentry>
        <pentry minsize="1" maxsize="4"><register name="EAX"/></pentry>
        <pentry minsize="5" maxsize="8"><addr space="join" piece1="EDX" piece2="EAX"/></pentry>
      </output>
      <unaffected>
        <varnode space="ram" offset="0" size="4"/>
        <register name="ESP"/><register name="EBP"/><register name="ESI"/><register name="EDI"/>
        <register name="EBX"/><register name="ECX"/><register name="EDX"/>
        <register name="DF"/><register name="FS_OFFSET"/>
      </unaffected>
      <killedbycall><register name="ST0"/><register name="ST1"/></killedbycall>
    </prototype>
  </default_proto>
'''

win = (LANG / 'x86win.cspec').read_text()
m = re.search(r'  <default_proto>\s*(<prototype name="__stdcall".*?</prototype>)\s*</default_proto>\n', win, re.S)
spec = win[:m.start()] + WATCALL + '  ' + m.group(1) + '\n' + win[m.end():]
# The Windows spec tells the analyser to try fastcall/thiscall/stdcall on every function; Watcom code is __watcall.
spec = re.sub(r'\s*<resolveprototype.*?</resolveprototype>', '', spec, flags=re.S)
spec = re.sub(r'\s*<eval_current_prototype[^>]*/>', '', spec)
(LANG / 'x86watcom.cspec').write_text(spec)

ldefs = (LANG / 'x86.ldefs').read_text()
if 'x86watcom.cspec' not in ldefs:
    anchor = '<compiler name="Visual Studio" spec="x86win.cspec" id="windows"/>'
    i = ldefs.index(anchor, ldefs.index('id="x86:LE:32:default"')) + len(anchor)
    ldefs = ldefs[:i] + '\n    <compiler name="Watcom" spec="x86watcom.cspec" id="watcom"/>' + ldefs[i:]
    (LANG / 'x86.ldefs').write_text(ldefs)
print('Watcom cspec installed')
