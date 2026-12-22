#!/usr/bin/env python3
"""globuse.py [cc.c]: the globals of cc.c that one function alone uses.

For each variable declared at file scope in cc.c (made from cc.pas's level-1
globals), lists the innermost function that contains every use of it,
nested functions included. A global whose uses all lie in one function F
(and not in main, where cc.pas's initialization goes) may be a static of F:
mark its declaration in cc.pas with `% static in F`, and p2c moves it there.
Names are found as C identifiers outside strings, characters and comments.
"""
import re
import sys

src = open(sys.argv[1] if len(sys.argv) > 1 else 'cc.c').read()

# blank out comments, strings and character constants, keeping line breaks
def blank(m):
    return re.sub(r'[^\n]', ' ', m.group(0))
code = re.sub(r'/\*.*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'', blank, src, flags=re.S)
lines = code.split('\n')

# file-scope variables: lines at depth 0 that end in ';' and are not
# prototypes, typedefs or struct bodies
globs = {}
depth = 0
funcs = []          # (name, start line, end line, depth) of every function
stack = []
pend = None
for n, l in enumerate(lines):
    s = l.strip()
    if depth == 0 and s.endswith(';') and '(' not in s and not s.startswith(('typedef', 'struct', 'enum', '}')):
        for nm in re.findall(r'(\w+)\s*(?:\[[^\]]*\])*\s*[;,]', s):
            globs[nm] = n
    m = re.match(r'\s*(?:register\s+)?[\w\s\*]+?\b(\w+)\s*\([^;]*\)\s*$', l)
    if m and m.group(1) not in ('if', 'while', 'for', 'switch', 'return'):
        pend = m.group(1)
    for ch in l:
        if ch == '{':
            if pend and lines[n].strip() == '{' or (pend and l.rstrip().endswith('{')):
                stack.append((pend, n, depth))
                pend = None
            else:
                stack.append((None, n, depth))
            depth += 1
        elif ch == '}':
            depth -= 1
            nm, st, d = stack.pop()
            if nm:
                funcs.append((nm, st, n, d))

def inner(n):
    """The functions around line n, innermost last."""
    return [f for f in sorted(funcs, key=lambda f: f[1]) if f[1] <= n <= f[2]]

use = {}
for n, l in enumerate(lines):
    for nm in set(re.findall(r'\b\w+\b', l)):
        if nm in globs and n != globs[nm]:
            use.setdefault(nm, []).append(n)

for nm in sorted(globs, key=lambda x: globs[x]):
    ns = use.get(nm, [])
    if not ns:
        print(f'{nm:10} unused')
        continue
    common = None
    for n in ns:
        chain = [f[0] for f in inner(n)]
        common = chain if common is None else [a for a, b in zip(common, chain) if a == b]
    owner = common[-1] if common else '-'
    if owner not in ('-', 'main'):
        print(f'{nm:10} {owner:10} {len(ns)} uses')
