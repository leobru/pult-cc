# Design: СИ, a C compiler for ПУЛЬТ, forked from Pascal-autocode

## Context

ПУЛЬТ has one compiled language: Pascal-autocode (`pasauto.pas`, 5393 lines,
self-compiled under ПУЛЬТ by ПАСК). It emits ITM autocode text, which the AITM
translator assembles. The program is linked against АДСИС at 074000.
`pas2c-metamorph/work.p2c` (9638 lines) is a working C-shaped compiler, but it
targets Dubna object modules and is far too large to port whole.

Goal: a C compiler that runs inside ПУЛЬТ like `пас`. Decisions:
- **Implementation:** a Pascal fork of `pasauto.pas` first. A self-hosted C
  version comes later.
- **Language:** minimal C first.
- **Invocation:** a patched copy of ПАСК on a private volume.
- **Location:** a new repository.

Two limits are fixed: identifiers are at most 6 characters, which fits
pasauto's `alfa` words and its `idTable` hash. Packed arrays are allowed only
for `char`, so the general `bitWidth` packing goes away.

Approach: keep pasauto's back end, which is proven to fit and run in pages 0–13
and match АДСИС and ПАСК. Replace its Pascal front end with a C front end. Port
the grammar ideas from work.p2c (precedence climbing, declarators), not its
code generator.

## Repository: `~/git/leobru/pult-cc`

- `cc.pas`: the compiler, forked from `~/git/besm6/pasauto-re/pasauto.pas`.
  Commit it unchanged first, so that `git diff` shows the fork.
- `tools/ctogost.c`: a fork of `pasauto-re/togost.c` with C mapping (below).
- `tools/build.py`, `tools/runc.py`: private-volume build and run, modeled on
  `pasauto-re/tools/pascomp-private.sh` / `runpas-private.sh` and re-pult's
  `tools/run-dispak.sh` (private HOME, `timeout`, serial runs, source disks
  hashed before and after).
- `tests/NN_name.c` with `.expected` and optional `.diagnostics`, using the
  sidecar convention from pas2c-metamorph.
- `doc/language.md`, `doc/design.md`, `AGENTS.md`, `Makefile`.

## Phase 0: Baseline

1. Import `pasauto.pas` and togost, and adapt `pascomp-private.sh` to build
   on a disposable copy of 2345/2250.
2. `make baseline`: rebuild the imported source (tag `pasauto-92d39cb`)
   under ПУЛЬТ (`пас нов - па зонгп 500300 20`, first 014 zones). Exactly
   the date word and 16 decompilation differences listed in
   `tests/baseline-diff.txt` may differ from 2248:01101–01114. (pasauto-re's
   «identical» `verification.json` compared against its own build.)
3. Size budget: the image fills pages 0–13 (12276 of 12288 words nonzero),
   so there is no headroom. The C front end must fit in the space freed by
   removed Pascal features. Otherwise the patched ПАСК (phase 3) must also
   load page 14 and beyond, and the compiler's heap must move up. Every
   build prints MAXADR.
4. `tests/pascal/packtest`: packed boolean and char arrays work with the
   installed and rebuilt translators (`1 0 1 0`, `АВZ`).

## Phase 0.5: Test path before `си` exists

- A separate **build volume** keeps the real Pascal translator in u40
  0101–0114. `cc.pas` is compiled there and saved with `зонгп`.
- A disposable **test volume** gets that image over u40 0101–0114, so `пас
  NAME` compiles C. Every Phase 2 slice therefore runs end to end from the
  start. Phase 3 only adds the `си` name and the separate zones.

## Phase 1: Language definition (`doc/language.md`)

Minimal C:
- **Types:**
  - `int`: one 48-bit word.
  - `char`: one GOST code. A scalar `char` takes a whole word.
  - `char a[N]`: the only packed type, 6 per word, reusing pasauto's
    packed char element code (verified by packtest).
  - Pointers to word types are word addresses.
  - `char *` is a byte index (word×6+k), as in P2C.
  - Arrays, `struct` (word-aligned fields; bit fields were added later,
    see doc/language.md) and `typedef`.
  - `float`, `unsigned`, `union`, `enum`, sets, nested functions and
    function pointers are deferred.
- **Identifiers:** a letter, then letters and digits. Every GOST letter is
  allowed: Cyrillic, and the Latin A–Z codes, including those without a
  Cyrillic look-alike (D, F, G, I, J, L, N, Q, R, S, U, V, W, Z). GOST has
  one case, and look-alikes share codes, so `Foo`, `foo` and `FОО` are the
  same identifier. Longer identifiers are silently truncated to 6
  characters, as in the Pascal compiler.
