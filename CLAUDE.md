# FR3-RE: notes for agents

Byte-exact decompilation of Ford Racing 3 (`fr3.exe`, Czech retail build of Dec 20 2004, md5 `71bfa823...`).
**The goal is 100% identical bytes. "Close" is not done.** A function is finished only when `tools/match.py` says OK.

## Hard rules

- Never commit game files (`Versions/`, `ghidra/`, `3rdparty/`) or run StarForce-protected exes (RU `FR3.EXE`).
- Sources in `src/` must have **CRLF** line endings (`.gitattributes` enforces it; `match.py` refuses LF).
  Watcom 11.0c miscounts `#line` on LF files, which changes `__LINE__` values baked into the code.
- Ghidra-side scripts run with `tools/.venv-mcp/Scripts/python`; plain tools with system `python`.
- Commit with the attribution line from the session instructions. The pre-commit hook redraws the progress card.

## Workflow for a function / file

1. Pick an object from `docs/file-map.md` (code is split into object files by zero padding; see below).
2. `python tools/disasm.py <addr> [n]` for the original, `tools/.venv-mcp/Scripts/python tools/ghidra_decomp.py <addr> [n]`
   for Ghidra's C (good for structure; Watcom register params sometimes show as `unaff_EDX`).
3. Write `src/<original path>.c` (or `src/unnamed/u<addr>.c` when the file name is unknown). Put
   `// FUNCTION: 0x<addr>` on the line right before each function definition, **all functions of the object in
   original order** (the tool lays our `_TEXT` over the original starting at the first marker).
4. `python tools/match.py <file> -v` → statuses into `docs/functions.csv`.
5. `python tools/objdis.py <file> <addr>` shows original vs ours side by side (`!` marks differing lines).
6. `python tools/trysrc.py <file> <addr> "<snippet>" "<alt1>" "<alt2>" ...` compiles each source variant and prints how
   many bytes differ. Use it instead of editing by hand repeatedly.
7. Still stuck? Write what was ruled out in `docs/nonmatching.md`, leave the function `nonmatching`, move on.
8. `python tools/progress.py`, commit.

## Toolchain facts (see docs/toolchain.md)

- Watcom C/C++ 11.0c (`3rdparty/watcom11c`, from `tools/get_watcom.sh`). Plain C. Flags in `tools/match.py`:
  `-5r -s -otexan -of` (register convention, no stack checks, optimise for time, traceable stack frames as needed).
  `-of` was found on memalloc.c's log functions: only functions with stack locals get `push ebp; mov ebp,esp`.
  `-5r`/`-6r` and the float flags (`-fpi`, `-fpi87`, `-fp3/5/6`) give identical code so far. Open Watcom 1.0 gives the same code as 11.0c for everything tested.
- Runtime library: 11.0c `clib3r.lib` + `math387r.lib`, linked as one block at `0x532c00`-`0x53f7f0`
  (`docs/library.csv`, status `library`, not counted in progress).
- `__FILE__` strings are `\modules5\...` / `\fr3\source\...`. Use `#line N "\modules5\x\y.c"` before an error
  macro when the file's real line layout isn't reconstructed yet.
- Engine error macro: `ErrorSetLocation(__FILE__, __LINE__, 0)` (0x40a580) then variadic `ErrorPrintf(fmt, ...)`
  (0x40a640, cdecl). Log: `LogPrintf(file, fmt, ...)` (0x40a860, cdecl), `LogReset(path)` (0x40a7d0).
  `StrCopyN(dst, size, src)` = 0x401b20 (game code, not the CRT).
- Object boundaries: the compiler pads between functions with no-ops (`8d 40 00`, `8d 80 00000000`, `8b c0`, `90`);
  the **linker pads between objects with zeros**. `tools/filemap_ranges.py` uses this. A function ending exactly on a
  16-byte boundary hides the boundary.
- Ghidra: the PE loader skips this exe's imports (Watcom writes VirtualSize 0, no IAT dir) and misses functions only
  reached via pointers. Always run `tools/ghidra_fixup.py` after `tools/ghidra_baseline.py`.

## Matching lessons (Watcom 11.0c) — add to this list

Worked:
- **Block placement follows the written condition.** `if (align <= 16) align = 16;` puts the assignment in line;
  the original had it after the `ret`, which `if (!(align > 16))` (or `if (a > 16) {} else ...`) reproduces.
- **Statement structure decides registers.** One expression `p = (char *)(((unsigned)mem + 0x80 + (align - 1)) &
  -align)` swapped ebx/ecx; two statements `p = mem + 0x80; p = (char *)(((unsigned)p + (align - 1)) & -align);`
  matched. Try splitting/merging statements and adding temporaries.
- **`(T *)((unsigned)p - sizeof(T))` vs `(T *)((char *)p - sizeof(T))`:** the integer form keeps an explicit
  `sub eax, 0x80` before the access; the char-pointer form folds it into a displacement (`[eax-0x7c]`).
- `-oi` is off: `memset` is called, not inlined.
- Empty stubs (`void f(void) {}` → `ret`, `return -1` → `mov eax,-1; ret`) are common PC placeholders; they match
  trivially and lots of them exist.

- **Return written first stays in line.** `if (bad1 || bad2 ...) return 0; return 1;` matched a validator where
  `if (ok && ok ...) return 1; return 0;` and `return a && b ...;` put the branches the other way round.
- An unexpected `push ebp; mov ebp,esp` + `[ebp-x]` temps means `-of` (now default), not a different source.
- Bitfield structs (`unsigned int f : n`) compile to the `shl 16; shr 20` / `or byte; and dl,9` sequences seen in
  memalloc.c; a 4-byte bitfield struct passed and returned by value travels in EAX.
- unsigned -> float goes through a 64-bit `fild` with a zero high dword; `x / 1024.0f` becomes `fmul dword [1/1024]`.

Did not help (for the open cases in docs/nonmatching.md):
- Declaration order, variable names, `register`, `-d1`, `-or`, CPU flags, NULL spelling: none changed the order in
  which two registers are zeroed in `AsyncRemoveUpdate`.
- Register-choice differences inside loops (memalloc.c `MemAddAlloc`) resisted every loop shape and `-o` letter so
  far. Park them early; there are thousands of functions with structure still to get right.
