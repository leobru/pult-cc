#!/usr/bin/env python3
"""pglive.py [cc.c]: which fields of pg (programme's frame in cc.c) a
function uses, and whether it can reach funDef, which runs a nested
programme: a field that such a function reads after a call that reaches
funDef, before writing it, is live across the nested programme and has to
be saved around it (p2c's PSAVE). Lists, for each field, the functions that
use it, marking with * those that reach funDef. Calls are found as
identifiers followed by ( in each function's body; function pointers are
not followed.
"""
import re
import sys

src = open(sys.argv[1] if len(sys.argv) > 1 else 'cc.c').read()
code = re.sub(r'/\*.*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'', ' ', src, flags=re.S)

funcs = {}
for m in re.finditer(r'^\w[\w \*]*?\b(\w+)\(([^;{}]*)\)\n\{\n(.*?)^\}\n', code, re.M | re.S):
    funcs[m.group(1)] = m.group(3)

calls = {f: set(re.findall(r'\b(\w+)\s*\(', b)) & set(funcs) for f, b in funcs.items()}
reach = {'funDef'}
changed = True
while changed:
    changed = False
    for f, cs in calls.items():
        if f not in reach and cs & reach:
            reach.add(f)
            changed = True

fields = {}
for f, b in funcs.items():
    for fld in set(re.findall(r'\bpg\.(?:s\.)?(\w+)', b)):
        fields.setdefault(fld, []).append(f)
for fld in sorted(fields):
    us = sorted(fields[fld], key=lambda f: (f not in reach, f))
    print(f'{fld:8}', ' '.join(f + ('*' if f in reach else '') for f in us))
