# pult-cc working notes

СИ is a C compiler for ПУЛЬТ, the BESM-6 terminal system documented in
~/git/leobru/re-pult. It is a fork of the Pascal-autocode translator
(~/git/besm6/pasauto-re/pasauto.pas). It keeps that translator's autocode
back end, the АДСИС runtime and the ПАСК driver, and replaces the Pascal front
end with a minimal C front end. The plan and the language decisions are in
doc/design.md; the `си` command (a patched ПАСК in the archive) in
doc/driver.md.

Write Git commit subjects in the past tense.

## Files

- `cc.pas`: the C compiler, written in Pascal-autocode and built by the
  installed translator. Tag `pasauto-92d39cb` is the unmodified import of
  pasauto.pas. The Pascal front end has been replaced; the back end
  (instruction lists, `form1`/`form2`, `load`/`store`/`apply`, `dump`,
  `L4225` prologues, the constant pool) is kept verbatim. The language is
  described in doc/language.md.
- `tools/pult.py`: builds the translator and runs programs on private
  volumes. Each run has its own HOME in build/tmp; /usr/local/share/besm6/2248
  is hashed before and after. The user's volume 2345 (unit 050: the archive
  with НОВ, СИ, СИТРАН, СИАДС, СИПРЕП, and ЗОНГП's zones from 0300) starts
  zeroed, since every run makes all of it (PULTCC_2345: another to copy).
  A .c source is run with `си нов`: the archive also gets СИ (build/si.img)
  and СИТРАН (build/cc.img, or `--cc IMG`). For a .pas source,
  `--translator IMG` writes IMG over u40 0101- of a private copy of 2248,
  so `пас` runs that translator.
- `tools/mksi.py`: makes build/si.img, the СИ driver, from 2248:01050
  (ПАСК), checking each old word (doc/driver.md).
- `tools/togost.c`: UTF-8 to GOST, copied from pasauto-re.
- `ccidioms.c`: functions of cc.c written in C idioms (chained
  assignments, ?:, a constant per branch to putchar), which tools/ccfix.py
  puts in place of p2c's translation of the same function. Don't bend
  cc.pas to suit the C translation; write the C version here. Each carries
  the CRC-32 of p2c's text of the function (`tools/ccfix.py --crc NAME`),
  and ccfix stops when cc.pas has changed it.
