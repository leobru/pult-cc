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

Two checks found the ranges below.
- **Coverage:** tools/adscov.py merges dispak coverage maps. Over every C
  test and the self-compile of cc.c, all with the C-built translator, 295
  words of the page ran, and none in these ranges.
- **References:** `tools/mkrt.py --refs` decodes every half of every word
  as an address. It scans the code of АДСИС that stays (by re-pult's
  syms/АДСИС.sym), СБОЙ (76000-77777) and ПАСК, and lists what refers to
  the ranges or to the patched vector slots. Four hits are data, not code:
  - СБОЙ 76373 and 76757: the residue before its terminal block, and a
    text;
  - СБОЙ 77617: the GOST→ITM table;
  - ПАСК 01031: a constant after a jump.
  
  The other two are АДСИС's byte output to a TEXT file (75306, 75310),
  which jumps to 74715, PF's entry. printf uses it on purpose: its `%d`
  and `%e` go through АДСИС's file writers, and the runtime's shim now
  sits at 74715 (see "printf").

| range | was |
|---|---|
| 74362-74653, 74655-74665 | typed files: RESET, buffers, REWRITE, VR |
| 74715-75073 | PUT, GET, packing of typed files |
| 75241-75244 | OV, the index error (СИ never checks bounds) |
| 75270-75272, 75275-75300, 75314-75316 | width printing of characters, alfa and booleans |
| 75400-75415 | RC, the exit through the frames |
| 75416-75417 | the texts `  TRUE` and ` FALSE` of boolean printing (freed above) |
| 75650-75672 | REAL comparisons with a tolerance (СР, АВ, ОВ; СИ compares reals itself) |
| 75673-75674 | two words that nothing kept refers to |
| 75675-75767 | BIND (Ф, now in СИАДС at 74655), RSR, the sets |
| 75236-75237 | DISPOSE's lists |
| 75422, 75424-75472 | INTEGER, rewritten in place (its entry 75442 stays) |
| 75317-75350 | WA and OWA, ALFA with a width, which only СБОЙ's dump of Pascal frames called (OWA); the СИ driver leaves no РАSСАL in word 4, so that dump never runs |
| 75365-75376 | ГГ, rewritten in place: one shift into PO's packing word instead of a call of PO a byte; when the bytes fill it (75317-), it stores the word in the buffer itself, as PO's 74264 does, and calls PO's 74271 only to write a full zone. On cc.c on 2026-12-23 that took 23 instructions a call to 18 (64% of 45K calls) and 50 to 38: 29.70M to 29.41M for the compile |
| 75074, 75473-75647 | REAL printing (WR, OWR): reals are the program's `ftoa` |

That makes 604 words, and the runtime uses 495 of them; mkrt.py also
stops if a block runs into the next one. The vector slots of the
entries given up jump to АДСИС's error entry 74010. What stays, and why:
- **СПЛ/СПТ (74666-74714) and 74654:** ПАСК calls them.
- **75074:** real printing reads it.
- **75245-75250:** 75255 prints 75250.
- **75273-75274:** the return of WA's printer (75323), freed above; these
  two could go too, unchecked.
- **The tail 75770-75777:** ПАСК reads and writes 75777. The other words
  are a small zone loader left in the image, which jumps to 7. While the
  start-up still copied through М14, Z1 returned to 75770, and that loader
  restarted the program.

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
cc.pas). The header defines their labels as the entries themselves, not
the vector slots: a call costs no jump. The slots (74035, 74040, 74042,
74055) go to АДСИС's error, as the other slots given up. The
slot also set РА3; now the call does, through its instruction's `auINT`,
and only when the caller's mode is not known to be integer already (and
before every call through a pointer, which may reach the runtime).
`tools/mkrt.py` stops if an entry and the address cc.pas gives it differ.

| function | label | entry | slot | was |
|---|---|---|---|---|
| `int printf(char *fmt, ...)` | РRNТF | 74413 ЕПЧ | 74035 | VR |
| `int fprintf(FILE *f, char *fmt, ...)` | FРRNТ | 74407 ЕФП | 74042 | RF |
| `FILE *fopen(char *name, char *mode)` | FОРЕN | 75674 ЕОТ | 74064 | RWF |
| `int fclose(FILE *f)` | FСLОS | 75547 ЕЗК | 74066 | Ф |
| `int getc(FILE *f)`, `fgetc` | GЕТС | 74723 ЕЧТ | 74055 | RC |
| `int putc(int c, FILE *f)`, `fputc` | РUТС | 75002 ЕЗП | 74040 | PF |
| `FILE *tmpfile()` | ТМРFL | 75056 ЕТФ | — | |
| `int rewind(FILE *f)` | RЕWND | 75541 ЕРВ | — | |
| (the start-up: the FILEs) | FILES | 75650 ЕФИ | — | |

