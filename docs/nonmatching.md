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