- **Characters and strings:**
  - GOST code 0 is the digit `0`, so NUL cannot end strings.
  - The string terminator is 0377, which already ends text in the
    formatter (76727).
  - `'\0'` means that terminator. A `char` is false only when it equals the
    terminator, so the code generator compares with that code, not with 0.
  - Character literals are GOST codes. Digits are contiguous, so `c - '0'`
    works. Letters are not (A=040, B=042, C=061), so range tests need
    library predicates (`isdig`, `isalph`).
- **Statements:** `if`/`else`, `while`, `do`, `for`, `break`, `continue`,
  `return`, `switch`/`case`/`default` (reusing pasauto's `doCase` table
  generation), `{}` blocks. `goto` is deferred.
- **Expressions:**
  - full C precedence, `=` and compound assignment as expressions, `++`/`--`;
  - `&&`, `||`, `?:`, relational operators;
  - `& | ^ ~` on ЛУ/ЛС/СР, `<< >>`, `* / %`;
  - unary `& * -  !`, `[]`, `.`, `->`, calls, `sizeof` in words.
- **Program:** global and local variables, functions with value parameters,
  prototypes, and `main()` as the entry. Global scalar and string
  initializers only.
- **Built-ins** over the АДСИС vector (doc/adsis.md in re-pult): `putchar`,
  `puts`, `printi(int)` (decimal through the WI/OWI entry) and `exit`.
- **Character set:** what the lexer reads is what can be typed at a ПУЛЬТ
  terminal, so the spelling is defined as GOST and ctogost only maps ASCII
  to it.
  - In togost, `{` maps to 0125, the same code as `\`, and `}` maps to 017,
    a space.
  - `{` and `}` are written `_(` and `_)`, pasauto's own convention. They are
    the only block delimiters.
  - The escape character inside literals is `≡` (0125), which is also the
    `\` that a user types.
  - `^`, `~`, `%`, `!`, `|` and `&` already have distinct codes (0115, 0123,
    0126, 0133, 0120, 0121). 0133 only matters on output, where the
    formatter prints `!` as `.I` without a terminal (not in ПУЛЬТ, a
    dialogue task: AGENTS.md).
  - One lexer test covers every operator and digraph.

## Phase 2: Restructure the fork

Keep, with only renames and dead-code removal:
- Output: `putSep`, `putInsn`, `putIarg`, `putAlign`, `align`, `metka`,
  `dump`, `cmd`, `P4511` and `L4225` (prologue and epilogue).
- Instruction lists and operand forms: `mkInst`, `form1`, `form2`, `load`,
  `store`, `apply`, `append`, `appInst`, `condJump`, and the jump-table core
  of `doCase`.
- Symbol table: the `ident` record, `idTable`/`idTabA`, `trim`, `preDecl` and
  `declConst`.
- Constant pool: `putConst`, `dumpConst`, `poolIdx`.
- Source input: `openFile`/`readZone`/`closeFile`, which give the ПАСК text
  interface and includes.
- Diagnostics: `prErr`, `error`, `fatal`, `errMsg`.
- Main program tail: the banner (change it to `СИ-АВТОКОД`), the
  `Н;66005,Е;` terminator expected by ПАСК, and `mapia(poolIdx+1…)`.

Remove: Pascal sets, files and `with`, real arithmetic (for now), `bitWidth`
packing other than `char`, and Pascal-only standard procedures in `declStFun`
/ `standProc`.

Replace (the main work):
- `getT`: C tokens, multi-character operators, `'c'` and `"str"` with escapes
  (reusing `escChar`), `/* */` comments, and the `_(`/`_)` digraphs.
  Identifiers keep pasauto's truncation to 6 characters. Reserved words are matched as `alfa` constants, as
  pasauto already does (`functi`, `proced`).
- `parseType`/`doFields`: C declaration specifiers plus a small declarator
  parser (`*`, `[N]`, `(params)`). Follow `readDeclaratorCore`/`parseDclAt`
  in `work.p2c:5702–5812`, simplified: no function-pointer declarators yet.
- `doExpr`/`sexpr`/`term`/`factor`/`LValue`: replace them with
  precedence-climbing `expr(minPrec)`, modeled on `work.p2c` `parsePrc`/
  `bldByPrc` (7171–7338) and its `prec*` table. Each node is lowered at once
  into pasauto's `expr` record through the existing `apply`/`load`/`store`.
  pasauto does not build trees, so keep its one-pass style. `&&`, `||` and
  `?:` use `condJump` with labels from `metka`.
- `doStmt`: C statements. `break`/`continue` use a small stack of labels.
- `programme`/`header`/`params`: a translation unit of external
  declarations. Each function becomes a routine at level 2 (no nesting), and
  `main` becomes the program body.
- `char *` and packed `char` arrays: reuse pasauto's packed char element
  load and store (around `pasauto.pas:3245–3337`) and extend it to byte
  pointers. Test bytes 0 and 5, and stores that must leave their neighbours
  unchanged.

Work in small vertical slices. Each slice ends with a test that compiles and
runs under ПУЛЬТ:
1. `int main() { putchar('A'); }`
2. locals, arithmetic, `printi`
3. `if`/`while`/`for`
4. functions and recursion
5. arrays and pointers
6. `char` arrays and strings with `puts`
7. structs and `->`
8. `switch`
9. globals and initializers
10. diagnostics

## Phase 3: Driver `СИ` (done)

Done without touching any volume: `си` is an archive file. See
doc/driver.md.

- БАВТ runs an archive file named like the command if its word 7 has the
  `:::` signature. ПАСК (2248:01050) has it and relocates itself to page 33,
  so a copy of ПАСК in the archive runs as `си`.
- ПАСК's option `комп NAME` already loads the translator from an archive
  file. The copy (tools/mksi.py, then 9 words) makes `комп СИТРАН` the default:
  descriptor 01144-01145 becomes СИТРАН / 0, and a hook in the free area
  at 01700 looks the name up through ПАСК's own filenm when no `комп` was
  given.
- СИТРАН is the 7-zone C translator image. Everything else (options, ЗОНГП,
  running the program, the autocode error message) is ПАСК's.
- The fallbacks considered (free u40 zones on a patched volume, reusing the
  БАВТ `демос`/`энт` entries) were not needed.

## Phase 4 (later): self-hosting in C

Once the language grows enough (unions or word casts, `code()`-style inline
autocode, external routines), translate `cc.pas` into its own C subset. Then
reach a fixpoint under ПУЛЬТ: the C-built compiler and the Pascal-built
compiler produce identical autocode for the test suite, and then identical
images of themselves. The inventory of what that needs, and the order
of work, is in [selfhost.md](selfhost.md).

Requirements for that rewrite (December 2026):
- A C-style way to switch the encoding of character and string literals,
  replacing Pascal-autocode's `(*=a0*)`/`(*=a1*)`: a pseudo-comment as in
  Pascal or a `#pragma`, whichever is cheaper to parse, supporting GOST,
  ITM and ISO/KOI-7 (dropped later).
