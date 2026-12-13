# Open differences

Every function must end byte-identical. This lists the ones that don't yet, with what has been ruled out, so nobody
repeats it.

## `AsyncRemoveUpdate` (0x4010c0, `\modules5\system\asyncfc.c`): 125/127

The original zeroes the loop index first (`xor eax,eax; xor edx,edx`); ours zeroes the counter first. Everything else
is identical. Ruled out (all give the same 2 bytes or worse):

- declaration order, statement order, `for (i = 0, removed = 0; ...)`, `removed = i = 0`, `while` loop
- variable names, `register`, `long`, `unsigned` index
- error-check shapes (`== 0`, `!`, `!= 1`, nested, two `if`s, `switch`): only `< 1` / `else if > 1` gives the original
  layout
- store order, chained `fn = data = NULL`, pointer to the entry, `++`/`+=`, increment before the stores
- `NULL` as `0`, `0L`, `((void *)0)`
- flags: `-3r`..`-6r`, `-ox`, `-otexan` with `r`, `l`, `l+`, `h`, `i`, `m`; `-d1`, `-d1 -or` (`-d1+`/`-d2`/`-od` change
  everything)
- compiler: Open Watcom 1.0 gives the same code as 11.0c

## `MemCreatePool` (0x4012e0, memalloc.c): 160/173

Only the tail differs: the original does `lea edx,[ebx+1]` ... `mov [numPools],edx` for `return pools[numPools++].handle;`,
ours `inc ebx` ... `mov [numPools],ebx`. Ruled out: `handle = pools[n].handle; numPools++; return handle;`,
`i = numPools++; return pools[i].handle;`, `numPools++; return pools[numPools - 1].handle;`, `numPools` as unsigned,
long, static (short/volatile much worse). Note `MemCreateSubPool`, written with a local `handle` copy, matches.

## `MemAddAlloc` / `MemRemoveAlloc` (0x401500 / 0x401590, memalloc.c): 47/132

Same instructions, different registers in the parent loop: the original computes the parent index in eax
(`lea eax,[ecx*4]; shr eax,0x14`) and keeps the handle in ecx until the reload, then uses edi/ebx; ours reuses ecx and
needs edi/ebp (an extra `push ebp`). Ruled out: separate local `h`, `parent` temp, pool pointer (two shapes),
`for (;;)` with break, `if`+`do while`, all `-otexan` + 2 extra letters (`k` only moves the pushes), `-3r`..`-6r`.
