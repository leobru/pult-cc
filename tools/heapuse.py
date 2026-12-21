#!/usr/bin/env python3
"""Measure how much of СИ's heap is left at its fullest while it compiles
a C source (by default cc.c, the compiler itself), and what is live there.

  tools/heapuse.py [SRC.c] [KWORDS]

KWORDS is the K option of the instrumented copy (default: one less than
cc.pas's, since the log takes room from the stack, which lies above the
heap and must end below 070000, the INPUT buffer).

АДСИС's heap is a control pair at S (address in 75231): mem[S] is the first
free word, mem[S+1] = -(S+N), N = the K option's words; NEW only raises
mem[S], SETUP/ROLLUP (mark/release) lower it again. The script builds an
instrumented copy of cc.pas in build/tmp: every NEW is wrapped as
_( hw0; new(...); hw(k) _), k the site, which takes SETUP before and after
and keeps a stack of the live allocations (an allocation pops those at or
above its address, freed by a rollup). Reports go through prErr, the only
output that does not go into the autocode stream, as ЛЕКС=<number>.

Two runs: the first finds the fullest point P; the second, when the first
free word first reaches P, reports the words and records live per site
(ЛЕКС = site*10^9 + records*10^5 + words) and its СТР= line, the line
of SRC being compiled there.
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
LOG = 1500                                   # live allocations at most: the globals
                                             # must stay within short addresses (07777)


def instrument(s, kwords, stop):
    """cc.pas text -> the instrumented copy and its NEW sites."""
    lines = s.split('\n')
    sites = []

    def routine(lineno):
        for i in range(lineno, -1, -1):
            m = re.search(r'_(?:proced|function) (\w+)', lines[i])
            if m:
                return m.group(1)
        return '?'
    out = []
    for i, l in enumerate(lines):
        def wrap(m):
            sites.append((len(sites) + 1, routine(i), i + 1, m.group(0)))
            return f'_( hw0; {m.group(0)}; hw({len(sites)}) _)'
        out.append(re.sub(r'\bnew\([^;()]*(?:;[^()]*)?\)', wrap, l))
    s = '\n'.join(out)
    s = s.replace('   pinN, pinR, pinB:int;',
                  f'   hiw, low, bef:word; logN, stopAt, atLine, hk, atN, maxN:int;\n'
                  f'   logE:_array [1..{LOG}] _of int; siteW, siteN, siteC:_array [1..30] _of int;\n'
                  '   pinN, pinR, pinB:int;', 1)
    hw = f"""(* L 2 *) _proced hw0; _( setup(bef.id) _);
(* L 2 *) _proced hw(k:int);
_var w:word; i:int; _(
 setup(w.id);
 siteC[k] := siteC[k]+1;
 % an entry is site*2^21 + size*2^15 + address, kept small (below 2^26)
 _while (logN > 0) & (logE[logN] _mod 32768 >= bef.i) _do logN := logN-1;
 _if logN < {LOG} _then _( logN := logN+1; logE[logN] := (k*64+(w.i-bef.i))*32768+bef.i _);
 _if w.i > hiw.i _then hiw.i := w.i;
 _if logN > maxN _then maxN := logN;
 _if (stopAt # 0) & (w.i >= stopAt) _then _(
   stopAt := 0;
   i := 1;
   _while i <= 30 _do _( siteW[i] := 0; siteN[i] := 0; i := i+1 _);
   i := 1;
   _while i <= logN _do _(
     w.i := logE[i] _div 32768;
     siteW[w.i _div 64] := siteW[w.i _div 64] + w.i _mod 64;
     siteN[w.i _div 64] := siteN[w.i _div 64] + 1;
     i := i+1
   _);
   atLine := lineNum;
   atN := logN
 _)
_);
"""
    i = s.index('_function shw(w, k:int):int;')
    s = s[:i] + hw + s[i:]
    assert ' maxerr := 10;' in s
    s = s.replace(' maxerr := 10;', ' maxerr := 1000;', 1)   # the report is many messages
    s = s.replace(' exitLab := O; heapUse := F;',
                  f' setup(low.id); hiw.i := low.i; logN := 0; atLine := 0; maxN := 0; stopAt := {stop};'
                  ' exitLab := O; heapUse := F;', 1)
    old = "   % print a last line without '\\n': АДСИС's OUTPUT holds one when its"
    assert old in s
    s = s.replace(old, f"""   % prErr rewrites OUTPUT, so only some 17 messages show: few, one a site
   _if atLine = 0 _then _(
     prErr(sLEX, low.i-2+{kwords}-hiw.i);    % words left at the fullest
     prErr(sLEX, hiw.i)
   _) _else _(
     prErr(sLEX, atLine);
     prErr(sLEX, 90000000+atN);
     atN := 0; maxN := 0;
     hk := 1;
     _while hk <= 30 _do _(
       _if siteW[hk] >= 20 _then prErr(sLEX, hk*100000000+siteN[hk]*10000+siteW[hk])
       _else _( atN := atN+siteN[hk]; maxN := maxN+siteW[hk] _);
       hk := hk+1
     _);
     prErr(sLEX, 3100000000+atN*10000+maxN)   % the rest, as site 31
   _);