- They are called as C functions: one parameter in A; two with the six
  link words reserved, the first pushed and the second in A; `printf`'s
  extras below the frame, first just below.
- An entry pops what the caller pushed for the named parameters, returns
  through М16 in integer mode with the result in A, and keeps М1-М10 and
  М13. М11 is lost too: printf's `%d` and `%e` call АДСИС's WI and WR,
  which set it, as СИ's `printi` (OWI) always did; compiled C does not
  use it. М12, М14, М15 and М16 are lost, as after any C call.
- Like АДСИС, the runtime works in cells of its own page and is not
  reentrant.

`FILE` is a typedef of `int` and `EOF` is −1. Redefining any of these
names is an error (ОПИС=1), as for a function defined twice.

## printf

After pas2c's printf (pas2c-metamorph/libc/printf.madlen): the format is
read once, and the conversions that АДСИС can do are handed to it, as
pas2c hands them to its C/W* writers.
- **Syntax:** `%`, then digits for a width, or `*` for the next
  argument; `.` and digits (or `*`) for a precision. `l`, `L`, `h` and
  `H` are skipped, since every argument is one word. A 0 before any width
  digit is the fill flag, which only `%o` reads. There is no `-` flag.
- **`%d`** pushes the width and enters INTEGER (75442), АДСИС's integer
  writer, as OWI does for OUTPUT (М11 0). For fprintf it enters as WI
  does for a TEXT file (М11 1), with М15 at a descriptor of the runtime's
  own (ФДЕ): the writer puts each byte in ФДЕ's buffer word and jumps to
  74715, where the shim hands the byte to the runtime's character output
  for the FILE. The writer pads with blanks on the left, and a field too
  narrow is widened.
- **`%e`, `%f`** call the program's `char *ftoa(float x, int precision)`
  through the cell ЧПФ (74013, a vector slot given up; the start-up puts
  the address there when the program defines `ftoa`, as `16 ПВ` through
  `ИК ЧПФ`, the link words reserved for two arguments), and print its
  string by `%s`'s code, in one more than the width (14 if none), as
  АДСИС's REAL wrote a number. With ЧПФ 0 they print `%` and the letter.
  АДСИС's REAL printing (75473-75647 and 75074) is given up: 109 words,
  the room for tmpfile. Its two constants that the runtime read (Б10,
  Б12) are the runtime's own now.
- **`%o`** counts its digits first, as pas2c does: with bit 1 set (zero
  has a digit), `ВН` gives n, the place of the highest bit, and
  (51 − n)/3 by a multiply with the reciprocal of 3. Then blanks (or
  zeros after a 0) up to the width, then the digits from the left. −1 is
  `37777777777777`.
- **`%c`** pads with blanks to the width.
- **`%s`** with a width counts the string first. Strings end at 0377.
- **`%%`** prints `%`. Any other character after `%` prints `%` and that
  character, and uses no argument.
- printf returns 0.

**Bytes.** pas2c's printf divides a byte address by 6 (C/LDAR) for every
byte. СИАДС divides once, when a string starts (`ДКУ`: q = p·(1/6), the
byte k = p − 6q, and the word q is shifted left by 8k). `ДНБ` then gives
the next byte: one shift into Y, and a new word every six bytes. The
format and `%s` each have such a cursor, and so does `fopen` for its
mode and name.

A line end prints the line with `РR`. РR loses М12, М14 and М15, so the
runtime keeps its link М14 across it.

**INTEGER** (75442) is rewritten, for OWI, WI, printf and REAL's
exponent alike. АДСИС's made each digit by a real division by 10 and
the correction TR. The new one multiplies by ceil(2^40/10) in integer
mode: for x < 2^40 the error is below 1, so q is x/10 or one more, and a
negative remainder takes one back. It pushes the digits on the stack,
the last first, then a `-`. It sends the blanks and the characters to
75302 (OUTPUT) or 75304 (TEXT), chosen once from М11, and counts them out
in М11. Like the old one it pops the width; it loses М11 and keeps the
other registers. −2^40 still prints wrong, as it did.
tests/c/50_intprint checks powers of 10 and of 2 and their neighbours,
both signs, at widths 0, 5 and 16, against Python's `rjust`.

**Cost.** Compiling cc.c with the C-built translator (stopped before
АИТМ, as tools/profile.py suggests) makes 265 printf calls with 1471
format bytes and 446 calls of INTEGER (1.4 digits a number). Against
34c5971, page 36 ran 4,953,282 instructions instead of 4,979,023
(−25,741; −29,068 weighted). printf's own code fell from 100,384 to
62,278. INTEGER costs about 51 instructions a call against the old 59;
most of it is the same for every call.

