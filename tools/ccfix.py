#!/usr/bin/env python3
"""Finish tools/p2c.py's draft of the compiler into cc.c: the places it
marks FIXME, written by hand once and applied as checked replacements, so
that cc.c can be made again whenever cc.pas changes.

  tools/ccfix.py [build/cc-draft.c] [-o cc.c]
  tools/ccfix.py --crc NAME       the checksum of p2c's text of NAME

Functions written in C idioms (chained assignments, ?:, ...) are in
ccidioms.c, and replace p2c's translation of the function of the same
name, at its indentation (nested ones too). Each starts with a line
`/*= NAME CRC */`, CRC being the CRC-32 of p2c's text of the function
(dedented, header to closing brace): when cc.pas changes the function, the
checksum no longer matches and the script stops, so that the C version is
brought up to date rather than left stale.

Every replacement must match exactly once; a change in the draft that
breaks one stops the script. Frame slots in asm text: a C function has no
result slot, and words 3..5 keep the registers its entry saves, so
parameters start at 6; rsl, the converter's result variable, is the first
local (in a function without parameters it lands in slot 6, where Pascal
had it in slot 3). Slots are octal in the asm text. An asm block that computes a
function's value ends with ПБ ВЫХ, which returns with it in A.
"""
import argparse
import re
import sys
import textwrap
import zlib
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

