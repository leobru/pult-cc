#!/usr/bin/env python3
"""Count the places in an autocode listing where ccom's peephole rules
(~/git/v7besm/cmd/ccom/README.md, "Peephole rules") would apply.

  tools/peepstat.py LISTING

LISTING is the session of a C source compiled with /*=L*/ (tools/pult.py
run --raw), e.g. cc.c. The octal columns at the end of each code line are
decoded (address, then each half: register, opcode, address); the label
column says where a label begins a word. A half is ('m', 'op', 'a') with
op the octal opcode, three digits for format 1, two for format 2.
"""
import re
import sys
from collections import Counter

CODE = re.compile(r'(\d{5})  (\d\d) (\d{2,3}) (\d{4,5}) (\d\d) (\d{2,3}) (\d{4,5})\s*$')
LABEL = re.compile(r'^\s*(?:(?:В; )?К;)?[ *]*([^\s:=,;]+):\s')   # also after a nested block's К;

ATX, XTA, XTS, WTC, ITA, NTR = '000', '010', '003', '023', '042', '037'
UTC, VTM, UJ, VJM, U0, U1 = '22', '24', '30', '31', '26', '27'
NOP = ('00', '000', '0000')                       # the padding half: ЗЧ 0
SAFE_LOGICAL = {'010', '003'}                     # loads: they set ω logical


def read(path):
    """[(word address, labelled, left, right)] in listing order"""
    words, seen = [], set()
    for line in open(path, encoding='utf-8', errors='replace'):
        m = CODE.search(line)
        if not m:
            continue
        addr = int(m.group(1), 8)
        if addr in seen:                          # page headers repeat nothing, but be safe
            continue
        seen.add(addr)
        lab = bool(LABEL.match(line))
        words.append((addr, lab, m.group(2, 3, 4), m.group(5, 6, 7)))
    return words


def main():
    words = read(sys.argv[1])
    halves = []                                   # (addr, half 0/1, labelled, insn)
    labels = set()
    for addr, lab, l, r in words:
        if lab:
            labels.add(addr)
        halves.append((addr, 0, lab, l))
        halves.append((addr, 1, False, r))
    c = Counter()
    ex = {}

    def note(k, a):
        c[k] += 1
        ex.setdefault(k, a)
    for i, (addr, h, lab, (m, op, a)) in enumerate(halves):
        nxt = halves[i + 1] if i + 1 < len(halves) else None
        # a uj after a uj, nothing between, no label at the second
        if op == UJ and nxt:
            j = i + 1
            while j < len(halves) and halves[j][3] == NOP and not halves[j][2]:
                j += 1
            if j < len(halves) and halves[j][3][1] == UJ and not halves[j][2]:
                note('uj after uj', addr)
        # a call followed by a uj: R ПА target; ПБ callee (one word less
        # with the call in a left half)
        if op == VJM and m != '00' and nxt:
            j = i + 1
            while j < len(halves) and halves[j][3] == NOP and not halves[j][2]:
                j += 1
            if j < len(halves) and halves[j][3][1] == UJ and not halves[j][2]:
                note('call then uj', addr)
        # a load of the cell just stored (not after utc/wtc, not address 0)
        if op == ATX and nxt and not nxt[2] and nxt[3][1] == XTA \
                and nxt[3][0] == m and nxt[3][2] == a and a != '0000' and m != '17':
            prev = halves[i - 1][3][1] if i else None
            if prev not in (UTC, WTC):
                note('reload after store', addr)
        # a push (17 ЗЧ, V=0) and a plain load after it: xts; ita: its
        if op == ATX and m == '17' and a == '0000' and nxt and not nxt[2]:
            j = i + 1
            while j < len(halves) and halves[j][3][1] in (NTR, UTC, WTC, VTM) and not halves[j][2]:
                j += 1
            if j < len(halves) and not halves[j][2]:
                nop = halves[j][3][1]
                if nop == XTA and halves[j][3][0] != '17':
                    note('push then load (xts)', addr)
                elif nop == ITA:
                    note('push then ita (its)', addr)
        # a bare utc: ИА with no register and address 0
        if op == UTC and m == '00' and a == '00000':
            note('bare utc', addr)
        # a conditional jump to L straight before a uj at a word start,
        # L just after the uj's word: invert it and drop the uj's word
        if op in (U0, U1) and m == '00' and nxt:
            j = i + 1
            while j < len(halves) and halves[j][3] == NOP and not halves[j][2]:
                j += 1
            if j < len(halves) and halves[j][1] == 0 and halves[j][3][1] == UJ \
                    and not halves[j][2]:
                after = halves[j][0] + 1
                if int(a, 8) == after:
                    note('branch over uj', addr)
    bywa = {w[0]: w for w in words}
    for addr, h, lab, (m, op, a) in halves:
        if op in (UJ, U0, U1) and m == '00':
            w = bywa.get(int(a, 8))
            if w and w[2][1] == UJ:
                note('jump to a uj', addr)
    print(f'{sys.argv[1]}: {len(words)} words')
    for k, n in c.most_common():
        print(f'  {n:5d}  {k}  (first at {ex[k]:05o})')


if __name__ == '__main__':
    main()
