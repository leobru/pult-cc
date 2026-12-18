# СИАДС: the СИ variant of АДСИС

C programs run on АДСИС, the Pascal-autocode runtime in page 36
(074000-075777; re-pult doc/adsis.md). СИАДС is a fork of that page:
- every entry and data word that compiled C, ПАСК, the C-built translator
  and СБОЙ use stays at its address;
- the Pascal-only parts are replaced by `printf`, `fprintf`, `fopen`,
  `fclose`, `getc` and `putc` in ITM autocode (siads.itm).

The decisions of 2026-12-18:
- a fork of the page, not a new one, because cc.c is itself a C program
  that runs on it as the translator;
- loaded by the program's start-up;
- ITM autocode;
- files read, or rewritten in place within their zones;
- varargs first (doc/language.md, "Varargs").

## What was given up

tools/adscov.py merges dispak coverage maps. Over every C test and the
self-compile of cc.c, all with the C-built translator, 295 words of the
page ran. Nothing ran in the ranges below, and no word that stays refers
to them, except vector slots, which are patched to АДСИС's error entry
74010.

| range | was |
|---|---|
| 74362-74653, 74655-74665 | typed files: RESET, buffers, REWRITE, VR |
| 74715-75073 | PUT, GET, packing of typed files |
| 75241-75244 | OV, the index error (СИ never checks bounds) |
| 75270-75300, 75314-75350 | width printing of strings, characters, alfa and booleans |
| 75400-75415 | RC, the exit through the frames |
| 75650-75672 | REAL comparisons with a tolerance (СР, АВ, ОВ) |
| 75675-75777 | BIND (Ф), RSR, the sets, and the tail (75770-75777: a small zone loader left in the image, which jumps to 7) |
| 75236-75237 | DISPOSE's lists |

That makes 450 words, of which the runtime uses 407. What stays, and why:
- СПЛ/СПТ (74666-74714) and 74654: ПАСК calls them.
- 75074: real printing reads it.
- 75245-75250: 75255 prints 75250.
- 75416-75417: boolean printing reads them.
- 75673-75674 stay too.

The runtime does not reach the tail. While the loader still copied
through М14, Z1 returned to the end of the last run, 75770, and that
loader restarted the program.

The file branch of АДСИС's byte output (75306, 75310) still jumps to 74715.
Nothing in C sets the flag that takes it.

## The file СИАДС and the start-up

tools/mkrt.py translates siads.itm with the 2148 АИТМ under dispak and
takes the words from the listing (key П). It checks that each word lies in
a freed range or vector slot, and writes build/siads.img: one zone, the
archive file СИАДС. The zone holds runs of words; each run follows a header
word `((1-n) & 077777) << 24 | address`, and a zero word ends the zone.
build/siads-page.bin is the whole patched page, for disassembly and for
tools/profile.py (ADSIS_BIN).

A program that calls a runtime function (`rtUse`) gets a loader in `Z1`,
before `RI`:
1. СБОЙ's archive loader 76006, as ПАСК's filenm calls it, reads СИАДС
   into page 34 (the INPUT buffer, which `RI` then reads again). The
   arguments: 77770 is the archive's name from НАБЛ 57770, 77771 `СИАДС `
   in GOST, 77772 070000, and 77774 0, so 76006 loads.
2. The runs are copied into page 36 with `Э75`, through М11, М12 and
   М15 (М14 is Z1's link).
   - `Э75` stores A as an instruction. A word stored by `ЗЧ` is a number,
     and dispak stops when it is executed (АВОСТ 024), as the machine did.
3. The words ПАСК and the translator set in АДСИС stay as they were: the
   stream descriptors, the heap pair, the output buffer.

If СИАДС is missing, 76006's message «СИАДС !» is printed and the program
returns to ПУЛЬТ. A program that calls none of them has no loader and runs
on the page as ПАСК left it, so `пас нов - комп ситран` and saved images
behave as before.

## Calls

The runtime's functions are predeclared file-level functions (`rtFun` in
cc.pas). Their labels are vector entries, which the header defines:

