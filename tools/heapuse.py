#!/usr/bin/env python3
"""Measure how much of СИ's heap is left at its fullest while it compiles
a C source (by default cc.c, the compiler itself).

  tools/heapuse.py [SRC.c]

АДСИС's heap is a control pair at S (address in 75231): mem[S] is the first
free word, mem[S+1] = -(S+N), N = the K option's words; NEW only raises
mem[S], SETUP/ROLLUP (mark/release) lower it again. The script builds an
instrumented copy of cc.pas in build/tmp: after every NEW it takes SETUP
and keeps the highest free address, and at the end of the compilation it
reports S+N minus that maximum through prErr (the only output that does not
go into the autocode stream), as ЛЕКС=<free words>, plus ЛЕКС=<N>.
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def main():
    src = Path(sys.argv[1] if len(sys.argv) > 1 else ROOT / 'cc.c')
    s = (ROOT / 'cc.pas').read_text()
    kwords = int(re.match(r'\(\*=[^*]*?\bk(\d+)', s).group(1)) * 1024
    # globals: the highest free address seen and the first one
    s = s.replace('   pinN, pinR:int;',
                  '   hiw, low:word;\n   pinN, pinR:int;', 1)
    # every NEW is followed by a look at the heap's first free word
    n = 0

    def wrap(m):
        nonlocal n
        n += 1
        return '_( ' + m.group(0) + '; hw _)'
    s = re.sub(r'\bnew\([^;()]*(?:;[^()]*)?\)', wrap, s)
    hw = """(* L 2 *) _proced hw;
_var w:word; _( setup(w.id); _if w.i > hiw.i _then hiw.i := w.i _);
"""
    i = s.index('_function shw(w, k:int):int;')
    s = s[:i] + hw + s[i:]
    # the first free word at the start, and the report at the end
    s = s.replace(' exitLab := O; heapUse := F;',
                  ' setup(low.id); hiw.i := low.i; exitLab := O; heapUse := F;', 1)
    old = "   % print a last line without '\\n': АДСИС's OUTPUT holds one when its"
    assert old in s
    s = s.replace(old, f"""   prErr(sLEX, low.i-2+{kwords}-hiw.i);      % words left at the fullest
   prErr(sLEX, {kwords});
""" + old, 1)
    tmp = ROOT / 'build/tmp'
    tmp.mkdir(parents=True, exist_ok=True)
    (tmp / 'cc-heap.pas').write_text(s)
    img = tmp / 'cc-heap.img'
    r = subprocess.run([sys.executable, str(ROOT / 'tools/pult.py'), 'build', str(tmp / 'cc-heap.pas'),
                        '-o', str(img)], capture_output=True, text=True)
    if r.returncode:
        sys.exit(r.stdout + r.stderr)
    r = subprocess.run([sys.executable, str(ROOT / 'tools/pult.py'), 'run', '--raw', '--timeout', '600',
                        '--cc', str(img), str(src)], capture_output=True, text=True)
    vals = re.findall(r'ОШ\.ЛЕКС=(-?\d+)', r.stdout)
    if len(vals) < 2:
        sys.exit('no report:\n' + r.stdout[-2000:])
    free, size = int(vals[-2]), int(vals[-1])
    print(f'{src.name}: {n} NEW sites watched; heap {size} words, '
          f'{size - free} used at the fullest, {free} left ({100 * free / size:.1f}%)')


if __name__ == '__main__':
    main()
