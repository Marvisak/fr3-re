# FR3-RE

A byte-exact decompilation of *Ford Racing 3* (Razorworks / Empire Interactive, 2004) for PC. The goal: this source,
built with the original Watcom C/C++ 11.0c toolchain, produces a `fr3.exe` identical to the original.

Target: `fr3.exe` from the Czech retail DVD, built Dec 20 2004 (md5 `71bfa8232193fa00e275925f6c32566d`).
See [docs/versions.md](docs/versions.md) for every known build, their differences and DRM.

## Progress

| Binary | Functions | Matching | State |
| --- | --- | --- | --- |
| `fr3.exe` | see [docs/functions.csv](docs/functions.csv) | 0 | Analysed in Ghidra; toolchain not set up yet. |

`docs/functions.csv` lists every function Ghidra found with a `status` column (`todo` / `matching` / `nonmatching`).
`python tools/progress.py` prints the totals.

## Layout

- `docs/` versions, function list, the original source file list (from `__FILE__` strings).
- `tools/` `peinfo.py` (PE / compiler / DRM fingerprint), `ghidra_baseline.py` (headless analysis + function list),
  `progress.py`. Ghidra 12.2, GhidraMCP and the Python venv live here too but are not committed.
- `Versions/` your own game files. Never committed.

## Setup

1. Ghidra 12.2 into `tools/ghidra_12.2_PUBLIC` (JDK 25+), GhidraMCP 2.0 extension into its `Ghidra/Extensions`.
2. `python -m venv tools/.venv-mcp`, install the GhidraMCP wheel and PyGhidra from `Ghidra/Features/PyGhidra/pypkg/dist`.
3. Copy the target exe to `ghidra/fr3.exe`, run `tools/ghidra_baseline.py`. `.mcp.json` then serves it to Claude Code
   headlessly.
