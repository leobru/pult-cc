# The `си` command

`си NAME [options]` compiles and runs the C source in archive file NAME,
exactly as `пас NAME [options]` does for Pascal-autocode. It needs these files
in the current archive:

| file | zones | contents |
|---|---|---|
| СИ | 1 | the driver: a copy of ПАСК (2248:01050) with 40 words changed, build/si.img |
| СИТРАН | 7 (December 2026; grows with cc.pas) | the C translator, the image of cc.pas, build/cc.img |
| СИПРЕП | 2 | the preprocessor, build/siprep.img; only for sources with directives |
| СИАДС | 1 | the СИ runtime, build/siads.img (doc/runtime.md); programs that call printf or the file functions read it, and so does a СИТРАН built from cc.c, which prints with printf |

No system volume is changed, so `пас` and every other command stay as
they are.

## How it works

A name that neither НАБЛ, ПУСК nor БАВТ knows is looked up in the archive
catalog (re-pult doc/bavt.md, «Выполнение программы из архива»). БАВТ loads
the file into page 0 and enters word 7 if the low 24 bits of that word are
`:::` (0x3a3a3a). ПАСК already qualifies: its word 7 is
`уиа (6); уиа 35072(3)`, and that start copies the zone into page 33 with
Э75 and continues as ПАСК does when ПУЛЬТ loads it itself. The command
line is parsed again by ПАСК, so the command word does not matter.

ПАСК reads the translator through its descriptor pascmp (01144: name,
НУЗЗЗЗ, length; КВСЕ, 400101, 014 in ПАСК). Its option `комп NAME`
replaces the descriptor with the archive entry of NAME (filenm, 00273, the
same lookup as for source files). СИ makes `комп СИТРАН` the default
(tools/mksi.py, addresses within the zone, code at 066000 with М6 = 066000):

| address | ПАСК | СИ |
|---|---|---|
| 00472 (rdpasc) | `сч 1116(6); по 526(6)` | `пб 1700(6)` |
| 00137 | `уиа 5(1); пб 1022(6)` | `пб 1742(6)`: the option ФАЙЛЫ |
| 00656 | `сч 1243(6); зп 4` | `сч 1747(6); зп 4`: the number of FILEs in word 4 |
| 01144 | КВСЕ | СИТРАН |
| 01145 | 400101 | 0: not looked up |
| 01700-01705 | zero (`пам 310`) | hook, below |
| 01706-01741 | zero | the preprocessor (below) |
| 01742-01747 | zero | the option ФАЙЛЫ (below) |

ПАСК puts the signature РАSСАL in word 4 of the program before it starts it.
СБОЙ reads it on a crash and walks the stack as Pascal frames, printing
each as «БЕЗ РМД» for a СИ program, whose frames are not Pascal's. Without
the signature it prints the АВОСТ alone. СИ puts there the number of FILEs
instead.

## The option ФАЙЛЫ

`си NAME - файлы N` gives the program N FILEs (doc/runtime.md, "Files"),
which are 3 without it. N is octal, as every number in a ПУЛЬТ command
(`файлы 12` is 10 FILEs), and below 01000. ПАСК's options are a table of
words and handlers at 00153-00236, ended by a zero word, with no room
left; its search ends at 00137, "no such option", which now goes to
01742 first:

```
01742  сч 32(6)    ; нтж 1746(6)   the option word is ФАЙЛЫ?
01743  пе 1745(6)  ; уиа 1747(1)   yes: the number goes to 01747
01744  пб 247(6)                   ПАСК's handler of a number (ТЕЛЕ, ПЕЧ, ЛИСТ)
01745  уиа 5(1)    ; пб 1022(6)    no: error 5, as ПАСК did
01746  ФАЙЛЫ
01747  0, or N
```

00247 takes the next word of the command (ПУЛЬТ's scanner has made it an
integer, its kind 2), adds М6 to М1 and stores it there; anything else
is ПАСК's error 6. At 00656, where ПАСК wrote РАSСАL, 01747 goes to word 4
of the program, where СИАДС's ЕФИ reads it. tests/c/77_nfiles gives the
option through 77_nfiles.options.

```
01700  сч 1116(6)  ; по 526(6)     no translation (нтп): skip, as ПАСК did
01701  сч 1145(6)  ; пе 473(6)     НУЗЗЗЗ set by комп: no lookup
01702  сч 1144(6)  ; зп 32(6)      CMD := СИТРАН
01703  мода (6)    ; уиа 1144(4)   descriptor to fill
01704  мода (6)    ; уиа 473(3)    filenm returns to 00473
01705  пб 273(6)                   filenm
```