| function | label | slot | was |
|---|---|---|---|
| `int printf(char *fmt, ...)` | РRNТF | 74035 | VR |
| `int fprintf(FILE *f, char *fmt, ...)` | FРRNТ | 74042 | RF |
| `FILE *fopen(char *name, char *mode)` | FОРЕN | 74064 | RWF |
| `int fclose(FILE *f)` | FСLОS | 74066 | Ф |
| `int getc(FILE *f)`, `fgetc` | GЕТС | 74055 | RC |
| `int putc(int c, FILE *f)`, `fputc` | РUТС | 74040 | PF |

- They are called as C functions: one parameter in A; two with the six
  link words reserved, the first pushed and the second in A; `printf`'s
  extras below the frame, first just below.
- An entry pops what the caller pushed for the named parameters, returns
  through М16 in integer mode with the result in A, and keeps М1-М11 and
  М13. М12, М14, М15 and М16 are lost, as after any C call.
- Like АДСИС, the runtime works in cells of its own page and is not
  reentrant.

`FILE` is a typedef of `int` and `EOF` is −1. Redefining any of these
names is an error (ОПИС=1), as for a function defined twice.

## printf

- `%d`, `%o`, `%c`, `%s` and `%%`, with a width and the flags `-` (left)
  and `0` (zeros after the sign).
- Any other character after `%` is printed as itself.
- `%d` makes digits from the right, each by a real division by 10
  (АДСИС's R and TR); a remainder of 10 or more corrects the quotient.
- `%o` prints the whole word, so −1 is `37777777777777`.
- `%s` reads bytes up to 0377, with a copy of the program's `ЛБ` (the
  reciprocal of 6). The format and the strings must be GOST, the default
  encoding.
- A line end prints the line with `РR`. РR loses М12, М14 and М15, so the
  runtime keeps its link М14 across it.

## Files

- **The name** is an archive name of at most 6 characters, GOST, padded
  with spaces. The mode is `r` or `w`.
- **Lookup:** 76006 in its "descriptor only" mode (77774 = the word at
  76000). It gives the descriptor of the first zone and the length, and it
  too reads the catalog into page 34, so `fopen` reads INPUT's current zone
  ([75211] + [74221]) again afterwards. 76006 leaves a message pointer in
  М1 when the name is missing; М1 is restored, and `fopen` returns NULL.
- **The FILE table:** a FILE is one of three 7-word entries in the page:
  - 0: the descriptor of the first zone (to read: + 74361);
  - 1: the length in zones;
  - 2: the current zone;
  - 3: the word in the zone;
  - 4: the byte in the word;
  - 5: the mode: 0 free, 1 read, 2 write, 3 written to the end, 4 read
    past the end;
  - 6: the word being read or written.
- **The buffer** is page 33, as for АДСИС's typed files. Э70 exchanges
  whole pages, so a buffer in the heap would not do. Page 33 holds ПАСК,
  which АДСИС's end path reads back from the drum. It holds the zone of one
  FILE at a time (cell ЧВЛ); a written zone goes out before another file's
  comes in.
- **The text:** GOST bytes, six a word, `\n` 0175, ended by 0172. tools/
  pult.py writes sources in the same form.
  - `getc` gives EOF at 0172 or at the end of the zones, and from then on.
  - `putc` past the last zone is dropped and gives EOF.
  - `fclose` of a written file puts 0172, zeros to the end of the word, and
    writes the last zone.

## Checks

- tests/c/48_printf covers every conversion, flag and width, 0, 2^40−1
  and its negative, `%o` of −1, and an unknown conversion.
- tests/c/47_files writes the archive file ДАН past its first zone and
  reads it back, reads its own source НОВ, and opens a missing name.
  tools/pult.py makes ДАН (2 zones) for every C run.
