#!/usr/bin/env python3
"""Rank the struct-pointer variables of a C source (default cc.c) by how much
a register pin might save, as ccom's tools/regtry.py does by trying it.

  tools/regcand.py [SRC.c] [N] [FUNCTION...]

For each function (a top-level or nested definition) and each variable or
parameter declared `struct T *name`, it counts:
  uses   `name->`            : a pin saves the ИК half of each
  asg    `name = `, ++/--     : a pin costs a УИ half each (p = e)
  tests  `name == NULL` etc.  : with ccom's ПИО/ПИНО, a pin saves two halves
  calls  calls in the function: each reloads every pin (ИК + ПА)
and estimates halves saved = uses + 2*tests - 2 (setup) - asg - 2*calls.
Only an estimate: tests need ccom's register tests (doc/todo.md item 18),
and a parameter cannot be pinned yet (no register formals).
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def functions(src):
    """(name, body text, params text) of each function definition, nested
    ones separately (a nested body is removed from its parent's)."""
    out = []
    head = re.compile(r'^\s*(?:static\s+)?[\w\s\*]+?\b(\w+)\s*\(([^;{}]*)\)\s*\{', re.M)
    for m in head.finditer(src):
        if m.group(1) in ('if', 'while', 'for', 'switch', 'return', 'sizeof'):
            continue
        i = m.end()
        depth, j = 1, i
        while depth and j < len(src):
            if src[j] == '{':
                depth += 1
            elif src[j] == '}':
                depth -= 1
            j += 1
        out.append((m.group(1), src[i:j - 1], m.group(2), m.start()))
    # strip nested definitions from their parents' bodies
    res = []
    for name, body, params, at in out:
        b = body
        for n2, b2, _, at2 in out:
            if at2 > at and b2 in b and b2 != b:
                b = b.replace(b2, '')
        res.append((name, b, params))
    return res


def main():
    src = Path(sys.argv[1] if len(sys.argv) > 1 else ROOT / 'cc.c').read_text()
    top = int(sys.argv[2]) if len(sys.argv) > 2 and sys.argv[2].isdigit() else 25
    only = set(sys.argv[3:]) if len(sys.argv) > 3 else set()
    src = re.sub(r'/\*.*?\*/', '', src, flags=re.S)
    rows = []
    for name, body, params in functions(src):
        ptrs = set(re.findall(r'struct\s+\w+\s*\*\s*(\w+)', params))
        ptrs |= set(re.findall(r'(?<!register )struct\s+\w+\s*\*\s*(\w+)\s*[;,=]', body))
        ptrs -= {'rp'}
        calls = len(re.findall(r'\b(?!if\b|while\b|for\b|switch\b|return\b|sizeof\b)\w+\s*\(', body))
        for p in ptrs:
            uses = len(re.findall(rf'\b{p}->|\(\*{p}\)\.', body))   # p->f, a var param's (*p).f
            asg = len(re.findall(rf'\b{p}\s*=[^=]|\b{p}\s*(?:\+\+|--)|(?:\+\+|--){p}\b', body))
            tests = len(re.findall(rf'\b{p}\s*[!=]=\s*(?:NULL|0)\b|\(\s*!?{p}\s*\)', body))
            param = p in re.findall(r'\*\s*(\w+)', params)
            gain = uses + 2 * tests - 2 - asg - 2 * calls
            rows.append((gain, name, p, uses, asg, tests, calls, param))
    rows.sort(reverse=True)
    if only:
        rows = [r for r in rows if r[1] in only]
    print(f'{"gain":>5} {"function":<10} {"ptr":<8} {"->":>4} {"asg":>4} {"tests":>5} {"calls":>5}  kind')
    for gain, name, p, uses, asg, tests, calls, param in rows[:top]:
        print(f'{gain:5d} {name:<10} {p:<8} {uses:4d} {asg:4d} {tests:5d} {calls:5d}  {"param" if param else "local"}')
    pos = [r for r in rows if r[0] > 0]
    print(f'{len(pos)} candidates with a positive estimate, {sum(r[0] for r in pos)} halves in all')


if __name__ == '__main__':
    main()
