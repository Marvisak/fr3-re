"""Insert `// FUNCTION: 0x...` markers before function definitions (K&R or ANSI) and convert the file to CRLF.
Usage: python tools/addmarkers.py <src/file.c> name=0xaddr [name=0xaddr ...]"""
import pathlib, re, sys

p = pathlib.Path(sys.argv[1])
s = p.read_bytes().decode('latin1').replace('\r\n', '\n')
for arg in sys.argv[2:]:
    name, addr = arg.split('=')
    # A definition: a line starting at column 0 that contains `name(` and doesn't end with `;` (prototype).
    m = None
    for c in re.finditer(r'^[^\s#/][^\n]*\b' + re.escape(name) + r'\s*\([^\n;]*$', s, re.M):
        line_start = c.start()
        # the return type may sit on the previous line (`local int\nhuft_build(...)` style)
        prev = s.rfind('\n', 0, line_start - 1) + 1
        prev_line = s[prev:line_start].strip()
        if prev_line and not prev_line.endswith((';', '}', '*/')) and not prev_line.startswith(('#', '//')):
            line_start = prev
        m = line_start
        break
    if m is None:
        sys.exit(f'{p}: definition of {name} not found')
    if f'// FUNCTION: {addr}' not in s:
        s = s[:m] + f'// FUNCTION: {addr}\n' + s[m:]
p.write_bytes(s.replace('\n', '\r\n').encode('latin1'))
print(p, 'markers:', len(re.findall(r'^// FUNCTION:', s, re.M)))
