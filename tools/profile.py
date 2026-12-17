#!/usr/bin/env python3
"""Attribute a dispak instruction profile to the routines of a listing.

Usage: tools/profile.py LISTING PROFILE [LISTING2 PROFILE2] [-n N]

PROFILE is written by dispak --profile=FILE (a patched dispak: one line
"addr left right" per address, counts of user-mode instructions). LISTING is
the session of the same program compiled with its listing (/*=L*/ for C,
L+ in the options for Pascal-autocode; tools/pult.py build keeps the session
in build/build.log). An address belongs to the routine whose prologue
(the line with the name in the comment column) came last before it; a В; block
ends that routine's code, and the name in force where the block began comes
back. The entry and exit helpers (Z…, ВЫХ…, ЛБ, ЗБ …) count by their own
labels, and addresses from 074000 up to АДСИС.

With two pairs, the routines are matched by name and listed by the
difference (second minus first), for comparing two builds of one program.
"""
import re
import sys
from collections import Counter

WORD = re.compile(r'(\d{5})  \d\d \d{2,3} \d{4,5} \d\d \d{2,3} \d{4,5}\s*$')
LABEL = re.compile(r'^\s*(?:(?:В; )?К;)?[ *]*([^\s:=,;]+):\s')
HELPER = re.compile(r'^(Z\d\w*|ZSV|ZRS|ВЫХ\w*|ЛБ|ЗБ|SJ|LJ|АД|Х)$')   # code of their own


def owners(listing):
    """address -> routine name"""
    own = {}
    stack = []                  # the name in force where each open block began
    cur = '(start)'
    for line in open(listing, encoding='utf-8', errors='replace'):
        if line.startswith('В;'):
            stack.append(cur)
        m = WORD.search(line)
        if m:
            a = int(m.group(1), 8)
            body = line[:m.start()]
            lm = LABEL.match(line)
            if lm and HELPER.match(lm.group(1)):
                cur = '(' + lm.group(1) + ')'
            name = body[60:].split()   # only a prologue has a name there
            if name:
                cur = name[0]
            own.setdefault(a, cur)
        if line.startswith('Е;') and stack:
            cur = stack.pop()
    return own


def tally(listing, profile):
    own = owners(listing)
    c = Counter()
    for line in open(profile):
        a, l, r = line.split()
        a = int(a, 8)
        n = int(l) + int(r)
        if a >= 0o74000:
            c['АДСИС'] += n
        else:
            c[own.get(a, f'?{a:05o}')] += n
    return c


def main():
    args = sys.argv[1:]
    n = 40
    if '-n' in args:
        i = args.index('-n')
        n = int(args[i + 1])
        del args[i:i + 2]
    if len(args) == 2:
        c = tally(*args)
        tot = sum(c.values())
        print(f'{tot} instructions')
        for k, v in c.most_common(n):
            print(f'{v:12} {100 * v / tot:5.1f}%  {k}')
    elif len(args) == 4:
        a, b = tally(*args[:2]), tally(*args[2:])
        ta, tb = sum(a.values()), sum(b.values())
        print(f'{ta} -> {tb} instructions ({tb - ta:+})')
        d = sorted(set(a) | set(b), key=lambda k: -abs(b[k] - a[k]))
        for k in d[:n]:
            print(f'{a[k]:12} {b[k]:12} {b[k] - a[k]:+11}  {k}')
    else:
        sys.exit(__doc__)


if __name__ == '__main__':
    main()