- `printf`, eventually, from a C-targeted АДСИС page, which should also
  support overlays (LOAD/UNLOAD). The page is there, with printf and files
  (СИАДС, doc/runtime.md, December 2026); overlays are not.

## Critical files

- `~/git/besm6/pasauto-re/pasauto.pas`: base of `cc.pas`. Back-end ranges:
  341–590, 783–870, 1953–2469, 4166–4726 (case), 4769–4987.
  Front-end ranges to replace: 871–1387, 1388–1952, 2470–3671, 3672–4165 and
  4727–4768, plus the `programme` body at 5000–5378.
- `~/git/besm6/pasauto-re/togost.c`, `tools/pascomp-private.sh`,
  `tools/runpas-private.sh`, `paskal.b6`.
- `~/git/leobru/pas2c-metamorph/work.p2c`: grammar reference (prec table
  near line 27, the lexer at 1430–1875, declarators at 5702–5905, the
  expression parser at 6564–7374, statements at 7389–7908). Also its
  `tests/` for test ideas; rename the identifiers to at most 6 characters.
- re-pult: `doc/adsis.md` (runtime entries), `doc/bavt.md`,
  `tools/patchvol.py`, `tools/run-dispak.sh`, `tools/probe.sh`.

## Verification

- `make baseline`: the unmodified import rebuilds the May translator except for the pinned words.
- `make test`: for each `tests/*.c`, ctogost writes the source to a
  disposable archive copy and runs `си NAME` (with `пас NAME` before Phase 3),
  under dispak (`--725`,
  `timeout`, private HOME). Output is compared with `.expected`; for
  `.diagnostics`, every line must appear in the compiler's messages. Runs are
  serial.
- Each build reports MAXADR and the last nonzero word against the 014-zone (pages 0–13) limit.
- Regression guard: hashes of 2148, 2248, 2250 and 2345 are unchanged after
  every run.
- Manual check: an interactive ПУЛЬТ session (`арх`, `з` of a C source, `си
  NAME`) runs a small program, documented in `doc/session.md`.
