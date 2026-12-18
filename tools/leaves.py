#!/usr/bin/env python3
"""List the leaf functions of a C program and how often each was called.

Usage: tools/leaves.py LISTING [PROFILE] [-a]

LISTING is the session of the program compiled with /*=L*/ (tools/pult.py
build keeps it in build/build.log); PROFILE, from dispak --profile=FILE, is
a run of that same image (tools/profile.py says how). Each C function is
an autocode block В; ... Е; whose prologue line has its name in the comment
column; a nested block is a nested function.

A function is a leaf if its own code (its nested functions' left out)
neither calls (16 ПВ, a held call's 16 ПА, an indirect call: all of them
put the return address in М16, where the leaf's own still is) nor runs an
extracode (which sets М16 too). The entry `14 ПВ Z…` and the byte helpers
ЛБ/ЗБ (14/15 ПВ) do not count. Also shown: params (from the prologue: 17 ЗЧ
is one, ВМ 13; 17 СА -(6+n) is n), frame words beyond the three links and
the three words for saved registers (params, locals and temporaries: the
value of the 17 СА label, plus the k registers its entry Zik saves, less
four), whether it has nested functions, the registers it saves (`saves k`,
from the Э; table), the calls (the count of the entry word's left half) and
the instructions run in its own code.
With -a, every function is listed, a non-leaf marked by what it calls.
"""
import re
import sys

WORD = re.compile(r'(\d{5})  (\d\d) (\d{2,3}) (\d{4,5}) (\d\d) (\d{2,3}) (\d{4,5})\s*$')
EQU = re.compile(r'(\S+?):(-?\d+)')
ZEQ = re.compile(r'(Z\S+?):Z\d(\d)U?[,К]')      # Z<f>:Zik or ZikU


class Fn:
    def __init__(self, name, line):
        self.name, self.line = name, line
        self.words = []             # (addr, left, right), left = (reg, op, f2, a)
        self.nested = False
        self.calls = set()
        self.saves = 0
        self.params = 0
        self.frame_lab = None


def half(reg, op, a):
    return int(reg, 8), int(op, 8), len(op) == 2, int(a, 8)


def parse(listing):
    fns, stack, equ, saves = [], [], {}, {}
    for n, line in enumerate(open(listing, encoding='utf-8', errors='replace')):
        if line.startswith('Э;') or line.lstrip().startswith('Э;'):
            text = line.split('Э;', 1)[1]
            for k, v in EQU.findall(text):
                equ[k] = v
        for k, v in ZEQ.findall(line):  # the entry table: one name a line
            saves[k] = int(v)
        m = WORD.search(line)
        if line.startswith('В;'):
            name = line[:m.start()][60:].split() if m else []
            f = Fn(name[0] if name else f'?{n}', n)
            f.level = len(stack) + 1    # СИ's body 1, file-level functions 2
            if stack:
                stack[-1].nested = True
            stack.append(f)
            fns.append(f)
        if m and stack:
            name = line[:m.start()][60:].split()
            if name and stack[-1].name.startswith('?'):
                stack[-1].name = name[0]    # with 2+ params: on the second line
            g = m.groups()
            stack[-1].words.append((int(g[0], 8), half(*g[1:4]), half(*g[4:7]),
                                    line[:m.start()]))
        if line.startswith('Е;') and stack:
            stack.pop()
    return fns, equ, saves


def analyse(f, equ, saves):
    halves = [h for _, l, r, _ in f.words for h in (l, r)]
    for reg, op, f2, a in halves:
        if f2 and op == 0o31 and reg == 0o16:
            f.calls.add('call')
        elif f2 and op == 0o24 and reg == 0o16:
            f.calls.add('held call')
        elif not f2 and (op & 0o77) >= 0o50:
            f.calls.add('extracode')
        elif f2 and op == 0o31 and reg not in (0o14, 0o15):
            f.calls.add(f'{reg:o} ПВ')
    if halves:
        reg, op, f2, a = halves[0]
        if not f2 and op == 0 and reg == 0o17:              # 17 ЗЧ 3
            f.params = 1
        elif not f2 and op == 0o43 and a == 0o13:           # ВМ 13; 17 СА -(3+n)
            f.params = 0o100000 - halves[1][3] - 6
    for _, _, _, text in f.words:
        m = re.search(r'14 ПВ   (Z\S+?),', text)
        if m and not f.saves:
            f.saves = saves.get(m.group(1), 0)
        m = re.search(r'17 СА   ([^\s=,]+)', text)
        if m and not re.match(r'-?\d', m.group(1)):
            f.frame_lab = m.group(1)
            break
    v = equ.get(f.frame_lab)
    f.frame = int(v, 8) + f.saves - 4 if v is not None else None


def main():
    args = sys.argv[1:]
    every = '-a' in args
    args = [a for a in args if a != '-a']
    if not args:
        sys.exit(__doc__)
    fns, equ, saves = parse(args[0])
    prof = {}
    if len(args) > 1:
        for line in open(args[1]):
            a, l, r = line.split()
            prof[int(a, 8)] = (int(l), int(r))
    rows = []
    for f in fns:
        analyse(f, equ, saves)
        if f.calls and not every:
            continue
        entry = f.words[0][0] if f.words else None
        calls = prof.get(entry, (0, 0))[0]
        own = sum(sum(prof.get(w[0], (0, 0))) for w in f.words)
        flags = ','.join(x for x, c in (('nested', f.nested),
                                         (f'saves {f.saves}', f.saves)) if c)
        if f.calls:
            flags = ','.join(filter(None, [flags, '+'.join(sorted(f.calls))]))
        rows.append((calls, f.name, f.params, f.frame, len(f.words), own, flags))
    rows.sort(key=lambda r: (-r[0], r[1]))
    print(f'{"calls":>9} {"own insns":>10} {"/call":>6}  par frame words  name  flags')
    for calls, name, par, frame, words, own, flags in rows:
        per = f'{own / calls:6.1f}' if calls else '     -'
        fr = '?' if frame is None else frame
        print(f'{calls:9} {own:10} {per}  {par:3} {fr:>5} {words:5}  {name}  {flags}')
    if prof:
        tc = sum(r[0] for r in rows)
        print(f'{len(rows)} functions, {tc} calls, {sum(r[5] for r in rows)} instructions in their own code')


if __name__ == '__main__':
    main()
