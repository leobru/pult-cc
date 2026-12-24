# The language of СИ

СИ compiles a subset of C inside ПУЛЬТ. A source is GOST 10859 text; the
tools convert ASCII sources with `{`/`}` mapped to `_(`/`_)`.

## Lexical

- Identifiers: a letter, then letters, digits and `_`. All GOST letters are
  allowed, Cyrillic and Latin. GOST has one case, and Latin/Cyrillic
  look-alikes share codes, so `Foo`, `FOO` and `FОО` are one name.
  Identifiers are silently truncated to 6 characters; so are keywords
  (`typedef` is `typede`, `continue` is `contin`, `default` is `defaul`).
- Blocks are written `_(` and `_)`; there are no `{` `}` in GOST. A `_`
  right before `(` or `)` therefore always starts a brace: `do_(` is `do`
  and `_(`, and a name cannot end in `_` there (`f(x_)` reads `x` and
  `_)`).
- Comments: `/* ... */`. Pseudo-comments set options:
  - `/*=L*/` at the start requests the autocode listing.
  - `/*=Kn*/` makes a heap of n K words (as Pascal-autocode's K option);
    a program that calls `malloc` gets 4K without it.
  - `/*=Pn*/`: the switch tables that follow, of more than n entries,
    are packed two jumps a word (`/*=P*/`: all of them); by default a
    table has one jump a word.
  - `/*=A0*/` and `/*=A1*/` set the encoding of the character
    and string literals that follow, until the next such comment:
    - A0 is ITM, through АДСИС MAPГА, as Pascal-autocode's `(*=A0*)`;
    - A1 is GOST, the default.
    - The ПУЛЬТ manual numbers its input codes the same way: А0 is
      autocode (ITM), А1 is GOST, А3 is the ALGOL code. СИ had KOI-7 as
      A2 until 2026-12-21; it was dropped for room.
  - Characters typed literally are converted, and so are `\\`, `\'`,
    `\"` and any other `\c`. `\n` and the octal escapes are taken as
    written, so `\n` is 0175 in every encoding.
- Integers: decimal, octal with a leading 0, or hex after `0x` (either
  case). Octal and hex go up to a whole 48-bit word (`07760000000000377`,
  `0xFFFFFFFFFFFF`); one with a bit above an `int`'s 41 is `unsigned`, as
  in ccom. Those bits are for masks, shifts, `==` and the logical
  operators; arithmetic on such words is undefined. A larger number is
  ЛЕКС=7; an octal digit above 7, or `0x` with no digit after it, ЛЕКС=9.
  `U` and `L` may follow an integer, in any order and number: `U` makes
  it `unsigned`, `L` changes nothing (СИ has no `long`; an `int` is the
  word).
- Character constants `'c'` have the GOST code of `c`. The escape character
  `≡` is typed as a backslash: `\n` is 0175 (line end), `\ooo` one to three
  octal digits, `\0` alone is 0377 (the string terminator), and `\c` is `c`
  for any other `c` (`\\`, `\'`, `\"`).
- A character constant of 2 to 6 characters (`'СЧ'`, `'14ПВZ'`) is an
  `int` word packed as a Pascal alfa: right-justified, the last character
  in the low byte, with zero bytes in front. АДСИС ГГ prints such a word
  without its leading zero bytes.
- Strings `"..."` are packed six characters a word, first character in the
  high byte, followed by 0377. GOST code 0 is the digit `0`, so 0377, not 0,
  ends strings.
- Letters are not contiguous in GOST (A=040, B=042, C=061, ...); digits are,
  so `c - '0'` works.

## The preprocessor

A source with a directive goes through СИПРЕП first (doc/driver.md).

- `#define NAME text` and `#define NAME(a, b) text` (at most 16
  parameters, 592 characters of text), `#undef`, `#if`, `#ifdef`,
  `#ifndef`, `#elif`, `#else`, `#endif`, `#include`. A `\` at the end of a
  line continues it.
- `#if` and `#elif` take a constant expression: `defined NAME` and
  `defined(NAME)` are 1 or 0, then macros are replaced, and a name left is
  0. Numbers as in C (decimal, `0` octal, `0x`), character constants with
  their GOST codes as in СИТРАН (`'A'` is 040), the operators `?:` `||`
  `&&` `|` `^` `&` `==` `!=` `< > <= >=` `<< >>` `+ -` `* / %` and the
  unary `- + ! ~`, in СИ's integers (48 bits). A macro's arguments that its
  text does not use are not expanded.
- Not there: `#` and `##` in a macro's text, `...`, `#line`, `#error`,
  `#pragma`, `__LINE__`, `__FILE__`.
- Names count to 6 characters and have one case, as everywhere in СИ: a
  macro `par` also replaces `PAR`.
- `#include "name.h"` takes the archive file with the first 6 characters of
  the name before its point, `NAME`. If there is none, it is an error;
  `#include <name.h>` is then passed over, since СИ knows printf, FILE and
  the rest without headers. At most 3 files deep.
- Defining a name again with another text is an error.
- An error stops the compile: `***ОШ.ПРЕП СТР.=4.ФАЙЛ=ONE: НЕТ ФАЙЛА`.
  СИТРАН's errors give the line and file of the source.
- In an archive the text is GOST: `#` is `≠` and `\` is `≡`.

## Types and declarations

- `int`: one 48-bit word, 41-bit two's complement value.
- `char`: a GOST code; a scalar `char` (variable, parameter, field) takes a
  word. A `char` is false when it equals 0377 (`'\0'`), not 0.
- Arrays are zero-based. Arrays of `char` are the only packed type: six
  characters a word, the first in the high byte, (n+5)/6 words. Other
  arrays take a word per element (or the element's size).
- Pointers to word types are word addresses. A `char *` is a byte address,
  word*6+k with k = 0 for the high byte. The address of a scalar `char` is
  word*6+5, its low byte. Pointer arithmetic counts elements; `p - q` of two
  `char *` counts bytes.
- `struct`, `typedef`. A struct tag may be used in a declaration before
  its definition (`struct a { struct b *p; }; struct b { ... };`). The
  definition later at the same level completes that type.
- `union`: every member at offset 0, the size of the largest. A struct
  or union may have no tag (`struct { int a, b; } pair;`). A member
  without a name that is itself a struct or union (C11 anonymous member)
  adds its fields to the enclosing type at its offset, so
  `struct id { int cl; union { struct { int sz; }; struct { struct id
  *vty; }; }; }` has `p->sz` and `p->vty` in the same word.
- Bit fields, as pas2c's C spelling: `struct { unsigned a : 6, b : 18;
  int c : 16; char tail; }`. They fill a word from its high end down
  (the first field's low bit is at 48 − width); a field that does not fit
  in what is left of the word starts the next word, and an ordinary member
  takes words of its own as usual (pas2c also packs narrow ordinary
  members after a bit field; СИ does not). `int : n;` leaves n bits
  unused, `int : 0;` ends the word. Types `int`, `unsigned` and `char`,
  widths 1..40 (the masks stay within an `int` constant); in a union every
  bit field starts at the high end of word 0. A field reads as its bits
  without sign extension: `СЧ word; СД 64+s; ЛУ m` with m = 2^w − 1, and
  no `ЛУ` for the leftmost field of a word (s + w = 48). A store keeps the
  other bits, `W ^ ((((W >> s) ^ v) & m) << s)`, again without `& m` for
  the leftmost field; its value is `v & m`, and a statement, which needs no
  value, does not mask v at all. A computed address goes to a frame word
  first, so `p->f++`,
  `a[i].f += 2` and `x = (s.f = 5)` work. `&` of a bit field: ВЫР=16.
  A pointer member may be a bit field of width 15 (`struct n *nxt : 15`).
  Placed at shift 0, the low bits of its word (the fields above fill the
  rest: `unsigned tag : 33; struct n *nxt : 15;`), it is dereferenced, as
  pas2c's shift 0 case, by a bare `ИК` on the word, which takes its low 15
  bits; elsewhere `->`, `*` and `[]` extract it first.
  Errors: ОПИС=27 (no constant width), 28 (not int, unsigned, char or a
  pointer), 29 (width out of 1..40, 0 with a name, or a pointer not 15).
- `enum [tag] { name [= c], ... }` declares `int` constants, numbered from
  0 or from the previous value plus 1. `enum tag` is `int`; the tag must
  have been defined.
- Array sizes, case labels and enum values are constant expressions,
  evaluated at compile time (`int t[N + 1]`, `case 'A' + 1:`,
  `enum { M = N * 2 + 1 }`). Every operator with constant integer operands
  is folded, anywhere: `+ - * / % & | ^ << >> ~ !` and the comparisons,
  with C's rules for `/` and `%`. Folding uses the machine operations of
  the run-time code, so whole words fold as well: `'ABCDEF' >> 40` is the
  constant 32 (`<<` and `>>` are `СД` on all 48 bits, as at run time).
- `void` as a function result, and `f(void)` for no parameters.
- `unsigned` (or `unsigned int`): one word, used as all 48 bits. An
  operation with an `unsigned` operand is `unsigned`, and its `<<` keeps
  every bit (an `int` `<<` is cut to the 41-bit integer range). For words
  such as names packed six characters a word.
- Global and local variables, with initializers. Globals start as zero
  (every word, so an uninitialized `char` array holds the character `0`,
  not empty strings); locals start undefined; a `char` array can be
  initialized by a string literal (`char s[] = "..."` takes its length,
  terminator included). Locals may be declared
  anywhere in a block; their scope is the rest of the block, where they
  may hide names of the function or of outer blocks, and after the block
  its frame words are used again (as ccom: the frame takes the deepest
  block's words). Struct tags, enum constants and typedefs declared in a
  block end with it too.
- `struct`, `union` and `enum` tags have a name space of their own, as in
  C: `struct x`, a variable `x` and a typedef `x` do not clash, and a tag
  alone is not a type name. As in ccom, a tag lives in the table of
  ordinary names, in the mirror bucket (hash ^ 0100). Structs, unions and
  enums share this one name space. Errors: ОПИС=1 (a second body for a tag
  in the same scope), 5 (neither a tag nor a body), 6 (an undefined enum
  tag, or a member's type that is not a type name).
- `static` in a function makes a variable a global word under a local
  name: its words follow the globals declared so far, and it starts as 0
  or as its initializer, a constant or, for a `char` array, a string,
  which the program's start-up stores (anything else: ОПИС=30). At file
  scope `static` changes nothing.
- Parameters are passed by value and must be one word.
- Nested functions, as in Pascal-autocode (and the GNU C extension): a
  function may be defined inside a function body, two deep at most: a
  top-level function is level 2, and level 4 is the limit, as deep as
  СИ's own source goes (deeper: ОПИС=26). It sees the enclosing functions'
  parameters and locals through the display registers М2…М4. Its name is
  scoped like any other, so nested functions of different parents may
  share a name. The display registers are callee-saved: the entry helper
  Zik keeps the old Mi in frame word 2 and ВЫХi restores it.
- Functions: prototypes, then definitions; recursion. `main()` is called by
  the program; its result is ignored. A declaration may mix prototypes
  and variables, `int v, f(int), w;`, `void a(int), b(int);`. A prototype
  inside a function declares a function of that function's level, not the
  file's: the file's definition does not complete it (БЛОК=23 at the end).

- `float` and `double` are one type: a BESM-6 real word (40-bit mantissa,
  7-bit exponent), as Pascal-autocode's `real`. Literals have a fraction,
  an exponent or both: `2.5`, `1e3`, `2.5e-2` (not `.5`; a literal that
  starts with `0` and another digit is read as octal before the point).
  `+ - * /` with a real operand make the other operand real (АДСИС's `R`)
  and run in real mode; with constant operands they are folded by the
  compiler's own real arithmetic, which is the machine's. `%`, the bit
  operators and shifts on a real: ВЫР=15. A real becomes an `int` by
  truncation toward zero (`ТR` of the absolute value, then the sign), in
  assignments, arguments, `return`, casts and wherever an `int` is
  needed; `(float)`/`(double)` make a real. `<`, `>` and the like subtract
  in real mode; `==` and `!=` compare the words, and a real is false when
  it equals 0.0. Parameters and results of a real type convert on the way.
- The ALU mode follows the operations, as in Pascal-autocode: real
  operations set real mode (`РА`), integer ones integer mode (`РА3`), only
  where the mode changes. Every jump and every label is in integer mode:
  `cmd` and the jumps of `?:` set it before an unconditional jump or a
  label reached by falling in, comparisons end in it (`РА 23` after a real
  subtraction keeps an additive ω for the sign), and functions return in
  it (`ВЫХ` begins with `РА3`).
- An `int` or a pointer used as a condition, under `!`, or compared
  with 0 by `==` or `!=`, is its value alone, as ccom's `zeroTest` and
  `omegaIsZeroTest`, when it is still in memory (its load, `СЧ`, leaves
  the logical ω) or was computed by an instruction that leaves it (`СЧ`,
  `ЛУ`, `ЛС`, `СР`, `СД`, `ВИ`: `x & m`, `x >> s`): `У0`/`У1` follows
  with no `СР 0` (tests/c/42_zerotest). `!x` as a value is then
  `У1 L; ИА 1; L: СЧ` of the constant pool's 0, 1 pair, as ccom's
  `uza; utc; xta`. A `char` (false at 0377), a bit field, a real or
  other arithmetic is still compared.

- Pointers to functions, as pas2c's. A declarator `( *name )` followed by
  a parameter type list declares one, `int (*f)(int, char *)`, or an array
  of them, `int (*tab[3])(int)`; in a variable, a member, a parameter or
  a typedef (`typedef int (*binop)(int, int);`, also for a function that
  returns one: `binop pick(int c)`). A function named without `(`, or with
  `&`, is its entry address (`15 ПА f; ВИ 15`); only a top-level function
  has one (a nested one needs a display a call through a pointer cannot
  set up: ВЫЗОВ=2). `*fp` is `fp`, so `fp(x)` and `(*fp)(x)` are the
  same call. A call through a pointer variable is `ИК fp; 16 ПВ`, which
  leaves A, the last argument, alone; any other pointer (`s->fn(x)`,
  `tab[i](x)`, `pick(c)(x)`) is loaded after the arguments, with A pushed
  around it, and reached by `УИ 14; 14 ИА; 16 ПВ`. The arguments convert
  to the parameter types; a wrong count is ВЫЗОВ=1. `(name)` alone is the
  name and `int (*p);` a plain pointer, but the parentheses take no arrays
  after them (`int (*p)[3]`) and no parameter list inside
  (`int (*pick(int c))(int)`).

## Statements and expressions

- `if`/`else`, `while`, `do`/`while`, `for`, `break`, `continue`, `return`,
  `switch` with `case`/`default` and fall-through, blocks. A dense
  `switch` (eight labels or more, with no more gaps than labels, or a
  range below 3 × labels − 18) checks the range
  (`АВ hi+1; У0 default; АС hi−lo+1; У1 default`) and jumps through a
  table of one jump a word (`УИ 15; 15 ПБ table`), as Pascal-autocode's
  `case`; otherwise it compares the value with each label in turn (АСР
  with the difference from the label before, then У0). The value stays
  in A from its evaluation, across the jump over the body, to the
  dispatch after it (tests/c/44_switch). Under `/*=Pn*/` a table of more
  than n entries is packed two jumps a word, as pas2c (`СД 101; УИ 15;
  МР`, an even value taking the left `У0`, an odd one the right `ПБ`):
  half the words, three instructions more (tests/c/45_switchtab).
- `register` declarations at the head of a block, as pas2c:
  `_( register struct T *p = e; … _)`. A pointer to anything
  but `char`, `void` or a function, as in ccom, is kept in
  a register until the block ends, so `p->f` is one instruction; its
  frame word is also kept up to date. A function of level L uses
  M(L+1), M(L+2) and M(L+3), in order: М3..М5 at file level, М7 at most
  at level 4. `p = e`, `p op= e`, `++` and `--`
  store the frame word and then set the register from A (`УИ r`), as
  ccom's `p = e`. A pin survives calls, as in ccom, whose entry saves its
  pin registers: a function that pins k registers at most at once (3
  with `asm`) enters through Zik and returns through ВЫХiSk, which save
  the caller's values in frame words 3..2+k and give them back (see
  "Calls and frames"). Each function enters through `Z<label>` and
  returns to `X<label>`, names that an `Э;` line after the helpers
  defines, once the whole program is known: AITM lets an `Э;` name be
  used before its line, but not name what comes after it. A parameter
  may be one too, `f(register struct T *p)`, as in ccom:
  the register is loaded from the parameter after the prologue.
  `p->f`, `(*p).f`, `*p`, `p[c]`, `*(p + c)` (constant c) and `p[i]`
  (`ИК i; r СЧ`) all use the register, and so do the tests
  `p`, `!p`, `p != 0`, `p == 0` (also with `0` on the left) as
  conditions, in `if`, loops, `&&`, `||` and `?:`: `r И0` or `r И1`
  (ПИО/ПИНО) jumps on the register itself, leaving A alone. Three such pointers at
  a time, the formals first; any other
  `register` declaration is an ordinary variable. The names end with the
  block. A register above a function's own level may be a deeper
  caller's display or pin, or the display a nested function sets; as
  every function gives back the registers it sets, that does no harm.
  Functions nest only to level 4, so that M(L+3) is at most М7. A nested
  function reaches its parent's register pointer through its frame word.
  It may only read it: assigning it there (`=`, `op=`, `++`, `--`) is an
  error (ВЫР=19), since the parent's register would keep the old value.
  `&p` of a register pointer is one too (ВЫР=17), as in C.
  АДСИС gives back the registers it uses.
- `goto name;` and labeled statements `name: statement`, anywhere in the
  function. Label names are separate from other names. A label is
  recognized by the `:` after the name at the start of a statement; at
  most 32 labels per function. Errors: ОПЕР=9 (not a name), 10 (a label
  defined twice), 11 (never defined, reported at the end of the function).
- `asm("text");` copies the text into the autocode, converted to ITM and
  without spaces. It starts in a left half and must end a word (`…=,` or
  `…,`); the AU mode is unknown afterwards. Globals are at `1` plus their
  offset (the first at 013), parameters and locals at `2` plus theirs
  (the parameters from 6). A function with `asm` saves M(L+1)..M(L+3)
  (М3..М5 at file level), so its text may change those; any other
  register it changes it must give back.
- Expression statements: `=`, `op=`, `++`/`--` (prefix or postfix), calls,
  and operator expressions such as `p && f();` or `c ? f() : g();` (the
  operands of `?:` may then be void calls). A statement `s = t;` copies a
  whole struct.
- Assignments are expressions: `a = b = 0`, `while ((c = *p++) != '\0')`,
  `n = (i += 2) * 3`. Their value is the stored value; a `char` target
  gives the stored byte. Inside an expression the target must be one
  word (not a struct or array: ВЫР=14) and an lvalue (ВЫР=13).
  `++`/`--` apply to any lvalue (`a[i]++`, `--p->n`, `(*p)++`).
- `c ? a : b` evaluates only the chosen operand. Its type is a pointer if
  either operand is a pointer, `char` if both are `char`, else `int`.
  `?` is GOST code 0136 (togost maps ASCII `?` to it).
- The comma operator, as pas2c's: `a, b` evaluates `a` for its effects,
  then `b`, which gives the value and the type. It is an operator in a
  full expression: in parentheses, a condition, `return`, the `switch`
  subject, `[ ]`, the middle of `?:`, and an expression statement
  (`i++, j--;`, `for (i = 0, j = n; i < j; i++, j--)`). In arguments,
  initializers, enum values and case labels a comma separates.
- As in C, the order of evaluation is unspecified apart from `&&`, `||`
  and `?:`: a variable operand is read where the operator is applied, so
  `i + (i = 5)` gives 10.
- Operators with C precedence: `* / %`, `+ -`, `<< >>`, `< <= > >=`,
  `== !=`, `&`, `^`, `|`, `&&`, `||` (short-circuit), `?:`, `= op=`
  (right to left); unary `- + ! ~ * &`,
  casts, `sizeof` (in words, of a type or an expression; a `char` array
  counts its words), `[]`, `.`, `->`. A string literal is a `char *` to its
  packed words.
- `/` truncates toward zero and `%` has the sign of the dividend, as in C.
  `/` divides in floating point and truncates, as Pascal-autocode `div`
  does (which rounds toward minus infinity instead); `%` uses the runtime
  MOD on absolute values.
- `>>` shifts in zeros.
- `~` complements every bit of the word, as pas2c's (`АСР` with the word
  of all ones): `~5` is 7777777777777772, not the `int` −6, and `~0` is
  all ones, so `~0 >> (48 - n)` is the mask of n bits.

## Calls and frames

The stack grows toward higher addresses; М17 points at its first free
word. A function at level L (a file-level function is 2, nested ones 3
and 4) has a frame of consecutive words from its base, which М13 holds
while it runs and ML holds as long as it is active (the display):

| Word | Holds |
|---|---|
| 0 | the caller's М13 |
| 1 | the return address (the caller's М16) |
| 2 | the caller's ML |
| 3 .. 5 | the caller's M(L+1) .. M(L+3), as many as the function saves (k); the rest unused |
| 6 .. 6+n−1 | the n parameters, the first at 6 |
| then | locals, then temporaries; a block's words are reused after it, and the frame takes the deepest block |

Words 3..5 are in every frame, because a caller cannot know how many
registers the callee saves: the callee may not be compiled yet, or be
called through a pointer. They cost stack, not instructions.

**The call.**
- With no parameter, the caller has nothing to set. With one, the
  argument is left in A. With two or more, the caller reserves the link
  words and the saved registers' (`17 СА 6`) and pushes the arguments in order: each one
  after the first pushes the one before, and the last stays in A. Each
  argument is converted to its parameter's type first.
- The call is `16 ПВ f`: the return address goes to М16. A statement that
  ends in a call may make it `16 ПА T; ПБ f` (a held call, under
  "Peepholes" in AGENTS.md), so the callee returns straight to T.
- A call through a pointer is `ИК fp; 16 ПВ` for a pointer variable, or
  `УИ 14; 14 ИА; 16 ПВ` for a computed one (A pushed around the
  `УИ 14`). Only a file-level function has an address, so the callee
  never needs a display set by the caller.
- The caller sets no display register: the callee's entry does.

**Varargs.** A function declared with `...` after one named parameter or
more (`int f(int n, ...)`, also in a function pointer's type) is entered and
left like any other: its frame and its named parameters are where they would
be without the `...`. The m arguments past the named ones (the extras) go
below the frame:
- The caller pushes the extras first, the last one first, each as the
  word it is (no conversion); then it passes the named ones as above.
  The first extra is therefore the word just below the callee's frame,
  the second the one below that, and so on.
- After the call the caller pops them, `17 СА −m`, which leaves A, the
  result, alone. Such a call is never held: the pop comes after it.
- `va_list ap;` is a pointer. `va_start(ap, last)`, where `last` is a
  parameter of the variadic function (named from it or from a function
  nested in it), sets `ap` to the word below the frame of `last`'s
  function: the base register of its level, minus 1. `va_arg(ap, T)` is
  the word at `ap`, as a `T` of one word, and steps `ap` down (`*ap--`).
  `va_end(ap)` does nothing.

This is not ccom's way: ccom leaves the extras above the named arguments,
passes the count in r14, and reaches the arguments through r6. In СИ the
parameters lie above the frame base, with the locals right after them, so
extras there would be where the callee's locals go. Below the frame they
need no count and no change to the entry.

**The entry.** The function starts with its parameters, then a call of its
entry helper through М14:
- one parameter: `17 ЗЧ 6` puts A, the argument, in word 6 of the frame
  to be;
- two or more: `ВМ 13; 17 СА −(6+n); РА3` pushes the last argument, puts
  the caller's М13 in A and moves М17 down to the frame's base;
- then `14 ПВ Z<f>`. `Z<f>` is a name that the `Э;` line at the end of
  the program defines as one of the helpers below, once it is known
  how many registers the function saves.

A function of level i that holds k register pointers at most at once
(k = 0..3, 3 if it has `asm`) enters through `Zik` (i and k one digit
each, as `Z30`), which is `РА3; ВИ13`, then `ZikU`:
`17ПИ13; ВМ16; ВМi; ВМ(i+1); …; ВМ(i+k); 13ЗЧ(2+k); 13ПИi; 14ПБ`.
- `ВИ13` puts the caller's М13 in A. A function of two or more parameters
  has done that already, and enters at `ZikU`.
- `17ПИ13`: the frame's base is М17, and becomes М13.
- `ВМ16` pushes the caller's М13 into word 0 and takes the return
  address; `ВМi` pushes that into word 1 and takes the caller's Mi.
- The chain goes on, one `ВМ` a register, as ccom's entry pushes its
  registers with `its`: the caller's Mi goes into word 2 and
  M(i+1)..M(i+k) into words 3..2+k, and `13ЗЧ(2+k)` stores the last.
  М17 is then the base + 2 + k.
- `13ПИi`: Mi is the new frame, for functions nested in this one.

A copy is written for each level and k in use.

Back in the function, `17 СА lbl` reserves the rest of the frame (`lbl`,
defined at the function's end, is the frame size − 2 − k). Then each
register parameter is loaded into its register (`L СЧ off; УИ r`).

**The return.** The result, if any, is left in A, and the function jumps
to `X<f>`, which the `Э;` line defines as `ВЫХi`, or as `ВЫХiSk` for a
function that saves k registers. `ВЫХi` is
`РА3; 13ПИ17; 13ИК2; iПА; 13ИК; 13ПА; 17ИК1; ПБ`:
- integer mode;
- М17 := the frame's base, which pops the frame, the arguments included:
  the caller's М17 is what it was before the call;
- Mi and М13 come back from words 2 and 0;
- it jumps to the address in word 1, read through М17, since М13 has
  changed.

A is never touched, so the result survives. Before `ВЫХi` stand
`ВЫХiS3: 13ИК5; (i+3)ПА`, `ВЫХiS2: 13ИК4; (i+2)ПА` and
`ВЫХiS1: 13ИК3; (i+1)ПА`, from the largest k in use at that level down:
`ВЫХiSk` falls through them into `ВЫХi`, restoring
M(i+k)..M(i+1) with two instructions each, A untouched.

The level-1 block is not a C function. It enters through `Z1`, which sets
М1, М13 and М17 to the first word after the program (`ДХ`, kept in word
5) and initializes АДСИС (`RI`). It then clears the globals, calls
`main`, prints a pending line (`РR`) and ends with АДСИС's `Е`. The
globals are words 013 and up of this frame (the start-up clears from
012), addressed through М1.

**Registers**, after a call returns:

| Register | Use | After a call |
|---|---|---|
| A | the last argument on the way in, the result on the way out; any value in between | lost, except for the result |
| Y, R (mode) | Y is scratch; a function returns in integer mode (`РА3`) | lost; integer mode |
| C | the address addend (`ИА`, `ИК`) | lost |
| М1 | the level-1 frame: the globals, at 013 and up | kept: it never changes after `Z1` |
| М2 | the display for level 2: the frame of the active file-level function | kept: `Z2` saves it in word 2, `ВЫХ` restores it |
| М3, М4 | the display for levels 3 and 4; register pointers of a function of a lower level | kept: a callee of their level saves them as its display (word 2), one of a lower level as register pointers (words 3..5) |
| М5..М7 | register pointers (`register struct T *p`, register parameters) and `asm`: a function of level L uses M(L+1)..M(L+3); functions nest at most to level 4, so М5..М7 are never display registers | kept: a callee that sets them saves them in words 3..5 (`Zik`), and `ВЫХiSk` restores them |
| М10 | the program's start-up (`10 ПВ УРЕГ`) and the base register of pasauto's base-relative code, which СИ does not offer; compiled C code does not use it | kept: nobody changes it |
| М11 | the shift in `ЛБ` and `ЗБ`; not used by compiled C code otherwise (the Pascal back end's record constructor kept its target here) | lost: АДСИС's integer and real writers set it (`printi`, printf's `%d` and `%e`) |
| М12 | scratch: the source of a struct copy (`12 ИА 15 СЧ …`), the minus length for `ГТ` when printing a string, the size for `malloc` (АДСИС's `АL`) | lost |
| М13 | the current function's frame; АДСИС's routines use it too | kept: `ВЫХ` restores it from word 0 |
| М14 | the link of the entry helpers (`14 ПВ Z…`) and of the byte helpers `ЛБ` and `ЗБ`; the target of a call through a computed pointer; the address `malloc` stores into | lost |
| М15 | scratch: the word's address in `ЛБ` and `ЗБ`, a loop counter (`15 КЦ`, a struct copy, clearing the globals), the address of a store through a computed pointer, a function's address, the text address for `ГТ` | lost |
| М16 | the return address (`16 ПВ`); extracodes set it too; the destination of a struct copy | lost |
| М17 | the stack pointer | kept: `ВЫХ` makes it the frame's base, which is the caller's М17 before the call |

АДСИС's routines (called with `16 ПВ`; `ГТ` with `14 ПВ`) give back
every register they use (see AGENTS.md).

**setjmp/longjmp.** A `jmp_buf` is 9 words: М13, М17, М16, then М2..М7.
`longjmp` reloads them all, because the frames it skips do not get to
run their `ВЫХ`.

## The runtime: printf and files

A program may call `printf`, `fprintf`, `fopen`, `tmpfile`, `rewind`,
`fclose`, `getc`, `fgetc`, `putc` and `fputc`, with the type `FILE` and the constant `EOF`.
They are not built-ins: they are file-level functions of СИАДС, the СИ
variant of АДСИС (doc/runtime.md), which the program loads at its start
from the archive file СИАДС.
- `printf(fmt, ...)` and `fprintf(f, fmt, ...)`, after pas2c's printf:
  `%d`, `%o` (the whole word), `%c`, `%s`, `%e`, `%f` and `%%`. A width
  may be `*`; a precision is used by `%e` and `%f`; `l` and `h` are
  skipped; a 0 before the width zero-fills `%o`. There is no `-` flag. An
  unknown conversion is printed with its `%`.
- **Reals are the program's.** `%e` and `%f` call `char *ftoa(float x,
  int precision)`, a function the program defines (the start-up puts its
  address in the runtime's cell ЧПФ, 74013), and print the string it
  returns as `%s` does, right-justified in one more than the width (14 if
  none), as АДСИС wrote reals; the precision is 4 if none. Without
  `ftoa`, they print as an unknown conversion (`%Е`, `%F`) and still take
  their argument. tests/c/48_printf has an `ftoa` that writes as АДСИС's
  REAL did (` 2.50Е+00`); ftoa must not call printf or the file functions,
  whose cells printf is using.
- `tmpfile()`: a FILE on drum zones, as Pascal's internal files: written
  first, `rewind(f)` then reads it from its start, and `fclose` gives its
  zones back. The zones are the 64
  of the pool from 010:000 (6144 characters each), shared by all
  tmpfiles. When a zone is wanted and none is left, the program stops with
  ОШ.АДСИС=07, as a Pascal program's internal file does
  (tests/c/75_tmppool). NULL if no FILE is free.
- `rewind(f)`: f is read from its start, whether it was read or written
  (a written file first gets its end, as from fclose: rewind does not
  switch back to writing). f not open: the program stops with
  ОШ.АДСИС=00, as АДСИС's file error (tests/c/76_rewind).
- `fopen(name, mode)`: `name` is an archive file of the current archive
  (at most 6 characters), `mode` `"r"` or `"w"`. Writing starts at the
  file's beginning and stays within its zones. A missing name gives 0.
- At most N FILEs are open at once, archive files and tmpfiles together:
  `fopen` and `tmpfile` give NULL when all are in use, and `fclose` frees
  one. N is 3, or what the driver's option `ФАЙЛЫ N` says (octal, as
  every number of a ПУЛЬТ command: `си прог - файлы 12` gives 10). A
  FILE is the address of a 6-word entry of a table on the stack, which
  the start-up makes when the program calls fopen or tmpfile
  (doc/runtime.md, "Files"; doc/driver.md, "The option ФАЙЛЫ").
- `getc` gives `EOF` (−1) at the end of the text, the code 0172.
  `fclose` of a written file puts that code and writes its last zone; the
  end of the program does not close files.

## Built-in output

- `putchar(c)`: `'\n'` prints the line. A last line without `'\n'` is
  printed when the program ends.
- `printi(n)`: the decimal value, no padding.
- `puts(s)`: the characters of `s` up to 0377, and a line end. With a
  literal the runtime prints the words directly.

Runtime built-ins, over АДСИС. Where they correspond to Pascal-autocode
built-ins they keep its names (the C source of the compiler uses them):

| built-in | does | АДСИС |
|---|---|---|
| `putstr(s)` | as `puts`, without the line end | ГТ |
| `ГГ(w)` | prints the word `w` without its leading zero bytes | ГГ |
| `rewrite()` | drops what was written to OUTPUT (a translator's autocode after an error) | RО |
| `exit()` | ends the program, printing a pending line | — |
| `setjmp(jb)` | saves M13, M17, the return address and M2..M7 in `int jb[9]`; 0, or the value of a later `longjmp` | SJ |
| `longjmp(jb, v)` | back to the `setjmp` of `jb`, which then gives `v` (1 if `v` is 0); the frames in between are dropped, and their registers come back from `jb` | LJ |
| `getchar()` | the current character of INPUT, then advances (Pascal `c := input@; get(input)`); in a translator run INPUT is the source text | GI |
| `bind("prompt\172")` | a line from the terminal into INPUT, as Pascal's BIND: the prompt (a string literal, which the code 0172 ends) is shown, and getchar() then reads what was typed, up to the code 0377; not a literal: ВЫЗОВ=4 | Ф |
| `malloc(n)` | `n` words from the heap | AL |
| `mark()`, `release(m)` | the heap top, and back to it (Pascal SETUP/ROLLUP), through the control pair whose address is in 75231 | — |
| `tnl()` | the next autocode label name | TNL |
| `tnlset(c)` | the labels of `tnl` start with the letter `c` (ITM) | SL |
| `МАРГА(c)`, `МАРЯГА(w)` | GOST → ITM, a character or a word | ГА, ЯГА |
| `mapia(i)`, `mapai(w)` | the low 15 bits of `i` as five octal digit bytes, and back | IА, АI |

`getchar`, `malloc`, `mark`, `tnl`, `МАРГА`, `МАРЯГА`, `mapia` and `mapai`
have values and work inside expressions; the others are statements.
`malloc` returns an `int`, so cast it (`(struct n *)malloc(2)`).

Bytes are loaded and stored by two helpers emitted once into the program
when used: `ЛБ` (A = byte address, returns the byte) and `ЗБ` (stack top =
byte address, A = the byte; pops the address and returns the byte). They
multiply the address by the reciprocal of 6 (`inverse`, as Pascal-autocode
does for division by a constant): the product is the word, to М15, and its
fraction, left in РМР, the byte's place. The fraction times 48, or -48, is
the shift, to М11. ЗБ changes the word as `w ^= (w & mask) ^ byte`, mask
and byte shifted into place. Checked exact for every byte address
1..196607 (address 0 reads as 0 with any shift).

## Diagnostics

Errors are printed as `***ОШ.<section>=<n> СТР.=<line>...` with the source
context, then `ОБНАРУЖЕНО <k> ОШИБ.`; no code is produced. Sections: ЛЕКС
(characters), СИНТ (an expected delimiter; n is its GOST code), ОПИС
(declarations), ВЫР (expressions), ОПЕР (statements), ВЫЗОВ (calls). After a
few errors the runtime asks «ИДТИ?»; an empty line continues.
