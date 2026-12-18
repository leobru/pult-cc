#!/usr/bin/env python3
"""Merge dispak --coverage maps and report the words of АДСИС (074000-075777)
that ran, as ranges.

  tools/adscov.py COV... [--lo 074000] [--hi 075777] [--free RANGES]

COV are files written by `dispak --coverage=FILE` (lines `01000: LR`).
To collect them, run pult.py with DISPAK naming a script that adds
--coverage=DIR/$$.cov. With --free (e.g. 74362-75071,75730-75777) the
words that ran inside those ranges are listed, and the exit status is 1 if
any did: the check that a range given up in the СИ page is never entered.
"""
import argparse
import re
import sys


def parse_ranges(s):
    out = []
    for part in s.split(","):
        a, _, b = part.partition("-")
        out.append((int(a, 8), int(b or a, 8)))
    return out


def ranges(addrs):
    out = []
    for a in sorted(addrs):
        if out and a == out[-1][1] + 1:
            out[-1][1] = a
        else:
            out.append([a, a])
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cov", nargs="+")
    ap.add_argument("--lo", default="074000")
    ap.add_argument("--hi", default="075777")
    ap.add_argument("--free")
    a = ap.parse_args()
    lo, hi = int(a.lo, 8), int(a.hi, 8)
    ran = set()
    line = re.compile(r"^([0-7]+): (\S+)")
    for f in a.cov:
        with open(f) as fh:
            for s in fh:
                m = line.match(s)
                if m and m.group(2) != "--":
                    w = int(m.group(1), 8)
                    if lo <= w <= hi:
                        ran.add(w)
    if a.free:
        bad = [w for w in ran for (x, y) in parse_ranges(a.free) if x <= w <= y]
        for x, y in ranges(bad):
            print("ran in a free range: %05o-%05o" % (x, y))
        sys.exit(1 if bad else 0)
    for x, y in ranges(ran):
        print("%05o-%05o %d" % (x, y, y - x + 1))
    print("%d words ran" % len(ran), file=sys.stderr)


if __name__ == "__main__":
    main()
