# The `си` command

`си NAME [options]` compiles and runs the C source in archive file NAME,
exactly as `пас NAME [options]` does for Pascal-autocode. It needs these files
in the current archive:

| file | zones | contents |
|---|---|---|
| СИ | 1 | the driver: a copy of ПАСК (2248:01050) with 9 words changed, build/si.img |
| СИТРАН | 7 (December 2026; grows with cc.pas) | the C translator, the image of cc.pas, build/cc.img |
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
| 01144 | КВСЕ | СИТРАН |
| 01145 | 400101 | 0: not looked up |
| 01700-01705 | zero (`пам 310`) | hook, below |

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
  `зонгп ситран` equals build/cc.img except the date.
