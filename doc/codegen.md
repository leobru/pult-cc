# СИ code compared with pas2c

doc/codegen-cmp.c, compiled by СИ (`/*=L*/` listing) and by the host
compiler of ~/git/leobru/pas2c-metamorph (`./base` with `/*=l2*/`, the
struct as a typedef, `void main(int argc, char **argv)`). The pas2c
listing is decoded by tools/p2clist.py. Words of code (December 2026):

| function | СИ | pas2c | main differences |
|---|---|---|---|
| sum (for loop) | 14 | 12 | 3 jumps per iteration against 1 |
| ops (/ % * >>, a[x] /= 7) | 27 | 15 | / and % inline in floating point; prologue |
| field (p->x) | 9 | 6 | prologue |
| count (*t++) | 12 | 12 | |
| cmp3 (&&) | 11 | 7 | prologue |
| call2 (calls) | 9 | 8 | arguments |
| main | 18 | 10 | address of a global; byte address *6 by a runtime multiply |

In all, 100 words against 70 (106 before results came back in A). pas2c does not pack `char` arrays (`s[3] = 'B'` is one store), so main's
byte store is not comparable.

## Patterns, largest first

1. **for loops** (done 2026-12-20). СИ emitted the test, `ПБ body`, the
   increment, `ПБ test`, the body, `ПБ increment`: three jumps per
   iteration. pas2c keeps the increment as a list and emits it after the
   body: test, body, increment, `ПБ test`. СИ holds the test instead,
   which is always a list, and writes `ПБ test`, the increment, the test,
   the body, `ПБ increment`: one jump per iteration too, and one more on
   entry. The increment is still compiled as a statement, so a built-in or
   a byte store needs nothing new (tests/c/54_for). On cc.c, which has few
   `for` loops: 9 words and 10,919 instructions (0.04%) less.
2. **`/` and `%`.** СИ inlines the floating-point sequence (`16 ПВ R` twice,
   `17 АД`, `МВ`, `16 ПВ ТR`, `17 ИЗ`; for `%`: `МВ`, `МВ`, `14 ПВ МОD`,
   `17 ИЗ`), about 12 halves and three runtime calls per `/`. pas2c calls
   a helper: push, `15 ПВ helper`, 3 halves. A helper emitted once, as ЛБ
   and ЗБ are, would do the same for СИ. Check rounding when writing it:
   the quotient is computed in floating point, so a value within half a
   unit of an integer, e.g. (2^40-1)/2, needs a boundary test.
3. **Prologue of functions with two or more parameters.** СИ inlines
   `ВМ13 17СА-n РА3 17ПИ13 17ПИ2 ВМ16 ВМ1 13ЗЧ2` (8 halves); with one
   parameter it calls Z2 (2 halves). pas2c: 3 halves for any function.
   After `ВМ13 17СА-n` the rest is the same for every function of a
   level and could be a helper.
4. **Results** (done). Functions used to store the result in the frame
   and leave through АДСИС's `Е`, which loads the caller's frame through
   A; every call was followed by `13 ПИ 2; 17 СЧ 3`. Like pas2c's `C/E`,
   the helper `ВЫХ` now pops the frame and restores M2 with ПИ/ИК/ПА only,
   so the result stays in A and nothing follows a call. The frame word
   that held the result is gone: parameters started at slot 3, after the
   old M13, the return address and the static link (at 6 since words 3..5
   keep saved registers, doc/language.md "Calls and frames").
4a. **Conditions as values** (done). `x = a < b` used to give `У0 L1;
   СЧ one; ПБ L2; L1: СЧ zero; L2:`. As in pas2c's COND2INT (work.p2c,
   `3*macro` in the object-buffer writer), the jump on false now lands
   on a left-half `СЧ zero`, and the fall-through runs `ИА 1` from the
   right half just before it, which turns that load into `СЧ one`:
   `У0 L; ИА 1; L: СЧ zero`. That is one label and no `ПБ`. When the
   `ИА 1` would fall in a left half, it is preceded by an empty `ИА`. A
   `&&`/`||` list that jumps on true gets `ИА -1` and `СЧ one`. Each
   value takes 1.5–2 words less.
