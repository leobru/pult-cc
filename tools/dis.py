#!/usr/bin/env python3
"""A compact listing of words of an image (build/*.img, 6 bytes a word, word
0 at address 0): address, octal word, both instructions with Russian
mnemonics, addresses with S folded in (070000+).

  tools/dis.py IMG FROM TO        (octal addresses)

It decodes with the besm6 skill's decode.py (BESM6_DECODE, default
~/.claude/skills/besm6/scripts).
"""
import os
import sys
from pathlib import Path

sys.path.insert(0, os.environ.get("BESM6_DECODE")
                or str(Path.home() / ".claude/skills/besm6/scripts"))
import decode  # noqa: E402


def one(insn):
    x = decode.decode_24(insn)
    off = x['offset'] + (0o70000 if x.get('s') else 0)
    return '%s %05o%s' % (x['rus'], off, '(%o)' % x['m'] if x['m'] else '')


def main():
    if len(sys.argv) != 4:
        sys.exit(__doc__)
    d = Path(sys.argv[1]).read_bytes()
    a, b = int(sys.argv[2], 8), int(sys.argv[3], 8)
    for i in range(a, b + 1):
        w = int.from_bytes(d[i * 6:i * 6 + 6], 'big')
        print('%05o %016o  %-18s; %s' % (i, w, one(w >> 24), one(w & 0xffffff)))


if __name__ == '__main__':
    main()
