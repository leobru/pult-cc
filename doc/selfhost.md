# What СИ needs to compile itself

**Status (December 2026): СИ compiles itself.** cc.c is made from cc.pas
by tools/p2c.py (the mechanical translation, keeping the nesting of
routines) and tools/ccfix.py (the hand-written fixes: inline autocode, the
date, the pool search, ...). Compiled by the Pascal-built СИ, cc.c gives a
compiler that passes all tests with autocode identical to the
Pascal-built one (tools/ccdiff.py), and that, compiled by itself, gives the
same image except the date word (`make checkself`). cc.pas is still the
master; the inventory below is what it took.

**Size.** Both builds take 8 zones: 8161 words from Pascal, 8146 from C
(the zone counts and МАХАDR are octal: 0010 and 17741 / 17722). The C
build was first 10 zones and 9579 words. Most of the excess came from
four patterns, all now handled in СИ:
- every call from a nested function rebuilt the caller's display
  registers; Zi now saves the old Mi in frame word 2 and ВЫХi restores it;
- Pascal's 1-based arrays became `a[i - 1]`, which needed a load, a
  subtraction, a push and an `ИК` of the stack; the constant now goes into
  the address and a variable index is a bare `ИК`;
- each output call stored a pending-line flag; the epilogue now reads
  АДСИС's OUTPUT pointer and byte mask instead;
- Pascal's record constructors keep the record pointer in M11 and store
  each field with `11 ЗЧ`, while C reloads the pointer (`ИК`) for every
  `p->f`. p2c now opens such a constructor with pas2c's
  `register struct T *rp = p;` when it has at least four fields more than
  twice its calls, and СИ keeps `rp` in М5..М7: 36 constructors, 52 words.

An inventory of what `cc.pas` (2715 lines) uses, measured against what
СИ accepts now. It sorts the work into three groups: language features
the C translation of `cc.pas` cannot do without, built-ins (the runtime
interface), and changes made only to the source when it is translated.
The probes were run with `tools/pult.py run` on 14.12.2026.

## Already there

These work, as the probes confirmed:
- multi-dimensional arrays (`int m[3][4]`);
- `&` of a local passed to a `int *` parameter;
- self-referential structs (`struct n { struct n *nxt; }`);
- casts between pointers and `int`, which cover the `word` variant record
  used for type punning;
- pointer comparisons with `<` and `>=` (`obj2 >= v2L` in `trim`);
- `char` codes above 0177 (`'\241'`);
- octal constants up to 41 bits;
- `switch` with several labels per arm, and fall-through.

`==` compares whole words with СР (XOR), so it is also correct for alfa
words that use all 48 bits.

## Language features

In order of need:

1. **Named constants** (`enum` done). Before it there were no `enum`,
   `#define` or `const`. The
   source has about 150 `_const` entries: keywords, token codes, the
   `form1`/`form2`/`cmd` codes and the error sections. It also has four
   enumerated types (`class`, `kind`, `ekind`, `tkind`).
   - Proposal: `enum` with explicit values of any constant expression,
     including the word constants below.
   - Cost: low. pasauto's scalar types and `declConst` are still in the
     back end.
2. **Multi-character constants** (done, with the `/*=A0*/`, `/*=A1*/`,
   `/*=A2*/` pragma) for alfa words: `'int'`, `'СЧ'`,
   `'14ПВZ'`.
   - pasauto packs an alfa right-justified with leading zero bytes (a
     Pascal probe gave `'AB'` = 8226 = 040·256 + 042). That is also how C
     compilers usually pack multi-character constants.
   - АДСИС `ГГ` prints such a word without its leading zero bytes.
     `mapia` produces words of the same form, and `'0'` is the zero word.
   - Their encoding must follow the literal-encoding pragma (see
     doc/design.md, Phase 4). The autocode mnemonics are in ITM
     (`(*=a0*)`) and the messages are in GOST (`(*=a1*)`); the switch
     occurs 13 times. So the pragma is needed for self-hosting, not
     afterwards.
3. **Full 48-bit octal constants** (done), for masks applied to alfa words:
   `070000`, `77774T`, `01603777T`, `6400000000000006C`.
   - A 16-digit octal used to give ЛЕКС=7.
   - Only the logical operators and `==` need to be exact for them. Such
     words don't have to make sense as arithmetic values.
4. **Forward struct tags** (fixed). After `struct a { struct b *p; };
   struct b { int y; };`, `s.p->y` gave ВЫР=7. The later definition has
   to complete the type object that `struct b *` already refers to. `ident`
   and `inst` refer to each other through `expr` and `typchain`.
5. **`goto`** to a label within the function (done).
   - The source has 76 gotos and about 45 labels in 12 label lists, most
     of them in decompiled back-end routines (`addInst`, `cmd`, `form2`,
     …). Restructuring those routines would be a separate job.
   - Labels and jumps already exist in the back end (`metka`, `cGOTO`).
   - The parser has to recognize an identifier followed by `:` at the
     start of a statement.
   - The one nonlocal goto, `_GOTO 27721` from `prErr` to the main body,
     becomes a call of `fatal(1)`, which does not return.
6. **Inline autocode**: `asm("text")`, the text copied into the output
   (done; converted to ITM, spaces dropped).
   - There are 21 `code()` blocks and 10 `x := ;` (store A).
   - Most of them become C or built-ins:
     - `getId`'s shift-and-or;
     - `printOct`;
     - `time`;
     - the exit to ПУЛЬТ (`ПБ 76002`);
     - the context print `16ПВСТХТ`;
     - the constant-pool search loop.
   - A few remain, such as `getDate` (Э50 114) and `inverse`, which uses
     the only floating point in the compiler.
   - The blocks address variables through the frame register of a Pascal
     level (`4СЧ3`, `2СЧ3`). Every C function is level 2, so each block is
     rewritten in any case.