FIXES = [
    # fatal: back to ПУЛЬТ
    ('''  asm("6ПА66000=10ПА56000,Э07074152=,6СЧ1706=6У11706,"); /* FIXME code(): registers */''',
     '''  asm("6ПА66000=10ПА56000,Э07074152=,6СЧ1706=6У11706,");   /* into the driver */'''),
    ('''  asm("ПБ76002=,"); /* FIXME code(): registers */''',
     '''  asm("ПБ76002=,");                      /* back to ПУЛЬТ */'''),
    # getDate: rsl is slot 6, k 7, l 8 (Pascal: 3, 4, 5)
    ('''  asm("Э050114=,2СБ4=2РБ5,СД120=2ЗЧ4,МР=СД70,2ЗЧ5=МР,2СМ5=СД140,17ЛС=2СМ4,СД60=17ЛС,"); /* FIXME code(): registers */
  rsl = 0; /* FIXME A := ; */''',
     '''  /* the date from Э050 114 into l; rsl is slot 6, k 7, l 8 (Pascal: 3, 4, 5) */
  asm("Э050114=,2СБ7=2РБ10,СД120=2ЗЧ7,МР=СД70,2ЗЧ10=МР,2СМ10=СД140,17ЛС=2СМ7,СД60=17ЛС,ПБВЫХ=,");'''),
    # shw: the C shifts do it
    (re.compile(r'int shw\(int w, int k\)\n\{\n.*?\n\}\n', re.S), ''),
    # hashNm at its calls, which name a variable or a constant: no call
    (re.compile(r'int hashNm\(unsigned w\)\n\{\n.*?\n\}\n', re.S), ''),
    (re.compile(r'hashNm\((\w+|(?:/\*=A[01]\*/ )?\'\w+\')\)'), r'((\1 ^ \1 >> 5 ^ \1 >> 13) & 0177)', 6),
    # getId (ccidioms.c) leaves the bucket to here, past the keywords
    ('''      /* getId has set hash */''', '''      hash = (tok ^ tok >> 5 ^ tok >> 13) & 0177;'''),
    ('''void printOct(unsigned v)
{
  asm("=11ПА-17,qqq1:2СЧ3=СД/-3/,2ЗЧ3=МР,"); /* FIXME code(): registers */
  och = 0; /* FIXME A := ; */
  putchar(och);
  asm("11КЦqqq1="); /* FIXME code(): registers */
}''',
     '''void printOct(unsigned v)               /* 16 octal digits */
{
  int k;
  for (k = 0; k < 16; k++) {
    putchar((v >> 45) & 7);
    v = v << 3;
  }
}'''),
    # inverse: 1.0/real(i) + 2^47, then +1 cyclically; СИ converts i and
    # 1.0 itself, the division stays as in cc.pas (integer mode, РА3)
    ('''  v32 = 1.0;
  asm("PA3=3АД7,3АC5=ЦС13,"); /* FIXME code(): registers */
  rsl = 0; /* FIXME A := ; */''',
     '''  v32 = 1.0;
  /* i is slot 6, rsl 7, v31 8, v32 9, v33 10 (Pascal: result 3, i 4) */
  asm("2СЧ11=РА3,2АД12=2АС10,ЦС13=ПБВЫХ,");'''),
    ('''  asm("=15ПА15,ВИ15=СД/4/,MP=3ИК3,ЛС="); /* FIXME code(): registers */
  (*a32) = 0; /* FIXME A := ; */''',
     '''  (*a32) = (*a31) | 06400000000000000;  /* 015 shifted out through Y */'''),
    # putConst: the same word already in the pool, found by an asm loop as
    # the Pascal code(), but with cv stored past the end as a sentinel, so
    # that the loop needs no count: 5 КЦ steps М5 and jumps back (М5, an
    # address, is never 0); cv is compared from i (frame word 2:10, after
    # offset and force), and an assignment leaves its value in A for the
    # asm after it. i gets the address М5 stopped at: the sentinel's means
    # a new word, which is already in place
    ("""  if (!force)
    {
      poolStart = poolStart;
      asm("=УИ5,"); /* FIXME code(): registers */
      i = 9 - poolIdx;
      asm("=УИ4,"); /* FIXME code(): registers */
      cv = cv;
      asm("ЗЧ1=,find:СЧ1=5CP,У0done=5CA1,4КЦfind="); /* FIXME code(): registers */
    }
  poolIdx = poolIdx + 1;
  if (poolIdx >= 4096)
    sysErr(23);
  pool[poolIdx - 1] = cv.i;
""",
     """  pool[poolIdx] = cv.i;                 /* pool[poolIdx+1]: the sentinel */
  if (!force)                           /* the same word already in the pool */
    {
      i = poolStart;
      asm("УИ5=,");
      i = cv.i;
      asm("ПОИСК:2СЧ10=5СР,У0НАШЛИ=5КЦПОИСК,НАШЛИ:ВИ5=2ЗЧ10,");
      i = i - poolAddr;
      if (i <= poolIdx) {
        (*offset) = mapia(i);
        return;
      }
    }
  poolIdx = poolIdx + 1;
  if (poolIdx >= 4096)
    sysErr(23);
"""),
    (re.compile(r'''  return;\n  asm\("done:ВИ5="\); /\* FIXME code\(\): registers \*/\n.*?\n\}''', re.S),
     '''}'''),
    ('''  asm("16ПВСТХТ=,"); /* FIXME code(): registers */''',
     '''  asm("16ПВСТХТ=,");                    /* АДСИС: the source context */'''),
    # getId: ccidioms.c
    # folding: C operators do what the sets and shw did
    ('''                  x.i = a;
                  y.i = b;
                  /* words as sets: ЛУ, ЛС */
                  x.b = op == amp ? x.b * y.b : op == bar ? x.b + y.b : (x.b + y.b) - ((x.b * y.b));
                  a = x.i;''',
     '''                  a = op == amp ? a & b : op == bar ? a | b : a ^ b;'''),
    (re.compile(r'''                    x\.i = shw\(a, 64 - b\);\n.*?\n                    a = x\.i;''', re.S),
     '''                    if (us)
                      a = (unsigned)a << b;
                    else
                      a = a << b;'''),
    ('''                    a = shw(a, 64 + b);''', '''                    a = (unsigned)a >> b;'''),
    # pfx: the letter in front of a name, by C shifts and | on whole words
    ('''          x.i = shw(x.i, 63);''', '''          x.i = (unsigned)x.i << 1;'''),
    ('''      y.i = shw(y.i, 72);''', '''      y.i = (unsigned)y.i >> 8;'''),
    ('''  z.i = shw(z.i, 64 - k);
  x.b = x.b + z.b;''', '''  z.i = (unsigned)z.i << k;
  x.i = x.i | z.i;'''),
    # bitMask: all1 >> (48 - w), as pas2c
    ('''  rsl = shw(all1, 112 - w);''', '''  rsl = (unsigned)all1 >> (48 - w);'''),
    # ~ of a constant: the complement of the word
    (re.compile(r'(\n +)x\.b = y\.b - x\.b;'), r'\1x.i = ~x.i;'),
    # Pascal's NIL is the word 064000, and the generated code takes it from here
    ('''  pool[9 - 1] = 0;''', '''  pool[9 - 1] = 064000;                 /* Pascal's NIL, for the generated code */'''),
    # the XOR chain of a sparse switch: Pascal's set difference of words
    ('''                  cv.b = (wx.b + wy.b) - ((wx.b * wy.b));''',
     '''                  cv.i = wx.i ^ wy.i;'''),
    # the error exit 27721 of prErr and error
    ('''    goto L27721;
}''', '''    fatal(1);
}'''),
    ('''  prErr(a31, a32);
  goto L27721;''', '''  prErr(a31, a32);
  fatal(1);'''),
    (re.compile(r'\n +L27721:\n'), '\n'),
    ('''  asm("Э0634=,"); /* FIXME code(): registers */
  rsl = 0; /* FIXME A := ; */''',
     '''  asm("Э0634=,ПБВЫХ=,");                /* the time, returned in A */'''),
    ('''  asm("ИА67120=СЧ,"); /* FIXME code(): registers */
  rsl = 0; /* FIXME A := ; */''',
     '''  asm("ИА67120=СЧ,ПБВЫХ=,");            /* the driver's word, in A */'''),
    ('''  asm("ЗЧ75776="); /* FIXME code(): registers */''',
     '''  asm("ЗЧ75776=,");                     /* A is still elapsed */'''),
    ('''  asm("ПБZ0="); /* FIXME code(): registers */''',
     '''  asm("ПБZ0=,");                        /* A is still tok */'''),
]



