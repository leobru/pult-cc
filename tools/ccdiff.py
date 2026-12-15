#!/usr/bin/env python3
"""Compile a C source with the Pascal-built СИ (build/cc.img) and with the
C-built one (build/cc-c.img, from `pult.py build cc.c -o build/cc-c.img`)
and print the difference of their autocode listings.

  tools/ccdiff.py SRC.c [--a IMG] [--b IMG] [-n LINES]

The listing (/*=L*/) is requested by prepending it to a copy of SRC; page
headers are left out of the comparison.
"""
import argparse
import difflib
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def listing(src, img):
    r = subprocess.run([sys.executable, str(ROOT / 'tools/pult.py'), 'run', '--raw', '--cc', str(img),
                        str(src)], capture_output=True, text=True)
    lines = [l.rstrip() for l in r.stdout.splitlines() if l.strip()]
    keep, on = [], False
    for l in lines:
        if l.lstrip().startswith(('К;', 'В;')) or ' К; ' in l[:12]:
            on = True
        if 'АВТОКОД' in l and 'ЛИСТ' in l or l.startswith('____'):
            continue
        if on:
            keep.append(l[:100])
    return keep


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('src')
    ap.add_argument('--a', default=str(ROOT / 'build/cc.img'))
    ap.add_argument('--b', default=str(ROOT / 'build/cc-c.img'))
    ap.add_argument('-n', type=int, default=80)
    args = ap.parse_args()
    tmp = ROOT / 'build/tmp'
    tmp.mkdir(parents=True, exist_ok=True)
    copy = tmp / ('L' + Path(args.src).name)
    copy.write_text('/*=L*/\n' + Path(args.src).read_text())
    a, b = listing(copy, args.a), listing(copy, args.b)
    diff = list(difflib.unified_diff(a, b, 'pascal-built', 'c-built', lineterm='', n=1))
    print('\n'.join(diff[:args.n]) if diff else 'identical listings')


if __name__ == '__main__':
    main()
