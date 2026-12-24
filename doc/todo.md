# Language features to port from ccom

ccom (~/git/v7besm/cmd/ccom, README.md) is pas2c's successor, a C compiler
that compiles the v7 kernel. This is what of its language СИ lacks, compared
on 2026-12-17 with doc/language.md and cc.pas. Port each as ccom does it.
Already ported: the comma operator, function pointers, bit fields of
int/unsigned/char and 15-bit pointers, setjmp/longjmp, ccom's peepholes and
its two-character lexing. Each entry: what ccom does (its README section),
what СИ does now, and how it would go.

## 1. Common C that СИ rejects

1. **Varargs `...`** (Calls and frames): done on 2026-12-18, but not as
   ccom does it (the extras below the callee's frame, popped by the
   caller; doc/language.md, "Varargs"), since СИ's locals follow the
   parameters.
2. **Braced initializers** for arrays and structs, nested braces and
   addresses included (Structure layout: initMembers, orInitWord). СИ:
   scalars and `char s[] = "..."` only. Plan: constant globals as Э; data
   words, the rest through the gInit list; locals as stores.
3. **`static` and `extern`** (Routines and the library): a `static` local
   is a global word under a local name; `static` at file scope changes
   nothing in a one-file program; `extern` declares and a later definition
   completes it; an unsized `extern` array; `extern` in a function names
   the file's variable. Done 2026-12-22: `static`, as ccom's (one
   high-water mark, gTop, for the globals and the statics, addressed
   through М1; tests/c/62_static), but its initializer is a constant or a
   string, stored by the start-up, as СИ has no data image. Left: `extern`.
4. **`const`, `volatile` read and dropped** (`const`). Cheap;
   it lets header-style code through.
5. Done 2026-12-20: **hex literals `0x...`**; an octal or hex literal with
   a bit above the 41 of an `int` is `unsigned` (Expression types;
   tests/c/51_hex). Done 2026-12-23: the `U` and `L` suffixes (`U`
   unsigned, `L` nothing; tests/c/51_hex).
6. **Runs of type specifiers**: `long`, `short`, `signed`,
   `unsigned long`, also in casts and `sizeof`; any run with
   `unsigned` is unsigned (Expression types). СИ: `int`, `char`,
   `unsigned [int]`, `float`/`double`.
7. Done 2026-12-17: **block-scoped declarations**, their frame words
   reused after the block (blockStatement, exitScope; tests/c/39_scope).
