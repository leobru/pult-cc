# The language of СИ

СИ compiles a subset of C inside ПУЛЬТ. A source is GOST 10859 text; the
tools convert ASCII sources with `{`/`}` mapped to `_(`/`_)`.

## Lexical

- Identifiers: a letter, then letters and digits. All GOST letters are
  allowed, Cyrillic and Latin. GOST has one case, and Latin/Cyrillic
  look-alikes share codes, so `Foo`, `FOO` and `FОО` are one name.
  Identifiers are silently truncated to 6 characters; so are keywords
  (`typedef` is `typede`, `continue` is `contin`, `default` is `defaul`).
- Blocks are written `_(` and `_)`; there are no `{` `}` in GOST.
- Comments: `/* ... */`. `/*=L*/` at the start requests the autocode listing.
- Integers: decimal, or octal with a leading 0.
- Character constants `'c'` have the GOST code of `c`. The escape character
  `≡` is typed as a backslash: `\n` is 0175 (line end), `\ooo` one to three
  octal digits, `\0` alone is 0377 (the string terminator), and `\c` is `c`
  for any other `c` (`\\`, `\'`, `\"`).
- Strings `"..."` are packed six characters a word, first character in the
  high byte, followed by 0377. GOST code 0 is the digit `0`, so 0377, not 0,
  ends strings.
- Letters are not contiguous in GOST (A=040, B=042, C=061, ...); digits are,
  so `c - '0'` works.

## Types and declarations

- `int`: one 48-bit word, 41-bit two's complement value.
- `char`: a GOST code; a scalar `char` takes a word.
- Pointers (word addresses), arrays (zero-based), `struct`, `typedef`.
- `void` as a function result, and `f(void)` for no parameters.
- Global and local variables, with initializers. Locals may be declared
  anywhere in a function body; their scope is the rest of the function.
- Struct tags share the name space of ordinary identifiers, and a tag can
  be used as a type name. `typedef struct s {...} s;` is accepted (the
  typedef names the tag's own type).
- Parameters are passed by value and must be one word.
- Functions: prototypes, then definitions; recursion. `main()` is called by
  the program; its result is ignored.

Not yet: packed `char` arrays and `char *` byte pointers (only `puts` takes
a string), unions, enums, `unsigned`, floating point, function pointers,
`?:`, assignments inside expressions, `goto`.

## Statements and expressions

- `if`/`else`, `while`, `do`/`while`, `for`, `break`, `continue`, `return`,
  `switch` with `case`/`default` and fall-through, blocks.
- Expression statements: `=`, `op=`, `++`/`--` (prefix or postfix), calls.
- Operators with C precedence: `* / %`, `+ -`, `<< >>`, `< <= > >=`,
  `== !=`, `&`, `^`, `|`, `&&`, `||` (short-circuit); unary `- + ! ~ * &`,
  casts, `sizeof` (in words, of a type or an expression), `[]`, `.`, `->`.
- `/` truncates toward zero and `%` has the sign of the dividend, as in C;
  `/` goes through floating point, exact for quotients below 2^40.
- `>>` shifts in zeros.

## Built-in output

- `putchar(c)`: `'\n'` prints the line. A last line without `'\n'` is
  printed when the program ends.
- `printi(n)`: the decimal value, no padding.
- `puts("text")`: the string literal and a line end.

## Diagnostics

Errors are printed as `***ОШ.<section>=<n> СТР.=<line>...` with the source
context, then `ОБНАРУЖЕНО <k> ОШИБ.`; no code is produced. Sections: ЛЕКС
(characters), СИНТ (an expected delimiter; n is its GOST code), ОПИС
(declarations), ВЫР (expressions), ОПЕР (statements), ВЫЗОВ (calls). After a
few errors the runtime asks «ИДТИ?»; an empty line continues.
