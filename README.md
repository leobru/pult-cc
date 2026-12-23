# СИ: a C compiler for ПУЛЬТ

СИ compiles a subset of C inside ПУЛЬТ, the BESM-6 terminal system, the way
`пас` compiles Pascal-autocode there. It is a fork of the Pascal-autocode
translator: it keeps that translator's back end (ITM autocode output, the
АДСИС runtime, the ПАСК driver) and replaces the Pascal front end with a C
one. It compiles itself: `cc.c`, made from `cc.pas`, built by the
Pascal-built СИ and then by itself, gives the same image.

The language — declarations, structs, unions, enums, bit fields, pointers,
function pointers, `float`, `static`, `asm`, a preprocessor with `#if` — is
described in [doc/language.md](doc/language.md). Names count to six
characters and have one case, as everywhere in ПУЛЬТ.

## Layout

| Path | What it is |
|---|---|
| `cc.pas` | the compiler, in Pascal-autocode (the master source) |
| `cc.c` | the compiler in C, made from `cc.pas` by `tools/p2c.py` and `tools/ccfix.py`; do not edit |
| `ccidioms.c` | functions of `cc.c` written in C idioms, put in place of p2c's translation |
| `cpp.c` | СИПРЕП, the preprocessor, a program in СИ |
| `siads.itm` | СИАДС, the C runtime (printf, files) in place of АДСИС's Pascal-only parts |
| `tools/` | the build (`pult.py`, `mksi.py`, `mkrt.py`), the C translation, measurement tools |
| `tests/` | C and Pascal test programs with their expected output |
| `doc/` | the design, the language, the driver, the runtime, what is still to do |

## Building and testing

The build runs the dispak BESM-6 emulator with the ПУЛЬТ system volume
2248 from `/usr/local/share/besm6`, which it never writes, and a zeroed
user volume of its own for each run. It needs dispak and besmtool on the
`PATH`, Python 3 and a C compiler for `tools/togost.c`.

```sh
make            # build/cc.img (СИТРАН), build/si.img (the си driver), СИАДС, СИПРЕП
make test       # tests/c through си, tests/pascal through пас
make checkself  # cc.c compiled by the Pascal-built СИ, and by itself
make checkdriver checkcapacity checkcpp
```

To compile and run one program:

```sh
python3 tools/pult.py run prog.c
```

[AGENTS.md](AGENTS.md) holds the working notes: how the pieces fit, the
facts established on the way, and the conventions for changing `cc.pas`.

## Origins

`cc.pas` started as `pasauto.pas`, the Pascal-autocode translator of the
ПУЛЬТ system, as restored in
[pasauto-re](https://github.com/besm6/pasauto-re) (the tag
`pasauto-92d39cb` is that import, unchanged). `make baseline` checks that it
still rebuilds the installed translator.

## License

MIT; see [LICENSE](LICENSE).
