# pult-cc working notes

СИ is a C compiler for ПУЛЬТ, the BESM-6 terminal system documented in
~/git/leobru/re-pult. It is a fork of the Pascal-autocode translator
(~/git/besm6/pasauto-re/pasauto.pas). It keeps that translator's autocode
back end, the АДСИС runtime and the ПАСК driver, and replaces the Pascal front
end with a minimal C front end. The plan and the language decisions are in
doc/design.md.

Write Git commit subjects in the past tense.

## Files

- `cc.pas`: the compiler. Tag `pasauto-92d39cb` is the unmodified import of
  pasauto.pas; the next commit adds pasauto-re's two December fixes.
- `tools/pult.py`: builds the translator and runs programs on private
  volumes. Each run has its own HOME in build/tmp; source disks
  (/usr/local/share/besm6/2248, ~/.besm6/2345) are hashed before and after.
  `run --translator IMG` writes IMG over u40 0101-0114 of a private copy
  of 2248, so `пас` runs that translator.
- `tools/togost.c`: UTF-8 to GOST, copied from pasauto-re.
- `tests/pascal/*.pas`, `tests/c/*.c` with `.expected`: program output
  between the last autocode page header and «ВСЕ СДЕЛАНО.».

## Checks

- `make baseline`: rebuilds tag pasauto-92d39cb and requires that exactly
  the words in tests/baseline-diff.txt differ from 2248:01101-01114: the date
  (00002) and 16 unresolved decompilation differences. It then runs the
  Pascal tests with that image installed on a private 2248.
- `make test`: builds build/cc.img and runs all tests.

## Facts established here

- The installed May translator is 2248:01101-01114; 2148:01101 differs in
  10168 words.
- ЗОНГП needs 015 zones once MAXADR reaches 030000 («В МАССИВЕ НЕ ХВАТАЕТ
  ЗОН» with 014). Build with `зонгп 500300 20` and take the first 014 zones,
  which are what ПАСК loads (pages 0-13).
- pasauto-re's build/verification.json says "identical", but it compared a
  comment-stripped build with its own earlier output, not with 2248.
  Removing the `%` comments changes about 12000 words of the image.
- Packed arrays of boolean and char work with the installed and the rebuilt
  translators (tests/pascal/packtest). pasauto-re's build/packtest.log
  showing `1 1 1 0` / `.ОR51` came from another build.
- `пас нов - па ...` sends the compiler's messages to the printout, which
  dispak `-q` suppresses; pult.py therefore runs dispak without `-q`.
- The translator image is full: 12276 of 12288 words in pages 0-13 are
  nonzero (the installed one also ends at 27777), and MAXADR=30000 is
  exclusive. Every front-end addition must be paid for by removed Pascal
  code (sets, files, `with`, reals, Pascal standard procedures), unless
  the patched ПАСК of phase 3 loads more pages.
