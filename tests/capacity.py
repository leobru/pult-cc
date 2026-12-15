#!/usr/bin/env python3
"""Capacity check: compile and run a generated C program about the size of
the compiler's own source (75 functions, 1900 lines, 95000 bytes, about
2000 autocode labels, 150 multi-character enum constants, a 4096-word
global array).

  tests/capacity.py [--functions N] [--keep FILE]

AITM's name table overflowed with about 2000 labels in one block; since
each function is its own autocode block, as in Pascal-autocode, the labels
of a function leave the table at its end. The program prints one number.
"""
import argparse
import random
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def generate(nfunc):
    random.seed(1)
    out = ["enum {" + ", ".join("K%d = 'К%d'" % (i, i) for i in range(150)) + "};",
           "struct inst { struct inst *nxt; int au, m, op, a; };",
           "struct expr { int ek, off, reg; struct id *ty; struct inst *in; int inv; };",
           "struct id { int nm, lev; struct id *nxt, *bas; int cl; union {"
           " struct { int sz, k, lo, hi; }; struct { struct id *vty; int off2, trace; }; }; };",
           "int pool[4096]; struct id *idt[128]; int v%s;" % ", v".join(str(i) for i in range(60))]
    for f in range(nfunc):
        out.append("int f%d(int a, int b, struct expr *e)\n{\n  int i, j, k;\n"
                   "  struct inst *p;\n  i = 0; j = 0;" % f)
        for line in range(18):
            r = random.random()
            if r < 0.3:
                out.append("  if (a == K%d) { e->off = b + %d; e->ek = a; return f%d(b, a, e); }"
                           % (random.randrange(150), line, max(0, f - 1)))
            elif r < 0.6:
                out.append("  while (i < %d) { pool[i] = v%d + i * %d; i++; }"
                           % (random.randrange(100), random.randrange(60), line))
            elif r < 0.8:
                a = random.randrange(150)
                b = (a + 1 + random.randrange(149)) % 150
                out.append("  switch (a) { case K%d: j = 1; break; case K%d: j = 2; break;"
                           " default: j = 3; }" % (a, b))
            else:
                out.append("  p = e->in; while (p) { p->a = p->op ^ K%d; p = p->nxt; }"
                           % random.randrange(150))
        out.append("  return i + j;\n}")
    out.append("int main() { struct expr e; e.in = 0; printi(f%d(1, 2, &e)); putchar('\\n'); }"
               % (nfunc - 1))
    return "\n".join(out) + "\n"


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--functions", type=int, default=75)
    ap.add_argument("--keep", type=Path, default=ROOT / "build/capacity.c")
    args = ap.parse_args()
    args.keep.parent.mkdir(parents=True, exist_ok=True)
    args.keep.write_text(generate(args.functions))
    r = subprocess.run([sys.executable, str(ROOT / "tools/pult.py"), "run", "--timeout", "800",
                        str(args.keep)], capture_output=True, text=True)
    lines = [l for l in r.stdout.splitlines() if l.strip()]
    ok = r.returncode == 0 and not any("ОШИБ" in l for l in lines) \
        and any(re.fullmatch(r"-?\d+", l.strip()) for l in lines)
    print("PASS" if ok else "FAIL", "capacity", args.functions, "functions")
    if not ok:
        print(r.stdout[-3000:], r.stderr[-2000:])
        sys.exit(1)


if __name__ == "__main__":
    main()
