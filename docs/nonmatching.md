# Open differences

Every function must end byte-identical. This lists the ones that don't yet, with what has been ruled out, so nobody
repeats it.

## `huft_build` (0x407400, zlib inftrees.c): stack layout

Instructions are identical; only stack offsets differ. The original puts `c[]` at the bottom of the frame
(ebp-0x120) with `x[]` 0x40 above it; ours has `x[]` at the bottom and `c[]` above, and the spill slots of the
parameters shift too. Ruled out: local declaration order (swaps and reversals of c/x/u/r), renaming locals, every
`-o` letter, `-of`/`-zu` on/off, zlib 1.1.4's inftrees.c. FR2's debug info shows stock 1.1.3 declarations and
struct layouts. Open Watcom 1.1-1.3 change it (worse); 11.0c and OW 1.0 agree.

## `inflate_blocks` (0x406570, zlib infblock.c): 2 bytes

Two zeroed locals are stored in swapped stack slots (`[ebp-0x24]` / `[ebp-0x14]`). Same family as `huft_build`.
zlib 1.1.4's infblock.c is worse.

## Solved, and how (to recognise the pattern next time)

| Function | Symptom | Fix |
| --- | --- | --- |
| `AsyncRemoveUpdate` | two `xor` zeroings in the wrong order (~60 source variants failed) | flag `-zu` |
| `AsyncAddUpdate` | two stores swapped once `-zu` was on | natural order `fn` then `data` |
| `MFileGetc`, `MFileTell` | memory operand where the original loads into a register first | flag `-fp5` |
| `MFileGets` | EBP used as a data register instead of a frame pointer | flag `-zu` |
| `MemAddAlloc`, `MemRemoveAlloc`, `MFileSeek` | one register choice in a loop / switch | flag `-oh` |
| `MemCreatePool` | `inc` vs `lea r,[r+1]` on `numPools++` | `handle = pools[n].handle; numPools++; return handle;` |
| `MFileRead` | operand load order | no `bytes` temp: `size * count` written out three times |
| `MFileInflate` | which value got spilled | `size = *src; dst = SafeAlloc(...); src++; srcSize -= 4;` |
| `AlignedAlloc` | ebx/ecx swap, block placement | two statements for the rounding; `if (!(align > 16))` |
| `MFileOpenAligned`, `MemIsValidPool` | branch layout | failure branch written first: `if (fail) return 0; ... return x;` |
