# Open differences

Every function must end byte-identical. This lists the ones that don't yet, with what has been ruled out, so nobody
repeats it.

None right now: all decompiled functions match.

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