""" + old, 1)
    return s, sites


def run(src, s):
    tmp = ROOT / 'build/tmp'
    tmp.mkdir(parents=True, exist_ok=True)
    (tmp / 'cc-heap.pas').write_text(s)
    img = tmp / 'cc-heap.img'
    r = subprocess.run([sys.executable, str(ROOT / 'tools/pult.py'), 'build', str(tmp / 'cc-heap.pas'),
                        '-o', str(img)], capture_output=True, text=True)
    if r.returncode:
        sys.exit(r.stdout + r.stderr)
    r = subprocess.run([sys.executable, str(ROOT / 'tools/pult.py'), 'run', '--raw', '--timeout', '900',
                        '--cc', str(img), str(src)], capture_output=True, text=True)
    return re.findall(r'ОШ\.ЛЕКС=(-?\d+) СТР\.=(\d+)', r.stdout), r.stdout


def main():
    src = Path(sys.argv[1] if len(sys.argv) > 1 else ROOT / 'cc.c')
    pas = (ROOT / 'cc.pas').read_text()
    k = int(re.match(r'\(\*=[^*]*?\bk(\d+)', pas).group(1))
    kuse = int(sys.argv[2]) if len(sys.argv) > 2 else k - 1
    pas = re.sub(r'\bk\d+', f'k{kuse}', pas, count=1)
    kwords = kuse * 1024
    s, sites = instrument(pas, kwords, 0)
    vals, out = run(src, s)
    if len(vals) < 2:
        sys.exit('no report:\n' + out[-2000:])
    free, peak = int(vals[-2][0]), int(vals[-1][0])
    print(f'{src.name}: heap {kwords} words, {kwords - free} used at the fullest, '
          f'{free} left ({100 * free / kwords:.1f}%)')
    s, sites = instrument(pas, kwords, peak)
    vals, out = run(src, s)
    nums = [int(v) for v, line in vals]
    rows = {v // 100000000: (v // 10000 % 10000, v % 10000) for v in nums if v >= 100000000}
    if not rows:
        sys.exit('no breakdown:\n' + out[-2000:])
    at = [v for v in nums if v < 90000000][-1]
    live = [v - 90000000 for v in nums if 90000000 <= v < 100000000]
    print(f'live at the fullest (compiling {src.name} line {at}):')
    for k in sorted(rows, key=lambda k: -rows[k][1]):
        n, w = rows[k]
        where = 'the rest' if k == 31 else f'site {k:2d} {sites[k - 1][1]} (cc.pas:{sites[k - 1][2]}) {sites[k - 1][3]}'
        print(f'  {w:5d} words {n:4d} records  {where}')
    print(f'  {sum(w for n, w in rows.values()):5d} words in all, {sum(n for n, w in rows.values())} of '
          f'{live[-1] if live else "?"} live records')


if __name__ == '__main__':
    main()
