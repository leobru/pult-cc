#!/usr/bin/env python3
"""constmode.py NAME...: for each level-1 constant of cc.pas, its value,
the literal mode (a0 ITM, a1 GOST) it was declared in, and every use with
the mode in force there, outside comments and strings; a use in the other
mode would read a different literal (doc AGENTS.md, Writing cc.pas)."""
import re
import sys

text = open('cc.pas').read()
marks = [(m.start(), 'a' + m.group(1)) for m in re.finditer(r'\(\*=[^*]*?\ba([01])\b[^*]*\*\)', text)]


def mode(pos):
    last = [md for p, md in marks if p < pos]
    return last[-1] if last else 'a1'


def code_positions(name):
    """uses outside % comments, (* *) and strings"""
    out = []
    for m in re.finditer(r'(?i)(?<![\w@.])' + re.escape(name[:6]) + r'\w*', text):
        line_start = text.rfind('\n', 0, m.start()) + 1
        line = text[line_start:m.start()]
        if '%' in re.sub(r"'(?:[^']|'')*'", '', line):
            continue
        if line.count("'") % 2:
            continue
        if text.rfind('(*', 0, m.start()) > text.rfind('*)', 0, m.start()):
            continue
        w = m.group(0)                  # one name to 6 characters
        if (w[:6].lower() != name[:6].lower()) or (len(name) < 6 and len(w) != len(name)):
            continue
        out.append(m.start())
    return out


head_end = text.index('_type')
for name in sys.argv[1:]:
    ps = code_positions(name)
    d = [p for p in ps if p < head_end and re.match(r'\s*=', text[p + len(name):])]
    if not d:
        print(name, 'not declared')
        continue
    val = re.match(r'\s*=\s*([^;]+);', text[d[0] + len(name):]).group(1)
    uses = [p for p in ps if p not in d]
    print(f"{name} = {val} [{mode(d[0])}]: " +
          ', '.join(f"{text.count(chr(10), 0, p) + 1}/{mode(p)}" for p in uses))
