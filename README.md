# FR3-RE

A byte-exact decompilation of *Ford Racing 3* (Razorworks / Empire Interactive, 2004) for PC. The goal: this source,
built with the original Watcom C/C++ 11.0c toolchain, produces a `fr3.exe` identical to the original.

Target: `fr3.exe` from the Czech retail DVD, built Dec 20 2004 (md5 `71bfa8232193fa00e275925f6c32566d`).
See [docs/versions.md](docs/versions.md) for every known build, their differences and DRM.

## Progress

<img src="docs/progress/fr3.svg" width="50%">

| Binary | Functions | Matching | State |
| --- | --- | --- | --- |
| `fr3.exe` | 4875 (~953 KB, incl. Watcom CRT) | 1 | Toolchain confirmed: Watcom 11.0c, register convention, `-s -ot`. First function matches. |

`docs/functions.csv` lists every function with a `status` column (`todo` / `matching` / `nonmatching` / `library`).
Matching means identical code bytes, every relocation (call, global, string) pointing at the original's target, and
the file's initialised data identical; `docs/symbols.csv` holds every symbol address learned so far.
`python tools/progress.py` prints the totals and redraws the card; a pre-commit hook (`.githooks`, enable once with `git config core.hooksPath .githooks`) redraws it on every commit.

## Layout

- `src/` the decompiled source, in the original's tree (`modules5/...` engine, `fr3/source/...` game).
- `docs/` [versions](docs/versions.md), [toolchain and flags](docs/toolchain.md), function list, the original source
  file list (from `__FILE__` strings).
- `tools/` `peinfo.py` (PE / compiler / DRM fingerprint), `omfmatch.py` (which library modules an exe links),
  `flagsearch.py` (rank compiler flags for a function), `ghidra_watcom.py` (Watcom compiler spec for Ghidra),
  `ghidra_baseline.py`, `ghidra_xref.py`, `bin2iso.py`, `progress.py`. Ghidra, GhidraMCP and the venv live here
  too but are not committed.
- `3rdparty/watcom11c` the compiler, fetched by `tools/get_watcom.sh`. Not committed.
- `Versions/` your own game files. Never committed.

## Setup

1. `sh tools/get_watcom.sh` for Watcom C/C++ 11.0c.
2. Ghidra 12.2 into `tools/ghidra_12.2_PUBLIC` (JDK 25+), GhidraMCP 2.0 extension into its `Ghidra/Extensions`.
3. `python -m venv tools/.venv-mcp`, install the GhidraMCP wheel and PyGhidra from `Ghidra/Features/PyGhidra/pypkg/dist`.
4. `python tools/ghidra_watcom.py`, then copy the target exe to `ghidra/fr3.exe`, run `tools/ghidra_baseline.py` and `tools/ghidra_fixup.py`. `.mcp.json` then serves it to Claude Code
   headlessly.