- `pc.c`: КВСЕ, the Pascal-autocode translator, in СИ (doc/pascal.md):
  made once from pasauto.pas by `tools/p2c.py --generic` and by hand, and
  the master text since. build/pc.img (built by build/cc-c.img, for its
  heap) compiles Pascal programs into the same words as КВСЕ
  (`make checkpas`, tests/pascmp.py, tests/pascmp/*.pas).
- `cpp.c`: СИПРЕП, the preprocessor, a program of its own in СИ
  (doc/driver.md, "The preprocessor"). СИТРАН calls for it at the first line
  that starts with `#`, through the driver's 01706. It cannot use directives
  itself. `tests/cppcmp.py` (`make checkcpp`) compares it with v7besm's
  b6cpp and gcc. The headers of tests/c/X.c are tests/c/X.inc/*.h.
- `doc/todo.md`: the language features still to port from ccom.
- `siads.itm`, `tools/mkrt.py`: СИАДС, the СИ variant of АДСИС
  (doc/runtime.md): printf and files in ITM autocode, put in the place of
  АДСИС's Pascal-only parts. mkrt.py translates it with the 2148 АИТМ,
  checks that every word lies in a freed range, and writes build/siads.img,
  the archive file СИАДС (runs of words), which a program that calls the
  runtime copies into page 36 at its start. ITM autocode takes no spaces
  in a statement; mkrt.py removes them, and `%` comments. `mkrt.py --refs`
  lists the words of АДСИС, СБОЙ and ПАСК that refer to the freed ranges
  (doc/runtime.md names the hits that are data); run it after changing
  FREE.
  mkrt.py's job enters АИТМ with the text in memory from 07000 (cell 3 =
  06776 + N, re-aitm tools/itmdeck.py), so the translator copies any
  length of text to the drum. With the usual entry (text at 020000, one
  Э70 to drum 23 zone 0) only 02000 words got there: past some 6100
  characters the text wrapped round, and АИТМ's errors (02, 06, 40, 41)
  looked like limits of its own, which it does not have.
- A `write` of several arguments in cc.pas is one call: p2c makes it a
  printf (literals in the format, `x:0` %d, a char %c, a string %s; in an
  ITM literal the conversions are octal escapes, since СИАДС reads them in
  GOST), or one putstr when all are literals (split at 400 characters);
  `if c then x := a else x := b` (and else-if chains of the same x, with
  no call in x) becomes `x = c ? a : b;` with one store: 25 words of cc.c
  on 2026-12-21; a `writeln` of literals is one puts, as in C; literal text of 2 to 6
  characters is one word for `ГГ` (a load and a
  call instead of putstr's 1.5 words and its string), unless it holds a
  line end or starts with code 0, which ГГ would drop.
  So cc.c calls the runtime, and the C-built translator loads СИАДС. On
  cc.c on 2026-12-18 that cost 72K instructions (0.24%), 100K of them in
  printf; printf after pas2c's (a byte cursor, `%d` and `%e` through
  АДСИС's writers, a shim at 74715 for files) and INTEGER rewritten with
  a reciprocal multiply took 26K off that. ccfix breaks lines of cc.c longer than 500 characters at a space
  outside literals; keep cc.pas's lines under 512 too.
- A constant in an expression is the address of its pool word (cnst puts
  it there at once), so every fold left a pool word of its result: `1+1+
  ...+1` filled the pool's 4096 words at about 4090 terms (ОШ.SУS=23).
  cmpC (2026-12-22): when a constant's evaluation ends, in doExpr and after
  each fold in binRest, the pool goes back to its size when that
  evaluation began (binRest's m, its left operand's), and the value is
  looked for below it or put just after it: nothing it added can be in an
  instruction, since a constant has no list. Strings stay. On cc.c 12
  pool words fewer, for 22 of code.
- `% static in F` after a level-1 declaration of cc.pas makes p2c declare
  it a `static` of routine F; `tools/globuse.py` lists the globals of cc.c
  that one function alone uses. A static's words come after all the
  globals, past 07777, so a scalar used often costs an `ИА` at each use
  (stM, stA, stLog of dump: 28 words, 11K instructions); only arrays are
  moved.
- `tools/modprobe.py TEXT.itm [--lib VOL] [--zagr IMG]` (tests/modprobe):
  AITM's module library inside ПУЛЬТ. A fake СИТРАН prints TEXT; the job
  mounts VOL on unit 067. On 2026-12-22 ПАСК's АИТМ (2248:01007-01013)
  stored modules with key `РАНГК,ИМЯ!`, and re-aitm's zagr linked them and
  stored the program (`РАГК,ПРОГ:ГЛАВ(ПРОБ)!`, «ЗАГР: ЗАПИСАНО ПРОГ»). This
  АИТМ reads the linking loader from drum unit 010 zone 014
  (0010000000100014), where nothing is (АВОСТ 024), not from physical drum
  21 as re-aitm's 0406-0414 copy; the fake translator writes zagr there
  first. pult.b6 orders no unit 067, but that is only our launcher: each
  user could start ПУЛЬТ with the volumes they wanted, 067 included, so a
  library on 067 needs no workaround. ПАСК still says «БЫЛИ
  ОШИБКИ В АВТОКОД ПРОГРАММЕ», since М3 is not 66005 after ЗАВЕР.
- `tools/adscov.py COV... [--free RANGES]`: the words of page 36 that ran,
  from dispak --coverage maps (how the freed ranges were found).
- `tests/pascal/*.pas`, `tests/c/*.c` with `.expected` (and `.input`: the
  lines the program reads from the terminal by bind; `.options`: the
  command's options, as `- файлы 12`): program output
  between the last autocode page header and «ВСЕ СДЕЛАНО.».

## Checks

- `tools/check.sh [TEST ...]`: make test with both compilers, checkself's
  self-compile, checkdriver and checkcapacity at once, and ccdiff on the
  tests named; logs in build/check/.

- `make baseline`: rebuilds tag pasauto-92d39cb and requires that exactly
  the words in tests/baseline-diff.txt differ from 2248:01101-01114: the date
  (00002), the two binary patches and 14 unresolved differences.
- `make test`: builds build/cc.img and build/si.img; runs tests/c through
  `си` and tests/pascal with the installed translator.
- `make checkpas`: pc.img against КВСЕ on Pascal programs, image by
  image, and on pasauto.pas itself (build/baseline.img).
- `make checkdriver`: the `си` driver's error and `комп` paths, and
  building СИТРАН with `зонгп ситран` inside ПУЛЬТ (tests/driver.py).
- `/*=L*/` at the start of a C source requests the autocode listing
  (`tools/pult.py run --raw`).

## Facts established here

- The installed May translator is 2248:01101-01114; 2148:01101 differs in
  10168 words.
- ЗОНГП needs 015 zones once MAXADR reaches 030000 («В МАССИВЕ НЕ ХВАТАЕТ
  ЗОН» with 014). Build with `зонгп 500300 20` and keep the zones ЗОНГП
  reports (at most 014, what ПАСК loads into pages 0-13).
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
  dispak `-q` suppresses; pult.py therefore runs dispak with `-p`, which
  a dialogue task needs, and `-x` (Э64 natively), so that the printout
  comes after the session, not among the terminal's lines; `pult.py build`
  goes without `-x`, so the compiler's messages show where they come.
- ПУЛЬТ is a dialogue task: pult.b6's passport has `тел`. Without it
  dispak answers СБОЙ's question for the terminal (Э71 of all ones) with
  0, 76413 stays 0, and the terminal formatter keeps its first table:
  `!` as `.I`, `;` as `.,`, `∨` as `.ОR`, 65 characters a line. With a
  terminal (012) `!` and `;` print as themselves, the other prefixes are
  `_` (`_ОR`), and a line has 79 characters (re-pult doc/sboy.md, «Печать
  и терминал»). The program's output then follows the translator's
  banner (`СИ-АВТОКОД 0.1`, and СИПРЕП's «ПРЕПРОЦЕССОР: 0 ОШИБОК» if it
  ran) on the terminal, up to «ВСЕ СДЕЛАНО.» or ПУЛЬТ's prompt `-`.
- MAXADR (apparently inclusive): 27777 for the Pascal tag, which fills
  all 014 zones; 30000 with the December fixes alone (ЗОНГП then wants 015).
- The C translator is 7 zones (MAXADR 14164 of the 014 zones ПАСК can
  load); only those zones are saved and put into СИТРАН. ПАСК reads as many
  zones as the descriptor (or the archive entry) gives, so the rest of
  pages 0-13 is free for the compiler's data.
- ПАСК runs from an archive as it is: word 7 carries the `:::` signature
  that БАВТ checks, and its start copies the zone into page 33 with Э75.
  Its option `комп NAME` reads the translator from archive file NAME, so
  `пас нов - комп ситран` compiles C on the stock 2248.
- An archive needs its length in `арх NAME,U,Z,LEN`; without it every `з`
  answers «АРХИВ ПЕРЕПОЛНЕН».
- besmtool write gives words the instruction tag (1), as on the system
  volumes, so images written with it run.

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
  no mapping for them, nor for `…`.
- A record constructor keeps its target's address in М11 while it stores
  the elements, and does not save it across a call in an element. A called
  function that runs a constructor of its own reloads М11, so the stores
  after the call land in that function's record:
  `e := [ek3, O, O, mkPtr(mkFunT(fi)), _NIL, 0]` wrote ty, in and inv
  into mkFunT's type record, and the compiler jumped into data. Pascal-
  Монитор has the same bug (`e := [3, 0, inner(7), 5]` with `q@ := [v, 1,
  nil]` in inner gives e.iv = 0). Compute such elements into variables
  first.
- A routine nested in another in cc.c (but programme, below) goes to file
  scope unless it uses its parent's variables (2026-12-22): 12 of 18 went
  out, 8 words smaller. p2c's KEEP leaves the other six nested (chain,
  readTg, the two addInst, put1, addVar): at file scope each took its
  parent's variables as var parameters, or as file statics (SHARED, now
  empty), 22 to 40 words each, 29 words more for all with statics, and
  k9. p2c finds what a nested routine uses in a first pass (closed over
  the siblings it calls) and passes it at every call (`extra`); OWN lists
  the parent's variables a moved routine writes before reading and the
  parent does not read after the call, its own locals there (init's i,
  getT's m and c, bValue's c). `P2C_KEEP=a,b` replaces KEEP, to measure.
  Two moved routines of one name get fresh names.
- In cc.c nothing is nested in `programme` (p2c's `hoisted`, 2026-12-22):
  its locals and parameters are the fields of the global `struct pstate
  pg`, declared before the other globals for short addresses, its routines
  and their prototypes are at file scope, and `programme` is a wrapper
  around `pgbody`. For a C function (called from funDef, `level > '1'`) it
  keeps its caller's `pg.s` in a local, `struct psave`, by two struct
  copies (loops of 3 instructions a word, below); not for the
  file. pg.s holds the 15 fields a nested programme must leave as they
  were (p2c's PSAVE, from `tools/pglive.py`, which lists the functions
  using each field and whether they reach funDef); the rest are written
  before they are read or come back through the var parameters, which the
  body gets as copies, since funDef passes `&pg.v27`, `&pg.obj1`. Every
  function of cc.c is a level lower: 95 words smaller, 14K instructions
  more on the test compile (32 words copied with all of pg: 40K). The asm
  of inverse and putConst addresses level-2 frames.
- A struct assignment (P13734, cmd(cCOPY)) copies through the stack:
  М12 the source, М17 the destination for the while (kept in М16, set
  from М14), the first word loaded, then `12 ИА; 15 СМ n; 15 КЦ` a word
  (3 instructions, 5 with two ИА before, 2026-12-22): 10+3n against
  5+5n. The last СМ reads the word after the source. 66 words of cc.c
  (31 copies), 22 of cc.pas's code; on the test compile pg's copies took
  8K and expr's 2K fewer, but writing the longer text cost as much.
- `code(...)` blocks address frames by nesting level (`4СЧ3` in `getId`), so
  keep those routines at the same depth.
- The level-1 frame (C globals) lies where the translator was, so the
  program prologue clears it (a `15КЦ` loop from 1:12).
- Registers are octal everywhere (autocode prefixes, BEMSH `М10`, disbesm6).
  АДСИС gives back every register it uses: ПЕЧАТЬ_INTEGER 75442 saves М3
  on the stack, and М5, М6, М10 appear only on the paths that end the
  program (74117, 74124). tests/pascal/nestwrite.pas checks it from nested
  routines. СБОЙ's print entry 76005 saves all. A function of level L
  pins M(L+1)..M(L+3) (functions nest to level 4, СИ's own depth, so
  М7 at most); a register above its level may be a deeper caller's
  display or pin, or the display a nested function sets, so a function
  that pins k at once (3 with `asm`) saves the caller's in frame words
  3..2+k, one `ВМ` each, going on from the link words' pushes (Zik/ZikU),
  and gives them back by ИК/ПА before ВЫХi (ВЫХiSk, a chain per level).
  Words 3..5 are in every frame and parameters start at 6: a caller cannot
  know the callee's k. The count is known only at the function's end, so
  every function enters through Z<label> and returns to X<label>, which
  the `Э;` line after the helpers at the end defines (fnL/fnF). A nested
  function's pins go after its parent's in pinV (pinB), which they used to
  overwrite. An `Э;` name may be used
  before its line, but its value must already be defined (ОШИБКА 07).
  p2c pins a constructor's or a `with`'s pointer at four uses (calls cost
  a pin nothing now), and declares `register` a var parameter of a record
  type, or a pointer to a record passed by value, whose fields the body
  reaches four times or more (three at most; 254 and 42 words of cc.c on
  2026-12-17). Uses are counted on one way through (`path_uses`): of a
  switch's arms only the busiest counts, since one runs. A `with` on the
  routine's own parameter uses the parameter itself, never a copy (which
  copied a register into another when the parameter was a register
  formal); its uses count towards making the parameter `register`. A value pointer stays in memory if the body takes its
  address or a nested routine names it (outside `.f`/`->f`): either could
  change the frame word behind the register. A parameter's `bas` chains the
  parameter list, so funDef gives a register formal a record of its own in
  pinV (pinReg finds pins by offset), and L4225 loads it after the prologue.
- Output is line-buffered by АДСИС and printed only by `РR`; C `putchar('\n')`
  calls `РR`, and the program epilogue flushes a pending line, which it
  reads from АДСИС itself: the OUTPUT pointer 75224 is past the start 75205
  or the byte mask 74254 differs from 74216. Output built-ins store nothing
  of their own.
- Inside expressions, build instruction lists (`emit`, `form1`, `form2`
  with `fLAB`/`fGOTO`, `append`): `assign`, `P13734`, `compnd`, `store`
  and `condJump` dump at once and belong to statements. An assignment
  dumped while its expression is still a list would run before operands
  already parsed, and unconditionally under `&&`, `||` and `?:`.
- Every C function is an autocode block `В;К; … Е;К;` and its name is
  global (`*`), as Pascal-autocode does for routines when compiled with
  `c-` (`v2J := modeC`). With one flat block AITM lost names past about
  2000 labels and reported ОШИБКА 06 at the first labels; `make
  checkcapacity` compiles a generated compiler-sized program. The label
  prefix still steps per routine (GOST А…, then the Latin letters up to
  W = chr(75)).
- `make checkself`: cc.c (made from cc.pas by tools/p2c.py and
  tools/ccfix.py; edit those, not cc.c) compiled by the Pascal-built СИ
  passes the tests, and compiled by itself gives the same image except the
  date word. tools/ccdiff.py SRC diffs the two compilers' autocode.
- tools/pult.py squeezes a C source before it goes into the archive
  (`squeeze_c`: no indentation or comments, one space only where tokens
  would merge, line breaks kept so that СТР.= still matches).
- The compiler's heap is `k8` (cc.pas option); with every nested routine
  of cc.c at file scope it took k9 (their names live as long as the file).
  The stack lies above it and
  has to end below 070000, the INPUT buffer: when it does not, the source
  text is overwritten (errors with names like `Q0000` late in cc.c), as
  happened on 2026-12-21 with k9, which the first cc.c had needed. On that
  day cc.c used 5292 words of heap at the fullest (block scopes free names
  early). The C-built compiler is smaller and gets 2K more (p2c writes
  `/*=K10*/`; the second K for pc.c, doc/pascal.md, on 2026-12-23, and the
  stack, which then starts near 062600, still compiles cc.c and pc.c below
  ПАСК at 066000): with 8K its stack ran through page 27, 80 words short of
  НАБЛ's cells at 57760-57777; overwritten, a program can no longer load
  СИАДС («СТОИТ МЛ»). So its heap must end above 057777, and the part in
  that page stay unused. The heap starts at ДХ plus the globals (012473
  words on 2026-12-22), and until then it ended below 057760: the cells
  survived only inside the level-1 programme frame's caseL/caseK, which
  the stack reserved but did not write, and 100 more words of code broke
  it. With those arrays global the heap ends near 060600, and the stack
  has to stay below 066000, where ПАСК lies during the compile. `tools/heapuse.py [SRC.c]` measures the fullest point while compiling
  SRC (default cc.c) with an instrumented copy of cc.pas, and what is live
  there by NEW site: before that, on 2026-12-15, 7140 of 9216 words used, 2076 left
  (480 before pointer types were shared and the unused words of
  enumerator, function and variable records dropped; 7371 and 1845 once
  cc.pas had grown by the comma and function pointers); enumerators 1566,
  functions 1243, parameters 1225, variables 819, anonymous-member field
  copies 774, fields 495, pointer types 259. The decompiled code reads
  records through other variants' field names, so check the offsets of
  every variant before reordering one (index read an array's rng as
  alist). Its
  report goes through prErr, which rewrites OUTPUT, so only some 17
  messages survive; the copy's globals must stay within 07777.
- СЛУЖ reads `з NAME(N)` lengths in octal: an 8-zone СИТРАН is `(10)`
  (tools/pult.py writes `:o`).
- p2c turns a set `+` on `.b` fields into an arithmetic `+` unless a rule in
  tools/ccfix.py rewrites it; write a constant word as an octal literal.
- `СМ` with М17 (`17СМ-2`) takes its address after the push has moved М17.
- In pasauto, `ord(a = b)` and `ord(a >= b)` on integers give an
  unnormalized condition, not 0/1; write `if … then x := 1 else x := 0`.
  `&` and `|` on integers are refused even with `c-`; use the `word`
  record's `bitset` field (`*` is ЛУ, `+` is ЛС). For shifts there is
  `shw(w, k)`, one `СД` through `code()` (k = 64-s left, 64+s right).
- GOST has one case: a local `f` hides the constant `F` (= false), as
  in `spec`; write `false` there. ПАРАМ=5 is the symptom.
- Peepholes from ccom (tools/peepstat.py LISTING counts what is left in a
  `/*=L*/` listing). A statement that ends in a call holds it (`hold`, via
  `dumpH` or a built-in): the next jump from `cmd(cGOTO)` (also
  `L4225(1)`, a return, through `exitL`) makes `R ПВ f; ПБ T` into
  `R ПА T; ПБ f`, the callee returning to T;
  anything else writes it first (`flush`, in the put routines, `metka`,
  `dump`, `cmd`, `P4511`, `L4225` and at the start of every statement but
  break/continue/goto/return). A new place that writes autocode with a
  bare `ГГ` where a held call may be pending must call `flush` first.
  Under `modeX` (pasauto's `X` option, base-relative code for separate
  compilation; СИ has no option for it yet) a held call is only written
  out: `R ПА T` would miss the base in M10, and `ПБ f` would get it for
  an absolute АДСИС f; returns stay an absolute `ПБ ВЫХ`, as before.
  `?:` whose arms both end in an instruction that leaves the logical omega
  marks its join so (zeroT): `if (c ? a : b)` needs no `СР 0`.
  `prevOp` is the last instruction written, if `dump` or `cmd(cGOTO)` wrote
  it (`putSep`, labels and asm make it O): after a ПБ, cmd drops a jump as
  unreachable. A held call never follows a ИК/ИА prefix, whose C its
  ПА would take. `dump` makes a push and a later ВИ into ВМ (ITS) across
  ИА/ИК/ПА, but not across one through М17, which would pop the push.
  A condition whose list ends in a jump to its own label, where a ПБ to
  the false target would follow, has that jump inverted to the target
  instead (`flipJ` in condJump and jmpF; the label stays only if another
  jump uses it). `if (c) break;`, `continue;`, `goto L;` and `return;`
  jump to the target when c holds, with no ПБ. A load of the cell just
  stored is dropped (`prevOp` = ЗЧ, with `stA` # O when the instruction
  before the store was known and not ИА/ИК); before a branch, or when the next
  instruction is not known (`folOp`, passed down dump's recursion), only
  if the instruction before the store set a logical omega (СЧ, СМ, ЛУ, СР),
  which ЗЧ keeps (tests/c/34_reload). On cc.c on 2026-12-16 the peepholes
  saved 307 words of 9808 (tests/c/33_branchinv checks every combination
  of ||, && and !).
  `x++;` as a statement drops the correction that gives the old value; a
  `for` holds its test as a list and writes the step before it, so that an
  iteration has one jump; one with no step is compiled as `while`, and a do-while places its
  `continue` label only if a `continue` uses it (`contU`), so that the
  load before its condition can be dropped (tests/c/43_forstep).
- `tools/profile.py LISTING PROFILE [LISTING2 PROFILE2]` (or `-r NAME`,
  one routine's words with their counts; `-w`: УИ, УМ, ИК, У0 and У1,
  which feed a result from the arithmetic unit back to the control unit
  and stall the pipeline, count twice, АДСИС's read from re-pult's image;
  compare code by this weighted count) attributes a
  dispak instruction profile to routines (two pairs: compared by name).
  PROFILE comes from `dispak --profile=FILE`, added to ~/git/dispak's
  working tree on 2026-12-17; run pult.py with DISPAK naming a script that
  passes it. To profile the compiler alone, compile a copy of the source
  with a syntax error after its last line: the run stops before АИТМ. On
  cc.c on 2026-12-17: 28.35M instructions for the Pascal-built compiler,
  36.07M self-compiled (АИТМ and ЗОНГП add 30.35M to either); the entry and
  exit helpers cost 10.47M against 5.35M (ВЫХi is 8 instructions, АДСИС's
  Е about 3.6; ZSV+ZRS 26 per call of a pinning function), and putConst's
  pool search took 14 instructions an entry against the Pascal code()'s 4;
  ccfix now writes it in asm with cv stored past the end as a sentinel, so
  that `5 КЦ` steps the address with no count: 4 instructions an entry
  (33.89M in all; putConst 0.99M against the Pascal build's 1.21M). The asm
  reads i at frame word 2:10 (3:10 while putConst was nested in programme),
  so putConst's parameters must stay as they are.
  On 2026-12-18, with ZSV/ZRS (26 instructions a call) replaced by one ВМ
  and one ИК/ПА pair a register (3 to 9), the self-compiled compiler took
  29.57M against the Pascal-built one's 29.07M (31.83M before).
  dispak's --profile is on its branch `profile` (205e9f1).
- The name hash (2026-12-22) is `(w ^ w >> 5 ^ w >> 13) & 127` of the
  name's word (`hashNm`; getId computes it in place with code(), and in
  cc.c getT after the keywords, ccfix writing it out at every call): the
  old `mapai(w & '177')` took 7 bits of the last three characters only.
  `tools/hashstat.py` measures it on a source's names: on cc.c 7.05 names
  compared a lookup before, 3.97 after (3.22 ideal); compiling cc.c took
  107K instructions fewer C-built, 47K fewer Pascal-built. `w % 127` would
  spread them a little better but is a call to MOD in reals, and a name's
  48 bits do not fit the 40-bit mantissa.
- Scopes, as ccom's blockStatement/exitScope/lookDef: a block takes a heap
  mark (`setup`), and at its brace `trim` drops the names made since then
  from idTable and idTabA (the newest head each chain), if `dSeen` says a
  declaration came; `scopeM` (the block's mark, or funDef's `v2L`) limits
  lookup 0, so an inner definition may hide an outer one. The block's frame
  words are reused (`v2B` restored, a `v2T` above it dropped) and `hiB`
  keeps the deepest for the frame. v2B, v2T, v2L, hiB, dSeen and protoD
  are `programme`'s locals, one set per function level. funDef leaves the
  `;` or `,` after a prototype to decl (`protoD`), which goes on with the
  next declarator as ccom's declRun.
- The installed translator keeps every name in scope on its heap: with
  cc.pas grown, adding one routine gave ОШ.SУS=0 at a `putIarg` in stmt
  (2026-12-17). Removing 53 constants nothing used (Pascal keywords and
  form codes of the old front end) made room; look for such names first
  (a name that occurs once, outside comments, strings and code()).
- `tools/reload.py LISTING PROFILE [-p]` measures reloading displays in
  the caller after calls (Pascal's way: frame word 2 the static link,
  ВЫХi without `13 ИК 2; i ПА`) against restoring Mi in ВЫХi, by liveness
  over each function's jumps and the levels each call can reach. On cc.c on
  2026-12-18: 394,754 calls; 1,184K weighted saved on returns, 758K spent
  on reloads (426K net; plain counts 192K net).
- dispak tags each word as an instruction or a number: a word stored by
  `ЗЧ` is a number, and executing it stops the program (АВОСТ 024). Э70
  keeps the tags of a zone, and `Э75` stores A as an instruction (ПАСК
  places code with it, and so does the СИАДС loader).
- АДСИС's РR (74307) loses М12, М14 and М15 (it calls 74305 through М14
  and prints through 76005 with М15), so a runtime routine that prints a
  line must keep its own link. СБОЙ's archive loader 76006 reads the
  catalog into page 34, the INPUT buffer; on a missing name it leaves a
  message pointer in М1.
- `tools/leaves.py LISTING [PROFILE] [-a]` lists the leaf functions (no
  call, held call or extracode in their own code: М16 still holds the
  return address) with params, frame words and, from a profile, calls. On
  cc.c on 2026-12-17: 20 leaves, 139,892 calls, 103,303 of them isLetr,
  p2c's helper for `_in letter`; p2c now writes that test inline (for a
  plain variable), which took the self-compiled compile of cc.c from
  34.49M instructions to 31.83M (the Pascal-built one: 28.86M).
- In emitted autocode text a word with only a left instruction is written
  `ОП=,` (`14ПБ=,`); `14ПБ,` alone is АИТМ error 54.
- C functions return their result in A and leave through `ВЫХ`, a helper
  emitted into every program (pas2c's `C/E` convention). АДСИС's `Е` loads
  the caller's frame through A, so the level-1 body still ends with `Е`.
  Parameters start at frame slot 6, after the three link words and the
  three words for saved registers (doc/language.md, "Calls and frames").
- In СИ sources: names have one case, so a local `par` hides the constant
  `PAR`; and `malloc` gives a word address, so a `char *` is
  `(char *)(malloc(n) * 6)`.
