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

## `compress_block` (0x4053c0, zlib trees.c): stack slots

Instructions identical; two pairs of 4-byte stack slots swapped: `lx`/`dtree` (original lx at ebp-0x1c, dtree at
-0x18) and the two live ranges of `code` (length code -0x10, distance code -0xc in the original). Getting there:
the literal `send_code(s, lc, ltree)` must be `{ ct_data *t = &ltree[lc]; send_bits(s, t->Code, t->Len); }`, which
stops our compiler tail-merging two identical send_bits blocks (0x60 bytes). Ruled out for the slots: all 120
orders of the five local declarations, renaming `lx`/`dtree`, ANSI vs K&R header, parameter declaration order,
separate variables for the two `code`/`extra` uses, the same temp pattern on the other send_code calls, `register`,
`lx` assigned instead of initialised. Moving the temp `t` to function scope does move slots (but breaks other code).

### How Watcom orders stack slots (Open Watcom cg source, bld/cg/intel/c/x86temps.c and cg/c/temps.c)

`AssignOtherLocals` sorts the temp list with `TempAllocBefore`: smaller size first, then nothing (ties keep list
order, apart from what ShellSort's gapped swaps do when a smaller temp moves forward). `SetTempLocation` hands out
`-(running total)`, so the first temp allocated is nearest EBP. So among same-size temps the order is the order of
the cg's name list (creation order), perturbed by any 1/2-byte temps (e.g. the `put_short` byte temp at ebp-4)
being moved to the front. Front-end declaration order and names don't reach it; what creates temps in a different
order (block-scoped variables, live-range splits, extra expression temps) does.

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