IDIOMS = ROOT / 'ccidioms.c'
MARK = re.compile(r'^/\*= (\w+) ([0-9a-f]{8}) \*/\n', re.M)


def p2c_fun(s, name):
    """(start, end, indentation) of the definition of name in the draft"""
    ms = list(re.finditer(rf'^( *)\w[^\n;]*\b{name}\([^\n;]*\)\n\1\{{\n', s, re.M))
    if len(ms) != 1:
        sys.exit(f'{IDIOMS.name}: {len(ms)} definitions of {name} in the draft')
    m, ind = ms[0], ms[0].group(1)
    end = s.index('\n' + ind + '}\n', m.end()) + len(ind) + 3
    return m.start(), end, ind


def crc(text):
    return f'{zlib.crc32(textwrap.dedent(text).encode()):08x}'


def idioms(s):
    parts = MARK.split(IDIOMS.read_text())
    for name, want, body in zip(parts[1::3], parts[2::3], parts[3::3]):
        a, b, ind = p2c_fun(s, name)
        got = crc(s[a:b])
        if got != want:
            sys.exit(f'{IDIOMS.name}: p2c\'s {name} has changed (CRC {got}, not '
                     f'{want}): bring the C version up to date with cc.pas')
        s = s[:a] + textwrap.indent(body.strip('\n') + '\n', ind) + s[b:]
    return s


MAXLINE = 500


def wrap(s):
    """Lines of cc.c stay under 512 characters: a longer one is broken at
    the last space outside a literal before MAXLINE, the rest indented 4
    more (p2c's long conditions, as getT's keyword test)."""
    out = []
    for line in s.split('\n'):
        while len(line) > MAXLINE:
            cut, q = None, None
            for k, c in enumerate(line[:MAXLINE]):
                if q:
                    if c == '\\':
                        continue
                    if c == q and line[k - 1] != '\\':
                        q = None
                elif c in '"\'':
                    q = c
                elif c == ' ' and line[:k].strip():
                    cut = k
            if cut is None:
                break
            ind = len(line) - len(line.lstrip()) + 4
            out.append(line[:cut].rstrip())
            line = ' ' * ind + line[cut:].lstrip()
        out.append(line)
    return '\n'.join(out)


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('src', nargs='?', default=str(ROOT / 'build/cc-draft.c'))
    ap.add_argument('-o', default=str(ROOT / 'cc.c'))
    ap.add_argument('--crc', metavar='NAME')
    args = ap.parse_args()
    s = Path(args.src).read_text()
    if args.crc:
        a, b, _ = p2c_fun(s, args.crc)
        print(crc(s[a:b]))
        return
    s = idioms(s)
    for k, (old, new, *want) in enumerate(FIXES):   # want: matches, if not 1
        want = want[0] if want else 1
        if isinstance(old, str):
            n = s.count(old)
            if n != want:
                sys.exit(f'fix {k}: {n} matches for {old[:70]!r}')
            s = s.replace(old, new)
        else:
            s, n = old.subn(new, s)
            if n != want:
                sys.exit(f'fix {k}: {n} matches for {old.pattern[:70]!r}')
    s = s.replace('/* cc.c: СИ in C, translated from cc.pas by tools/p2c.py and then by hand */',
                  '/* cc.c: СИ in C, made from cc.pas by tools/p2c.py and tools/ccfix.py */')
    s = wrap(s)
    left = s.count('FIXME')
    Path(args.o).write_text(s)
    print(f'{args.o}: {s.count(chr(10))} lines, {left} FIXME left')


if __name__ == '__main__':
    main()
