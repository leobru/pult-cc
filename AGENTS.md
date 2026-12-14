# pult-cc working notes

СИ is a C compiler for ПУЛЬТ, the BESM-6 terminal system documented in
~/git/leobru/re-pult. It is a fork of the Pascal-autocode translator
(~/git/besm6/pasauto-re/pasauto.pas). It keeps that translator's autocode
back end, the АДСИС runtime and the ПАСК driver, and replaces the Pascal front
end with a minimal C front end. The plan and the language decisions are in
doc/design.md.

Write Git commit subjects in the past tense.

## Files

- `cc.pas`: the C compiler, written in Pascal-autocode and built by the
  installed translator. Tag `pasauto-92d39cb` is the unmodified import of
  pasauto.pas. The Pascal front end has been replaced; the back end
  (instruction lists, `form1`/`form2`, `load`/`store`/`apply`, `dump`,
  `L4225` prologues, the constant pool) is kept verbatim. The language is
  described in doc/language.md.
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
  (00002), the two binary patches and 14 unresolved differences.
- `make test`: builds build/cc.img; runs tests/c with it and tests/pascal
  with the installed translator.
- `/*=L*/` at the start of a C source requests the autocode listing
  (`tools/pult.py run --raw`).

## Facts established here

- The installed May translator is 2248:01101-01114; 2148:01101 differs in
  10168 words.
- ЗОНГП needs 015 zones once MAXADR reaches 030000 («В МАССИВЕ НЕ ХВАТАЕТ
  ЗОН» with 014). Build with `зонгп 500300 20` and take the first 014 zones,
  which are what ПАСК loads (pages 0-13).
- pasauto-re's build/verification.json says "identical", but it compared
  its build of build/pasauto-stripped.pas (a trimmed source, which differs
  from pasauto.pas beyond comments) with its own earlier output
  (build/compiler.bin), not with 2248.
- The installed translator carries post-compilation binary patches. At
  16152 and 16163 (mkElem/mkRng in doSet) it has 00000000 where the
  compiler emits the empty-set load `СЧ ,`, so the set constructor starts
  from `bits`, which `bits := bits` left in A. Without this, a compiler
  built from the decompiled source loses set elements, and the compiler it
  builds from itself rejects its own first line. (cc.pas fixed this as
  `bits := bits + [x]` while it was still Pascal.) The tag keeps the
  original text, and the difference stays in tests/baseline-diff.txt. The other differences
  (padding shifts, `сч 0` against `сч 12`, `мода 0`) did not change the
  compiler's output in a one-word bisection. tests/pascal/sets fails
  (prints only 47) with the tag's image.
- Pascal-autocode never packs arrays (`_packed` only affects files), so
  tests/pascal/packtest passes trivially. pasauto-re's build/packtest.log
  showing `1 1 1 0` / `.ОR51` came from another build. C char arrays are
  packed by СИ itself (ЛБ/ЗБ, doc/language.md).
- `пас нов - па ...` sends the compiler's messages to the printout, which
  dispak `-q` suppresses; pult.py therefore runs dispak without `-q`.
- The C translator image is about 7 zones (MAXADR ~14000 of the 014
  zones ПАСК loads). The build's "last nonzero word" includes leftover data
  of the seed 2345 beyond the saved zones and measures nothing.
- Pascal-autocode never packs arrays (`_packed` only affects files), so
  tests/pascal/packtest passes trivially. pasauto-re's build/packtest.log
  showing `1 1 1 0` / `.ОR51` came from another build. C char arrays are
  packed by СИ itself (ЛБ/ЗБ, doc/language.md).
- `пас нов - па ...` sends the compiler's messages to the printout, which
  dispak `-q` suppresses; pult.py therefore runs dispak without `-q`.
- The translator image is full. The build prints MAXADR: 27777 for the
  tag, 30000 for the December fixes alone (ЗОНГП then wants 015 zones,
  and ПАСК loads only 014), and 27776 for the current cc.pas. MAXADR
  appears to be inclusive. Word 27777 is nonzero in every build, and the 12
  zero words inside the image are padding, not free space. Every
  front-end addition must be paid for by removed Pascal code (sets, files,
  `with`, reals, Pascal standard procedures), unless the patched ПАСК of
  phase 3 loads more pages.

## Writing cc.pas

- Identifiers are significant to 6 characters and case-insensitive: a local
  `t`, `f` or `o` hides the constants `T`, `F`, `O`.
- Keep `(*=c+*)` in routine bodies: under `c-` a record assignment copies
  one word only. Use `(*=c-*)` around single statements that mix types.
- String literals in code are ITM under `(*=a0*)` (autocode output) and GOST
  under `(*=a1*)` (compared with the input). Characters compared with the
  input are constants declared under `a1`. An `alfa` literal has at most 6
  characters; longer text goes through `write`.
- The source must not contain `{` or `}`, even in comments: togost has
  no mapping for them.
- `code(...)` blocks address frames by nesting level (`4СЧ3` in `getId`), so
  keep those routines at the same depth.
- The level-1 frame (C globals) lies where the translator was, so the
  program prologue clears it (a `15КЦ` loop from 1:12).
- Output is line-buffered by АДСИС and printed only by `РR`; C `putchar('\n')`
  calls `РR`, and the program epilogue flushes a pending line (1:12 holds
  the last character written).
