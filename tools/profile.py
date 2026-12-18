#!/usr/bin/env python3
"""Attribute a dispak instruction profile to the routines of a listing.

Usage: tools/profile.py LISTING PROFILE [LISTING2 PROFILE2] [-n N]
       tools/profile.py LISTING PROFILE -r NAME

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
With -r, the listing of routine NAME (as the tables name it), each word
with the counts of its left and right halves.
"""
import re
import sys
from collections import Counter

WORD = re.compile(r'(\d{5})  \d\d \d{2,3} \d{4,5} \d\d \d{2,3} \d{4,5}\s*$')
LABEL = re.compile(r'^\s*(?:(?:В; )?К;)?[ *]*([^\s:=,;]+):\s')
HELPER = re.compile(r'^(Z\d\w*|ВЫХ\w*|ЛБ|ЗБ|SJ|LJ|АД|Х)$')   # code of their own


def owners(listing):
    """address -> routine name"""
    own = {}
    stack = []                  # the name in force where each open block began
    cur = '(start)'
    first = None                # a block's first word, until its name comes
    for line in open(listing, encoding='utf-8', errors='replace'):
        if line.startswith('В;'):
            stack.append(cur)
            first = 'next'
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
                if first not in (None, 'next') and own.get(first) == stack[-1]:
                    own[first] = cur    # with 2+ params: on the second line
                first = None
            elif first == 'next':
                first = a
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


def routine(listing, profile, name):
    own = owners(listing)
    prof = {}
    for line in open(profile):
        a, l, r = line.split()
        prof[int(a, 8)] = (int(l), int(r))
    for line in open(listing, encoding='utf-8', errors='replace'):
        m = WORD.search(line)
        if m and own.get(int(m.group(1), 8)) == name:
            l, r = prof.get(int(m.group(1), 8), (0, 0))
            print(f'{l:9} {r:9}  {line[:m.start()].rstrip()[:100]}')


def main():
    args = sys.argv[1:]
    if '-r' in args:
        i = args.index('-r')
        routine(*args[:2], args[i + 1])
        return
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
