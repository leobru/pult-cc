#!/usr/bin/env python3
"""Attribute a dispak instruction profile to the routines of a listing.

Usage: tools/profile.py LISTING PROFILE [LISTING2 PROFILE2] [-n N] [-w]
       tools/profile.py LISTING PROFILE -r NAME [-w]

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
With -w, an instruction that feeds a result from the arithmetic unit back
to the control unit, and so stalls the pipeline, counts twice: УИ (040),
УМ (041), ИК (023), У0 (026), У1 (027). The listing's octal words give the
instructions of the program; АДСИС's come from its image, $ADSIS_BIN or
~/git/leobru/re-pult/images/2248/АДСИС.bin (1024 words of 6 bytes from
074000).
"""
import os
import re
import sys
from collections import Counter

WORD = re.compile(r'(\d{5})  \d\d (\d{2,3}) \d{4,5} \d\d (\d{2,3}) \d{4,5}\s*$')
SLOW1 = (0o40, 0o41)            # УИ, УМ
SLOW2 = (0o23, 0o26, 0o27)      # ИК, У0, У1


def op_weight(op):
    """the weight of a half by its listing opcode: 3 digits format 1, 2 format 2"""
    return 2 if int(op, 8) in (SLOW1 if len(op) == 3 else SLOW2) else 1


def half_weight(h):
    """the weight of a 24-bit half"""
    if (h >> 19) & 1:
        return 2 if (h >> 15) & 0o37 in SLOW2 else 1
    return 2 if (h >> 12) & 0o177 in SLOW1 else 1


def weights(listing):
    """address -> (left weight, right weight), the program's and АДСИС's"""
    w = {}
    for line in open(listing, encoding='utf-8', errors='replace'):
        m = WORD.search(line)
        if m:
            w[int(m.group(1), 8)] = (op_weight(m.group(2)), op_weight(m.group(3)))
    path = os.environ.get('ADSIS_BIN',
                          os.path.expanduser('~/git/leobru/re-pult/images/2248/АДСИС.bin'))
    d = open(path, 'rb').read()
    for k in range(len(d) // 6):
        x = int.from_bytes(d[6 * k:6 * k + 6], 'big')
        w[0o74000 + k] = (half_weight(x >> 24), half_weight(x & 0xFFFFFF))
    return w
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


def tally(listing, profile, weigh=False):
    own = owners(listing)
    w = weights(listing) if weigh else {}
    c = Counter()
    for line in open(profile):
        a, l, r = line.split()
        a = int(a, 8)
        wl, wr = w.get(a, (1, 1))
        n = wl * int(l) + wr * int(r)
        if a >= 0o74000:
            c['АДСИС'] += n
        else:
            c[own.get(a, f'?{a:05o}')] += n
    return c


def routine(listing, profile, name, weigh=False):
    own = owners(listing)
    w = weights(listing) if weigh else {}
    prof = {}
    for line in open(profile):
        a, l, r = line.split()
        a = int(a, 8)
        wl, wr = w.get(a, (1, 1))
        prof[a] = (wl * int(l), wr * int(r))
    for line in open(listing, encoding='utf-8', errors='replace'):
        m = WORD.search(line)
        if m and own.get(int(m.group(1), 8)) == name:
            l, r = prof.get(int(m.group(1), 8), (0, 0))
            print(f'{l:9} {r:9}  {line[:m.start()].rstrip()[:100]}')


def main():
    args = sys.argv[1:]
    weigh = '-w' in args
    if weigh:
        args.remove('-w')
    unit = 'weighted instructions' if weigh else 'instructions'
    if '-r' in args:
        i = args.index('-r')
        routine(*args[:2], args[i + 1], weigh)
        return
    n = 40
    if '-n' in args:
        i = args.index('-n')
        n = int(args[i + 1])
        del args[i:i + 2]
    if len(args) == 2:
        c = tally(*args, weigh)
        tot = sum(c.values())
        print(f'{tot} {unit}')
        for k, v in c.most_common(n):
            print(f'{v:12} {100 * v / tot:5.1f}%  {k}')
    elif len(args) == 4:
        a, b = tally(*args[:2], weigh), tally(*args[2:], weigh)
        ta, tb = sum(a.values()), sum(b.values())
        print(f'{ta} -> {tb} {unit} ({tb - ta:+})')
        d = sorted(set(a) | set(b), key=lambda k: -abs(b[k] - a[k]))
        for k in d[:n]:
            print(f'{a[k]:12} {b[k]:12} {b[k] - a[k]:+11}  {k}')
    else:
        sys.exit(__doc__)


if __name__ == '__main__':
    main()
