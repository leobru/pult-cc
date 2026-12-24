# pc.c: the Pascal-autocode translator in C

`pc.c` is КВСЕ, the installed Pascal-autocode translator (2248:01101-01114,
«ПАСКАЛЬ-АВТОКОД 9.(17.05.88)»), rewritten in СИ. СИ compiles it into
`build/pc.img`, and that image compiles any Pascal-autocode program into the
same words as КВСЕ, pasauto.pas itself included (`make checkpas`).

pc.c is the master text now. pasauto.pas stays as the model it was made
from; changes to the translator go into pc.c.

## How it was made

Once, mechanically, then by hand:

1. **The source.** pasauto.pas at tag `pasauto-92d39cb`, with the set
   constructor of mkElem/mkRng as `bits := bits + [x]`. That is what 2248's
   binary patch at 16152/16163 does (AGENTS.md).
2. **The draft.** `tools/p2c.py --generic` made the draft, and doing so
   taught p2c the following:
   - **Sets.** A set is an `unsigned` word, element k the bit 1 << 47-k;
     `+ * -` are `| & & ~`; `x _in [list]` becomes comparisons.
   - **Built-ins** `shift`, `card` and `minel`.
   - **`programme`.** Its frame goes into the global `pg`, as for cc.c. A
     nested `programme` (a nested procedure) keeps all of `pg`, since which
     fields it may change was not worked out (p2c's `PSAVE` for cc.pas).
   - **with.** A `with` whose body assigns the pointer is not pinned:
     Pascal-autocode reads the fields through the pointer each time.
     `with curExtF@` in the program header moves `curExtF`.
   - **Fields before constants.** In a `with`, a field is looked up before
     a constant: `in` is both a field of `expr` and a word constant.
   - **The closure over calls** also covers a routine that uses nothing of
     its parent itself.

   cc.c stays as it was.
3. **By hand** (pc.c).
   - **code() blocks.** The 39 blocks became C, or asm with СИ's frame
     words (parameters start at word 6): getDate, inverse, putConst, time,
     readZone, inCell, main's `ЗЧ75776` and `ПБZ0`, and the plain jumps
     and calls (`ПБ76002`, `16ПВСТХТ`, `15ПВRI`). Those done for cc.c
     before (getDate, inverse, orExp64, putConst, dumpConst) were copied
     from it.
     T numbers build their word from the top (`ival >> 3 | digit << 45`),
     B and C numbers from the bottom. `x mod 2^k` makes its mask with
     `~(ALL << k)`, and `bitWidth`'s ВН is a loop.
   - **`x := ;`** takes what is in A: `v31 = a31` in L4225, `extras[8] =
     vtm` after a constructor (its last element), `v2G = v2F`.
   - **Jumps out of a routine.**
     - `_goto 27721` to the program's end is `fatal(5)`.
     - The scanner's L5462 and escChar return 1 where Pascal went on at
       getT's 6462, and getT jumps there. doComment's jump to 6161 is
       taken where it is called.
     - LvalErr's jump to LValue's 17057 is taken at each call, which all
       lie in LValue.
     - `factErr` leaves the factor (16625, its end), from routines nested
       in it too; `stPrErr` and standProc/doCase jump to doStmt's
       23710/23711. Both use `longjmp`: `factor` and `doStmt` are wrappers
       that keep the caller's `jmp_buf` (they recurse) around `factBd` and
       `stmtBd`, and stmtBd's `setjmp` at its start goes to 23711.
   - **Include files.** openFile keeps all of INPUT's state in АДСИС (the
     descriptor 75211, zones 75212, zone 74221, byte mask 74220, word
     pointer 75225, current word 74217, input@ in word 7 of the level-1
     frame) and `ich`. closeFile puts it all back and reads the zone again;
     Pascal had worked out the position by shifting.
   - **No printf.** The four printf calls are putstr, ГГ, printi and
     putchar. A program that calls СИАДС loads it into page 36 over
     АДСИС's Pascal parts, which the program translated needs: it ran into
     `ИК` (74110), a cell of СИАДС.
   - **Values the translated program sees.**
     - pool[9], `ord(_NIL)`, is 064000, Pascal-autocode's nil (p2c writes
       0 for nil).
     - modeI (option I) is never set by pasauto: КВСЕ reads a frame word
       that in ПУЛЬТ is not 0, so a writeln without arguments calls РR;
       pc.c sets it.
   - **Shifts of whole words** are `unsigned`: an `int`'s `<<` keeps 41
     bits.
   - **Names that clash in C or in 6 characters:** the variable `unsigned`
     (unsMd), labels `case`/`caseX` and the second `loop`, `oneword`/
     `onewordX`, `a`/`aX` in one function; the wrappers' bodies are
     factBd and stmtBd, since `factor1` and `doStmt1` would be factor and
     doStmt in 6 characters. A named
     statement in a then-branch got its braces. A string literal that
     spanned a line in pasauto has a space instead (ITM: МАРГА(0175) is
     017). Empty `_select` arms got a `;`.

## Memory

pc.c has pasauto's heap, `/*=K8*/`: its stack lies above the heap and must
end below 066000, where ПАСК is during the translation. СИТРАН needs more
heap to compile pc.c than cc.c's 9K; with K9 the Pascal-built one stopped
at line 5285 (ОШ.SУS=0), and the C-built one ran its stack into data.
cc.c is `/*=K10*/` (p2c adds 2K to cc.pas's k8), and `build/pc.img` is
built by build/cc-c.img. On 2026-12-23, after its first 2800 lines, pc.c
had 7028 words of the heap in use: 1416 enumerators (236 of them, 6 words
each), 1764 fields and copies of anonymous members, 924 parameters, 913
functions, 812 variables.

## Size and speed (2026-12-23)

- pc.img: 014 zones, MAXADR 27344; КВСЕ: 014 zones, 27777.
- Compiling pasauto.pas (with АИТМ and ЗОНГП, the same for both): 67.05M
  instructions against КВСЕ's 64.94M.

## Checks

`make checkpas`:
- `tests/pascmp.py` compiles each of tests/pascmp/*.pas, tests/pascal/*.pas,
  pasauto-re's test, lazy and pretty, and re-pult's pascal/*.pas with both
  translators and compares the images (a source КВСЕ does not compile is
  skipped);
- pc.img compiles build/baseline.pas (the tag's text) into build/baseline.img
  except the date word.

`tools/pult.py run|test|build --translator build/pc.img` runs `пас` with pc
in the place of КВСЕ on a private copy of 2248. pc calls nothing of СИАДС,
so it needs no archive file СИАДС. On a difference tests/pascmp.py prints
the first differing lines of the two autocode listings (option L+), the
way the bugs above were found; `tools/dis.py IMG FROM TO` lists words of an
image.