5. **Multiplication by a constant** (done 2026-12-20). `x * 6` for every
   byte address of a `char` array went through `ЛС Z64; АУ; 16 ПВ ЦУ`, a
   runtime call of 9 instructions in all. A power of two is now a shift
   (`СД`, and `ЛУ` to 41 bits unless `x` is a `char` or `unsigned`), and
   `unsigned` `/` and `%` by one a shift and a mask, as in ccom. A word
   address is not negative, so its `* 6` is `АУ; МР 30` in line, as for
   element sizes (byteA). Compiling cc.c took 150,782 instructions less
   (0.50%); ЦУ calls fell from 26,932 to 1,870 (tests/c/53_mulpow).
6. **Small ones** (about 1% of all instructions). Done: statement `i++`
   kept the post-increment adjustment, `return` at the end of a function
   gave `ПБ Е` twice, a store followed by a load of the same word. Left: a
   constant loaded again while still in A (`СЧ 12; 2 ЗЧ 6; СЧ 12`).

Occurrences in the listings of tests 02-12: 57 runtime multiplications
(`16 ПВ ЦУ`, most of them byte addresses), 5 divisions (`16 ПВ ТR`), 7
remainders (`МОD`), 5 prologues with two or more parameters.

Equal on both: field access through a pointer (`2 ИК 4; СЧ 1`), comparisons
(`СЧ; АВ; У0`), shifts by a constant (`СД 102`), and byte loads through a
helper (pas2c's `char *` also calls one).

The comparison found a bug, fixed in 8d0e86e: a statement `a[x] op= e`
whose `e` has code of its own (a call, `/=`, `%=`) ran that code twice.

## Byte pointers

ccom's `char *` is a fat pointer: the word address, and in the exponent the
shift to the byte. It was considered for СИ on 2026-12-20 and not taken.
`*p` would take about 5 instructions, but `p + n` with a variable `n` about
56 and `p < q`, `p - q` 24 to 50, against 3 each for СИ's byte address (ccom's
README, "The format of `char *`"). Code size is within 3% either way, and
ccom chose it to match libc and the kernel, which СИ need not do.

The helpers were shortened instead (instructions; УИ and ИК twice in the
weighted count):

| | before | after |
|---|---|---|
| ЛБ, load a byte | 18 (weighted 20), 9 words | 10 (12), 5 words |
| ЗБ, store a byte | 29 (33), 15 words | 20 (22), 10 words |

Each now multiplies twice instead of once, which the count does not show.
On a string of 43 characters: `while ((*d++ = *s++) != '\0');` took 2681
instructions and takes 1933, comparing two strings 3169 and 2112, counting
by `s[i]` 1270 and 918.

## ORCA-C's techniques

ORCA-C (~/git/ORCA-C, a C compiler for the 65816 in Pascal) was read for
ideas on 2026-12-20. Taken: the `for` order (item 1) and multiplication by
a power of two (item 5). The rest:

| technique | in СИ |
|---|---|
| jumps on `&&`, `||`, `!`, `== 0` without a 0/1 value | has it: `P13176`, `flipJ`, `zeroT`, `pinCnd` |
| constants folded into addresses | has it: `index`, `deref` |
| what the registers hold | the cell just stored is not loaded again (`stA`); 26 such loads were left in cc.c, most at labels |
| a switch as a table or a chain | has it, and packed tables (`/*=Pn*/`) |
| two memory pools | has it: `setup`/`rollup`, `trim` |
| rewriting comparisons | no gain: each is one subtraction and a jump |
| `x*0`, `x*1`, `inc(inc(x))` | hardly ever written |
| folding unsigned constants in halves | with the unsigned helpers (doc/todo.md, 14): folding has to match the run time |
| statements and expressions without recursion | nothing has run out of stack |
| common subexpressions, loop invariants | too big for the image |