filenm stores the file's НУЗЗЗЗ and true length in the descriptor, so the
translator is read with its own length. If СИТРАН is missing, filenm prints
the archive's message «СИТРАН!» and returns to ПУЛЬТ. `си NAME - комп X`
still takes the translator from file X.

## The preprocessor

СИПРЕП (cpp.c, 2 zones, build/siprep.img) is a separate program, run only for
a source that has a directive:

```
си нов → СИТРАН ─ no # ──────────────→ autocode, as before
            └ # → 01706 → СИПРЕП: НОВ → МБ25 → 00472 → СИТРАН: МБ25 → autocode
```

- **The request.** СИТРАН reads the source as always. At a line that starts
  with `#` (`≠`, 034) it drops the autocode written so far, does what
  АДСИС does at the end of a program (74124: page 33 back from drum 17:37,
  М6 = 066000, М10 = 056000) and jumps to 067706. Stock ПАСК has a zero
  there: error ЛЕКС=10. The second run prints «ПРЕПРОЦЕССОР: 0 ОШИБОК»
  in the place of «СИ-АВТОКОД 0.1»: the driver's word 01120, still in page
  33 when СИТРАН starts, is then 0250000 (drum 25).
- **01706-01732** of the driver look СИПРЕП up (filenm prints «СИПРЕП!» if
  it is not in the archive), load it as 00473 loads the translator, set
  OUTPUT to drum 25 (040 zones from 0) for it alone, and set the source
  (01120, 01121) to drum 25 for what follows. Word 6 is 00472, so СИПРЕП's
  end starts СИТРАН (or the `комп` translator) again.
- **Drum 25** is free: 17:37 holds the driver; 20 and 21 are АИТМ's memory;
  the autocode goes to 23:0-24:14; 26 is INPUT of the user's program; 27 has
  БУФ and the resident pages.
- **Line marks.** The text starts with `#1`; `#12 NAME` says that the next
  line is line 12 of the included file NAME (no name: of the source).
  СИТРАН's messages then have `.ФАЙЛ=NAME` after `СТР.=`. A line of the
  source is a line of the text, and a mark is written only after a skipped
  group and at the ends of a file. СИТРАН never asks twice.
- СИПРЕП needs СИАДС in the archive (printf, fopen).
- **Cost:** on cc.c with one directive (98K characters) СИПРЕП takes 6.8M
  instructions, against СИТРАН's 29.5M. Without a directive СИТРАН
  takes 0.2% more than before the marks.

How it works inside: cpp.c. After v7besm's cmd/cpp, but a name is one word,
and in the place of its buffer with text pushed back there is a stack of the
texts being read. Arguments are expanded before they are put in, and a name
met inside its own expansion is marked and never expanded later, as C says.
`make checkcpp` compares the output with b6cpp's and `gcc -E`'s, on
tests/c/60_cpp.c and on random macros. In many of the random sources b6cpp
differs from gcc: it does not keep that mark. СИПРЕП agrees with gcc.

## Installing

СИТРАН can be made inside ПУЛЬТ from the source of the compiler, here in
archive file НОВ:

```
з ситран(10)
пас нов - па зонгп ситран
```

Allocate as many zones as `пас` reports for ЗОНГП, in octal like every
number СЛУЖ reads (8 zones are `(10)`; МАХАDR/02000 + 1;
too few gives «В МАССИВЕ НЕ ХВАТАЕТ ЗОН»). ЗОНГП writes the compiled
translator into the file («НА БОБ ... ЗАПИСЬ
0010 ЗОН С ... ЗОНЫ(СИТРАН)»). СИ has no such path: it is written into a
one-zone archive file from build/si.img (tools/pult.py uses besmtool,
which writes words with the instruction tag, as on the system volumes).

## Checks

- `make test` runs every tests/c program through `си нов` with СИ and
  СИТРАН in a fresh archive.
- `make checkdriver` (tests/driver.py): `си нов` without СИТРАН prints
  «СИТРАН!»; `си нов - комп АА` uses file АА; `пас нов - комп ситран`
  compiles C with the unmodified ПАСК; the СИТРАН written by
  `зонгп ситран` equals build/cc.img except the date; a source with a
  directive under `си` and `комп АА`, without СИПРЕП, and under stock ПАСК.
