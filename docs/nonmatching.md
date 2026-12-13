# Open differences

Every function must end byte-identical. This lists the ones that don't yet, with what has been ruled out, so nobody
repeats it. Check flags first: `AsyncRemoveUpdate` (2 bytes of register order) resisted ~60 source variants and was
fixed by `-zu`; `MFileGets`/`MFileGetc`/`MFileTell` by `-fp5`.

## `MemCreatePool` (0x4012e0, memalloc.c): 13 bytes

Only the tail differs: the original does `lea edx,[ebx+1]` ... `mov [numPools],edx` for `return pools[numPools++].handle;`,
ours `inc ebx` ... `mov [numPools],ebx`. Ruled out (with the old flags; retry under the current ones):
`handle = pools[n].handle; numPools++; return handle;`, `i = numPools++; return pools[i].handle;`,
`numPools++; return pools[numPools - 1].handle;`, `numPools` as unsigned/long/static. `MemCreateSubPool`, written
with a local `handle` copy, matches.

## `MemAddAlloc` / `MemRemoveAlloc` (0x401500 / 0x401590, memalloc.c): one instruction each

The original extracts the parent index into a fresh register (`lea eax,[ecx*4]; shr eax,0x14`, 7-byte lea) and keeps
the handle in ecx until the reload; ours shifts ecx in place (`shl ecx,2`). The 4-byte size difference shifts every
later function in the file, so `MemGetBytes`, `MemLogPools` and `MemLogChildren` only look broken. Ruled out (under
`-zu -fp5`): separate local `h`, `parent` temp, pool pointer, `for (;;)` + break, `!= 0` / `== 1` tests,
`*(MemPoolHandle *)&pools[...]`.

## mfile.c: `MFileRead` 11, `MFileSeek` 7, `MFileInflate` 38

- `MFileRead`: operand load order / registers around `pos + bytes > size + data` (`size + data` order is closer).
- `MFileSeek`: case 0 and case 2 use ecx as the temporary where the original uses ebx.
- `MFileInflate`: zlib stream layout is a guess (fields at +0, +4, +8, +0x10; `inflateInit_` passed 0x2c); fix after
  zlib's own code is decompiled.
