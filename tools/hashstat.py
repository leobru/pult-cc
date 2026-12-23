#!/usr/bin/env python3
"""hashstat.py [SRC.c ...]: how СИ's name hash fills idTable on the names
of SRC (default cc.c). A name is its first 6 characters, one case, in GOST,
right-justified in a word; the bucket gathers the word's bits under a mask
(cc.pas getId: mapai(tok & '000177'), АДСИС's pack, the mask's lowest bit
to the index's lowest). Prints buckets used, the longest chain, and the
mean names compared per lookup (each occurrence of a name looks it up; the
chain holds every name of its bucket), for the present mask and for the
best 7-bit mask a greedy search finds over the last three characters."""
import re
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from pult import togost  # noqa: E402
import subprocess  # noqa: E402

KEYWORDS = {'int', 'char', 'void', 'struct', 'typedef', 'if', 'else', 'while', 'do', 'for',
            'return', 'break', 'continue', 'switch', 'case', 'default', 'sizeof', 'enum',
            'goto', 'asm', 'union', 'unsigned', 'float', 'double', 'register', 'static'}


def gost_table():
    chars = ''.join(map(chr, range(32, 127)))
    out = subprocess.run([str(togost())], input=chars.encode(), capture_output=True).stdout
    return dict(zip(chars, out))


def words(srcs):
    g = gost_table()
    occ = Counter()
    for s in srcs:
        t = Path(s).read_text()
        t = re.sub(r'/\*.*?\*/', ' ', t, flags=re.S)
        t = re.sub(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'', ' ', t)
        for w in re.findall(r'[A-Za-z_][A-Za-z_0-9]*', t):
            if w.lower() in KEYWORDS or not w.isascii():
                continue
            v = 0
            for c in w[:6]:
                v = v << 8 | g.get(c, 0)
            occ[v] += 1
    return occ


def pack(v, mask):
    r, k = 0, 0
    for b in range(48):
        if mask >> b & 1:
            r |= (v >> b & 1) << k
            k += 1
    return r


def stats(occ, mask):
    size = Counter(pack(v, mask) for v in occ)
    cost = sum(n * (size[pack(v, mask)] + 1) / 2 for v, n in occ.items()) / sum(occ.values())
    return len(size), max(size.values()), cost


def main():
    occ = words(sys.argv[1:] or [ROOT / 'cc.c'])
    print(f'{len(occ)} names, {sum(occ.values())} occurrences, 128 buckets')
    cur = 0o403407
    print('present  %06o: %d buckets used, longest %d, %.2f compared' % ((cur,) + stats(occ, cur)))
    mask = 0
    for _ in range(7):                  # greedy: the bit that lowers the cost most
        best = min((b for b in range(24) if not mask >> b & 1),
                   key=lambda b: stats(occ, mask | 1 << b)[2])
        mask |= 1 << best
    print('greedy   %06o: %d buckets used, longest %d, %.2f compared' % ((mask,) + stats(occ, mask)))
    print('ideal: %.2f compared' % ((len(occ) / 128 + 1) / 2))


if __name__ == '__main__':
    main()
