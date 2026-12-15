#!/usr/bin/env python3
"""Print СИ's GOST -> KOI-7 table (the /*=A2*/ literal encoding) as the
iso0..iso15 alfa constants of cc.pas, six codes a word, for GOST 0..0137.

  tools/koi7.py [--list]

Sources, in order of precedence:
1. the inverse of tools/togost.c, so that ASCII typed in a C source maps
   back to itself (uppercase Latin for the letters Latin and Cyrillic share);
2. KOI-7 N2 positions 0140-0176 for the other Cyrillic letters;
3. the ISO -> GOST column of the Dubna kernel table ALLTOISO
   (~/git/besm6/os-dubna/tools/encoding.cpp, all_to_iso), which gives the
   GOST-only symbols ISO control codes (⏨ 027, × 006, ⩽ 016, ⩾ 017,
   ⊃ 034, ÷ 032, Ъ 005);
4. the substitutes of the Dubna library routine GOST/ISO (ЛВБ 26.10.80,
   os-dubna BUILD/lib21-base-src.list) for the rest: | '?', ― '-', ′ '\''.
--list prints each GOST code with its KOI-7 code.
"""
import re
import sys
from pathlib import Path

G = ('0123456789+-/,. ' '⏨↑()×=;[]*‘’≠<>:' 'АБВГДЕЖЗИЙКЛМНОП' 'РСТУФХЦЧШЩЫЬЭЮЯD'
     'FGIJLNQRSUVWZ‾⩽⩾' '∨∧⊃¬÷≡%◇|―_!"Ъ°′')
ALLTOISO = {0o20: 0o27, 0o24: 0o6, 0o116: 0o16, 0o117: 0o17, 0o122: 0o34, 0o124: 0o32,
            0o135: 0o5}
LIBRARY = {0o130: 0o77, 0o131: 0o55, 0o137: 0o47}


def togost():
    src = (Path(__file__).parent / 'togost.c').read_text()
    tab = src[src.index('tab0 [256]'):]
    vals = []
    for row in re.findall(r'^/\*.*?\*/\s*(.*?)(?://.*)?$', tab, re.M):
        vals += [int(x, 8) for x in re.findall(r'\b0[0-7]*\b', row)]
    return vals[:256]


def table():
    vals = togost()
    inverse = {0o17: 0x20}
    for a in range(0x21, 0x7f):
        if not 0x61 <= a <= 0x7a:
            inverse.setdefault(vals[a], a)
    koi = dict(zip('ЮАБЦДЕФГХИЙКЛМНОПЯРСТУЖВЬЫЗШЭЩЧ', range(0o140, 0o177)))
    t = []
    for g in range(0o140):
        t.append(inverse.get(g) or koi.get(G[g]) or ALLTOISO.get(g) or LIBRARY[g])
    others = {t[g] for g in range(0o140) if g not in ALLTOISO}
    assert not others & set(ALLTOISO.values()), 'an ALLTOISO code is taken'
    return t


def main():
    t = table()
    if '--list' in sys.argv:
        for g in range(0o140):
            print('%03o %s %03o' % (g, G[g], t[g]))
        return
    for i in range(0, 16, 2):
        print(''.join("iso%d='%s';" % (j, ''.join('≡%03o' % c for c in t[6 * j:6 * j + 6]))
                      for j in (i, i + 1)))


if __name__ == '__main__':
    main()