8. Done 2026-12-17: **several declarators with prototypes in one
   declaration**, `void a(int), b(int);`, `int v, f(int);` (declRun).
   A prototype inside a function declares a function of that function's
   level, defined further on: cc.c needs this, as all of the compiler is
   nested in `programme`, whose 16 forward declarations p2c writes so.
   ccom (and C) make it the file's function. Not worth doing (tried on
   2026-12-21): the file's functions from prototypes in functions, with
   GNU C's `auto` for the nested ones, cost 175 words of the C-built
   compiler and 178 of the Pascal-built one, and the C-built one no longer
   fit (K9: its stack overwrote НАБЛ's cells; K10: the INPUT buffer).
   Refusing prototypes in nested functions alone (ОПИС=30) cost 5 words.

## 2. Types and expressions

10. Done 2026-12-20: **a separate name space for tags** (Tags): a tag
    lives in the mirror bucket `hash ^ 0100` of the same table, where the
    lexer looks after `struct`, `union` or `enum` (lookup 4, readTg;
    tests/c/52_tags).
11. **C's expression types** (Expression types): promotions and the usual
    arithmetic conversions for `+ - * / % & | ^` and `?:`; a character
    constant is an `int`; a shift has its promoted left operand's type; a
    `switch` takes the range of its compare chain from the subject's type.
    СИ: partly ad hoc.
12. **Structs across calls** (Calls and frames): a struct wider than a
    word is returned through a pointer the caller passes first, to a frame
    temporary. СИ: parameters and results are one word.
13. **Casts of arrays** (Routines and the library, array_cast): an array
    cast to a pointer is its first element's address, a `char` array its
    address in any cast.
14. **Unsigned arithmetic modulo 2^48** through run-time helpers (b$uadd,
    b$umul, b$udiv, b$ult ...), a constant power of two as a shift or a
    mask (Expression types). СИ: `unsigned` is the whole word, but `+ - *
    /` are the 41-bit integer operations, except `*`, `/` and `%` by a
    constant power of two (done 2026-12-20). Needs helpers in the
    run-time; low priority.

## 3. Layout

15. **`char` members sharing words, `char` rows byte by byte, `sizeof` and
    `offsetof` in bytes** (Structure layout). СИ: a scalar `char` member
    takes a word, `sizeof` counts words. It changes every size: decide
    before doing it. `offsetof` alone is cheap.

## 4. Machine access

16. **`asm` with an operand** (Machine instructions): `asm(0100000 : x)`
    forms the instruction from a number and a variable, the compiler giving
    its register and address; the `__besm6_*` intrinsics. СИ:
    `asm("text")`, which cannot name a local.
17. **Register pointers as ccom has them** (Calls and frames, "A register
    pointer lives in one place for its whole block"). СИ keeps a `register`
    struct pointer in M(L+1)..M(L+3) and uses the register only for `p->f`.
    - Done 2026-12-17: `p = e`, `p op= e`, `++`/`--` set the register too
      (`УИ r` after the store; tests/c/36_regptr), where `p->f` used to read
      the stale register. ccom's `p++` is one `СА` on the register; СИ
      stores the frame word as well, which calls reload from.
    - Done 2026-12-17: `if (p)`, `!p`, `p != 0`, `p == 0` test the register
      itself (`r И0`/`r И1`, ПИО/ПИНО), also as operands of `&&`, `||`,
      `?:` (tests/c/40_regcond). A bare `p` as a value stays a load of its
      frame word, as cheap as ccom's `ВИ r`, since СИ keeps that word
      current.
    - Done 2026-12-20: `p[c]` and `*(p + c)` with a constant c are the
      register and c, or `ИК p; СЧ c` for any pointer in memory, where they
      were `СЧ p; АС c; 17ЗЧ; 17ИК; СЧ` (deref; tests/c/56_ptroff).
    - Done 2026-12-21: `p[i]` is `ИК i; r СЧ`, and any word pointer may be
      one (`int *` too; not `char *`, `void *` or a function pointer; index,
      isWPtr; tests/c/57_regword).
    - Branch `regword` (2026-12-21, kept apart from main): no frame word
      for a register pointer, as ccom; `p++` is one `СА`, `p = &x` one
      `ПА`; a nested function that names the pointer keeps its word current.
      It makes user loops 2–3 instructions shorter per iteration but the
      compiler 158 words larger and 0.1% faster, so it is not merged.
    - Done 2026-12-21 on main: `&p` of a register pointer is an error
      (ВЫР=17), and so is assigning an outer function's register pointer
      from a nested one (ВЫР=19), whose register would keep the old value
      (tests/c/99_regadr, 99_regasg).
    - Done 2026-12-17: a formal may be one, `f(register T *p)`, pinned on
      entry (tests/c/38_regparm); p2c declares heavily used var record
      parameters and record pointers passed by value so.
    - Not needed: with no register left ccom's pointer stays in a frame slot
      loaded into М14 before each use; СИ's is an ordinary variable, and
      `ИК p; СЧ c` is as short.
    - Done 2026-12-17: as ccom, a pin survives calls (ZiS/ВЫХiS save and
      restore М5..М7 in functions that pin or have asm; tests/c/37_regsave),
      so nothing is reloaded after a call. Since 2026-12-18 a function of
      level L pins from M(L+1), and its entry saves exactly the k it uses
      in frame words 3..5, one ВМ each (Zik/ВЫХiSk; tests/c/41_regdepth).

## 5. Code generation suggestions (not to be done without a decision)

19. **Reload displays in the caller, as Pascal-autocode does.** Frame word
    2 would hold the static link M(i-1) (Pascal's `ВМ 2; 13 ЗЧ 2`, the same
    cost as now), and `ВЫХi` would drop `13 ИК 2; i ПА`; after a call the
    caller reloads what it still needs that the call can have changed (the
    displays of the levels reachable from the callee): its own display
    `13 ПИ L` (1 weighted), each ancestor one step of the static chain
    `ИК 2; ПА` (3), each live pin from its frame word `ИК slot; ПА` (3); a
    held call that needs a reload loses the peephole (one more `ПБ`).
    - Measured by tools/reload.py on cc.c on 2026-12-18 (liveness over each
      function's jumps, the static call graph, the profile's counts):
      394,754 calls, 1,184K weighted saved on returns, 758K spent on
      reloads, 426K net (1.2% of 34.18M); in plain counts 192K net. The
      bound that reloads whatever the function reads anywhere is 185K worse
      than now.
    - It changes the ABI: Zik and the ВЫХi chains, reload code after calls
      (`fFIXRT`-style chain walks), doc/language.md's "Calls and frames",
      the asm in tools/ccfix.py that jumps to `ВЫХ`. In one pass, a callee
      defined later has no known reach at the call, so СИ would have to
      assume every level, which costs more than the estimate.

## Not to port

- What came after C89 (struck on 2026-12-23): `_Static_assert` (item 9
  was ccom's staticAssert), `_Noreturn`, `long long`. СИ's language is C89;
  `static_assert` could not be had anyway, as it is `static` in six
  characters.

- Names of eight characters in two cases (Names): GOST has one case, and
  an `alfa` holds six characters.
- `Bits(...)`, `<stdarg.h>`: `va_start` and `va_arg` are `&last + 1` and
  `*p++`, or built-ins. (СИ has a preprocessor of its own since 2026-12-21;
  doc/language.md lists what it leaves out: `#if`, `#`, `##`, `...`.)
- ccom's bit-field extensions (Bit fields): widths on ordinary members
  (an `int:N` typedef), packed arrays of narrow elements
  (`int:24 halves[2050]`), enum and record members with widths,
  `__lsb struct`, first-fit packing. They are not standard C.
- The IR, the two passes and the `.Lglob` modules: ccom's structure, not
  its language.