7. **Unions**, for the variant record `ident` (done, with anonymous
   members).
   - The alternative is a flat struct, but that wastes heap: every
     identifier and type is an `ident`, and `new(p; field)` allocates only
     the words up to `field`.
   - With a union the allocation can be `malloc(sizeof(struct idhd) +
     sizeof(struct idvar))`.
   - Anonymous members (C11) would keep the field names `p->vty`,
     `p->sz` as in the Pascal source. Field lookup would then have to
     enter the inner fields into the outer struct with their offsets
     added.
   - Cost: low to moderate. A union is a struct whose fields all have
     offset 0 and whose size is the largest one.

Not needed:
- hex constants;
- the comma operator;
- floating point (only `inverse`);
- function pointers;
- struct parameters (every `expr` parameter is `_var`);
- `unsigned` (`>>` already shifts in zeros).

## Built-ins

Done in December 2026 (test 20_runtime); see doc/language.md.

These replace Pascal's standard files, the heap and the АДСИС entries the
compiler calls. Names are at most 6 characters.

| Pascal | uses | built-in |
|---|---|---|
| `input@`, `get(input)` | ~51 | a lookahead character and an advance, on the same INPUT stream that ПАСК supplies |
| `write('…')`, `ГГ(a, …)` | ~49, 62 | a string without a line end (`puts` adds one), and a word through `ГГ` |
| `output@ := c; put(output)` | 9 | `putchar` |
| `write(i:0)` | | `printi` |
| `rewrite(output)` | 2 | drops the autocode after an error |
| `mapia`, `mapai` | 27 | int to five octal digit bytes and back (АДСИС IA/AI, or C) |
| `TNL`, `MAPГА`, `MAPЯГА` | 30 | АДСИС label generator and GOST→ITM tables |
| `new(p; field)` | 15 | allocation of a given number of words (АДСИС NEW/AL) |
| `setup(m)`, `rollup(m)` | 23 | heap mark and release |
| `code(ПБ76002=)` | | `exit` |

## Changes to the source only

- **Nesting** (no longer a rewrite: СИ has nested functions, so `cc.c`
  keeps `cc.pas`'s structure). The text below is what flattening would
  have cost. `programme` (level 2) contains the level-3 routines, and a
  few level-4 ones are nested in those. It calls itself through `funDef` for
  every function body. The nested routines reach its locals through the
  static link: `v2B`, `v2V`, `v2T`, `v2J`, `v2D`, `caseN`, `swBase`,
  `swDef`, `gsN`, `e1`, `e2`, `obj1`, `obj2`, and the case and gs arrays.
  - In C these become globals.
  - The C functions don't nest, so `programme` recurses at most one
    level deep. `funDef` saves and restores the few scalars that the
    level-1 pass still needs: `v2B`, `v2J`, `v2V`, `v2T`, `caseN`,
    `swBase` and `curAU`.
  - `getT`'s locals, used by `getId`, `litCh` and `skipCm`, become
    globals too.
- **Record constructors** `x := [a, b, …]`: 81 assignments.
  - Some leave fields out (`e := [2, , , boolType, , oc]`), and those
    fields keep their values. A C compound literal would zero them.
  - So they become field assignments, or calls of small setters such as
    `setex(&e, …)`. A call takes less code than six stores.
  - This needs no language feature.
- **Small items:**
  - `_with` (6) becomes `p->`;
  - `_select` (3) becomes `else if`;
  - `_repeat … _until c` (5) becomes `do … while (!c)`;
  - `exit` (79) becomes `return`;
  - `_exit loop` becomes `break`;
  - the one set type is used for two `_in` tests (`input@ _in letter`
    becomes comparisons);
  - arrays with lower bounds 1 or 3 (`pool`, `extras`, `rets`,
    `caseL`, …) are shifted to start at 0;
  - `alfa`, `boolean` and the scalar `char` become `int`.
- **Variable access in the remaining `asm` blocks** has to follow the C
  frame layout: globals in the level-1 frame, locals at M13 + offset.

## Order of work

Constant expressions (array sizes, case labels, enum values) are
evaluated at compile time, as C requires (test 21_constexpr).


1. `enum` and multi-character constants, under the literal-encoding pragma
   (GOST/ITM/KOI-7). This is enough to translate the whole declaration
   part. Fix forward struct tags (item 4) at the same time. Done in
   December 2026 (tests 16_literals, 17_enum, 92_enumerr).
2. 48-bit octal constants, `goto`, `asm`. Done in December 2026 (tests
   18_goto, 93_gotoerr). The compiler grew to 8 zones (МАХАDR 16126).
3. Unions, and the built-ins in the table.
4. Translate `cc.pas` to `cc.c` and compile it with the Pascal-built СИ.
   - Fixpoint, step 1: the C-built compiler gives the same autocode as the
     Pascal-built one for every test.
   - Fixpoint, step 2: compiled by itself, the C-built compiler gives an
     identical image.

Capacity: a generated program of the compiler's size (75 functions,
95000 bytes, about 2000 labels) compiles and runs (`make checkcapacity`)
once each function is its own autocode block, as in Pascal-autocode's
self-compilation (2313 labels in its listing).

The code budget is 014 zones (pages 0–13), which is what СИТРАН is
loaded into. The Pascal-built compiler takes 7 zones (МАХАDR 15105).
Both compilers share the back end, so the C build should not need
much more than that.
