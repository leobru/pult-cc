#!/usr/bin/env python3
"""constuse.py [cc.pas] [MAX]: the level-1 constants of cc.pas (the _const
part before _type) with how often each name occurs elsewhere, outside
comments and string literals (names count to 6 characters, one case);
those used at most MAX times (2) are candidates to write as values."""
import re
import sys
from collections import Counter

src = sys.argv[1] if len(sys.argv) > 1 and not sys.argv[1].isdigit() else 'cc.pas'
mx = int(sys.argv[-1]) if sys.argv[-1].isdigit() else 2
text = open(src).read()
head = text[text.index('_const'):text.index('_type')]
decl = re.sub(r'%[^\n]*', '', head)
consts = re.findall(r"([A-Za-zА-Яа-яЁё][\w]*)\s*=\s*('(?:[^']|'')*'|[^;]+);", decl[len('_const'):])
body = text[text.index('_type'):]
body = re.sub(r'%[^\n]*', ' ', body)
body = re.sub(r"\(\*.*?\*\)", ' ', body, flags=re.S)
body = re.sub(r"'(?:[^']|'')*'", ' ', body)
key = lambda n: n[:6].upper()
uses = Counter(key(w) for w in re.findall(r'[A-Za-zА-Яа-яЁё_][\w]*', body))
for name, val in consts:
    n = uses[key(name)]
    if n <= mx:
        print(f'{n}  {name} = {val.strip()}')
print(f'{len(consts)} constants', file=sys.stderr)
