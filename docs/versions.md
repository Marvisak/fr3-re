# Ford Racing 3 versions

Developer: Razorworks (engine "modules5", shared with *Total Immersion Racing*). Publisher: Empire Interactive, 2004.
Every `fr3.exe` is **plain C** built with **Watcom C/C++ 11.0c** (runtime string "WATCOM C/C++32 Run-Time system ...
1988-2000", WLINK 2.18, sections `AUTO`/`DGROUP`/`.bss`). Helper DLLs (`getkey.dll`, `moviesys.dll`) are MSVC 7.0
(VS.NET 2002, build 9466) and ship with `msvcr70.dll`. The exes keep 230 `__FILE__` paths: [source-files.txt](source-files.txt).

Build date/time below comes from the `__DATE__`/`__TIME__` string inside the exe (UK local time); timestamp is the PE header (UTC).

| Version | fr3.exe build | PE timestamp | md5 | DRM | Czech |
| --- | --- | --- | --- | --- | --- |
| **CZ retail DVD (FR2+FR3, US-Action 2006)** | **Dec 20 2004 15:50:31** | 2004-12-20 15:52:53 | `71bfa8232193fa00e275925f6c32566d` | none | yes, with CZ/RU fonts |
| EN/FR/ES/DE/IT ISO (2006 re-release, MDF) | Oct 06 2004 17:35:42 | 2004-10-06 16:38:10 | `bc31685b0aced81dc68c23de45036ba6` | none on exe (disc has no protection data in MDS) | text only (`TLATE_CZ.DAT`), no CZ font |
| EN NoCD (ReLOADeD) | Oct 06 2004 15:56:54 | 2004-10-06 14:59:16 | `a457c9c6a598ebefc17fd6b878b175e8` | original was **SafeDisc** (unwrapped; `BoG_` marker and rebuilt import hints left behind) | - |
| RU disc (Nov 2004, `rus/FR3.EXE`) | unknown (encrypted) | 1996-04-14 (fake) | `b0ebc94edc7295c995790669d5256d7a` | **StarForce 3** (`.sforce3`/`.brick`, entropy 8.0) | - |
| EN LGU repack | pending download | | | | |
| CS ISO | pending download | | | | |

### Prototypes (other platforms)

| Build | Platform / compiler | Build date | Symbols |
| --- | --- | --- | --- |
| Aug 19 2004 prototype, `SLES_527.20` (PAL, VER 1.00) | PS2, MIPS ELF (EE GCC), same `../modules5/...` sources | Aug 19 2004 (disc) | none: no `.symtab`, `.mdebug.eabi64` empty |
| Oct 27 2004 prototype, `default.xbe` | Xbox, MSVC 7.1 / XDK 5849 release libs, linked as `G:\fr3\fr3.exe` | Oct 27 2004 16:39:41 | none: no game PDB/MAP path on disc |

No PC exe carries debug info either: no debug directory, nothing appended after the last section (where Watcom puts
its own debug info). Function names will have to come from `__FILE__` paths, strings and the prototypes'
cross-reference.

## Differences

- **NoCD vs EN ISO**: same code. Only 228 bytes differ: timestamps, build-time string, zeroed import hints and the
  cracker's tag. It's a separate link of the same source made ~1h40m earlier, the one that was wrapped in SafeDisc
  for the first 2004 retail release.
- **CZ vs EN ISO**: a newer build (2.5 months later), same file size, entry point moved (0x132ea2 -> 0x133122), real
  code changes. Adds `FONTS/CZECH`, `FONTS/RUSSIA`, `FONTS/STANDARD` font sets and `ANIMS/US/*30.wmv` videos; updates all
  `LANGUAGE/TLATE_*.DAT`, `CONFIG/str_*.dll`, `syscfg.exe`, `cfg_logo.dll`, `GRAPHICS/BOOT/graphics.pcg`. Other 2040 data
  files are identical. Lacks `README/*.TXT`, `ANIMS/intro_pc.wmv`, `CONFIG/*cfgdmo.exe`.
- The "Please insert the Total Immersion Racing CD" strings in every exe are likely dead engine leftovers (unverified: check in Ghidra whether either
  unprotected build checks for a disc).

## Target

`fr3.exe` from the CZ retail DVD, Dec 20 2004: the newest code, no DRM, Czech included, and a copy we legally own.
It is not a Czech-only build: it ships every language (`str_eng.dll`, `TLATE_EN.DAT`, `TLATE_US.DAT`, French, German,
Italian, Spanish, Polish, Portuguese, Russian, Czech), selected at runtime, so the same exe serves English players.
The English Oct 6 2004 build can later become a secondary target with its differences behind a macro, as mafia-re
does for Mafia 1.0.

## Running the target (Windows 11)

Verified 2026-12-13: the CZ build, unpacked with `innoextract` and copied to a scratch folder, starts, plays a race
and exits cleanly. It must run **as administrator**: at startup it opens `HKLM\Software` with `KEY_ALL_ACCESS`, and
without admin it stops with `PROJECT:119: Failed to open software registry key`. No registry values are needed (it
falls back to defaults and writes none itself; `CONFIG/syscfg.exe` is what writes `Empire Interactive\Ford Racing 3`).
Saves go to `SAVEDATA/` next to the exe. Every DLL it loads (D3D8/9, DirectInput 8, DirectSound, WMV) ships with Windows 11.