## Files

- **The name** is an archive name of at most 6 characters, GOST, padded
  with spaces. The mode is `r` or `w`.
- **Lookup:** 76006 in its "descriptor only" mode (77774 = the word at
  76000). It gives the descriptor of the first zone and the length, and it
  too reads the catalog into page 34, so `fopen` reads INPUT's current zone
  ([75211] + [74221]) again afterwards. 76006 leaves a message pointer in
  М1 when the name is missing; М1 is restored, and `fopen` returns NULL.
- **The FILE table:** a FILE is the address of one of the 6-word entries
  of a table on the stack; `FILE` is `int`, and a program never reads the
  words itself. СИАДС keeps only the table's start, ЧФА (75642), and the
  number of entries, ЧФН (75643). ЕФИ (FILES, 75650) makes the table: the
  start-up of a program that calls fopen or tmpfile calls it before main,
  after СПТ's list of free zones, if there is one, as АДСИС's internal
  files have their list there. ЕФИ takes the number from word 4 of the
  program, where the СИ driver puts its option `ФАЙЛЫ N` (doc/driver.md),
  or 3 if that is 0 or not below 01000 (РАSСАL, from ПАСК itself under
  `пас - комп ситран`), and pushes the entries as zeros: 6 words each,
  the stack staying above them. So at most N FILEs are open at once,
  archive files and tmpfiles together; `fopen` and `tmpfile` take the
  first entry whose mode is 0 (ФСВ), `fclose` gives it back, and with
  none free they return NULL. The words, octal bits counted from 1 at the
  right:
  - 0: the Э70 descriptor of the current zone, to write it from page 33
    (to read: + 74361, 0010000000000000). An archive file's is the one
    76006 gave, stepped by 1 a zone; a tmpfile's is 0330000000000 and the
    zone of its current pair.
  - 1: an archive file: bits 15-1 the zones left after the current one,
    bits 30-16 their number at fopen (rewind goes back by the
    difference). A tmpfile: bit 48 set, bits 30-16 its chain's first pair,
    bits 15-1 the current pair (the address of a pair, link and zone, on
    the stack). Bit 48 is how getc, putc and rewind tell them apart.
  - 2: the word in the zone, 0-01777.
  - 3: the byte in the word, 0-5.
  - 4: the mode: 0 free (closed), 1 read, 2 write, 3 written to the end,
    4 read past the end.
  - 5: the word being read or written, its bytes from the left.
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
    writes the last zone. Nothing else writes it: the end of the program
    does not close files, so a written file that is not closed loses its
    last zone and has no end code.
- **tmpfile** takes its zones from the pool of internal zones, as a Pascal
  program's internal files do. The start-up of a program that calls
  tmpfile calls СПТ (74676, through its slot 74036) before main, after
  the globals and the heap: it pushes the list of free zones on the
  stack, pairs (link, zone) for 64 zones from 010:000 (75213-75215),
  their head in 75222, and the stack then stays above them (words 0 and
  1 of its FILE: the FILE table above). At a zone's end putc takes
  a pair from the pool and links it after the current one; getc goes to
  the next pair, or EOF. With the pool empty, tmpfile and putc stop the
  program with ОШ.АДСИС=07 (74323 with М15 7), as АДСИС does for a Pascal
  internal file (74421).
  rewind does fclose's writing (the end code, the last zone), makes the
  first zone current (a tmpfile's first pair; an archive file's word 0
  back by the zones passed, word 1 its count at fopen) and the mode
  reading, and drops page 33 if the file owned it, so that its zone is
  read again. fclose of a tmpfile then gives every pair back to the pool.
  rewind of a FILE not open stops the program with ОШ.АДСИС=00, as
  АДСИС's file error (74662).

## Checks

- tests/c/48_printf covers every conversion with and without a width:
  `*`, `l`, `h`, a precision, `%08o`, 0, 2^40−1 and its negative, `%o` of
  −1, a field too narrow, and an unknown conversion. It also checks that
  register pointers (М5..М7) live across `%d` and `%e`.
- tests/c/47_files writes the archive file ДАН past its first zone
  (`fprintf` with `%d` and a width goes through WI and the shim) and
  reads it back, reads its own source НОВ, and opens a missing name.
  tools/pult.py makes ДАН (2 zones) for every C run.
- tests/c/49_copy copies НОВ into ДАН twenty times with `getc` and `putc`
  alternating, past ДАН's first zone, so page 33 changes hands at every
  character. It then reads the two files side by side and compares them.
