#!/usr/bin/env python3
"""Compares pc.c, the Pascal-autocode translator in C, with the installed one
(КВСЕ, 2248:01101-01114): each Pascal source is compiled by both, and the
programs' images must be the same word for word except the date (00002).

  python3 tests/pascmp.py [SRC.pas ...]      (make checkpas)

By default: tests/pascmp/*.pas, tests/pascal/*.pas and, where they are,
pasauto-re's test, lazy and pretty (PASAUTO_RE, default
~/git/besm6/pasauto-re) and re-pult's pascal/*.pas (RE_PULT, default
~/git/leobru/re-pult: СЕРВИС, ЧИСТКА, ДЖИН and the others; a source КВСЕ
does not compile is skipped). build/pc.img must exist (make build/pc.img).

On a difference the source is compiled again by both with the option L+ (the
autocode's `П` key: АИТМ lists the whole text), and the first differing
lines of the two listings are printed under their routine's header.
"""
import os
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PC = ROOT / "build/pc.img"
RE = Path(os.environ.get("PASAUTO_RE") or Path.home() / "git/besm6/pasauto-re")
RP = Path(os.environ.get("RE_PULT") or Path.home() / "git/leobru/re-pult")
sys.path.insert(0, str(ROOT / "tools"))
from pult import Session  # noqa: E402
WORDLINE = re.compile(r"^ +\S.*  [0-7]{5}  [0-7]{2} ")
HEADER = re.compile(r"К; +\S+:")


def listing(src, translator):
    """The word lines of АИТМ's listing of SRC compiled with L+."""
    text = Path(src).read_text(encoding="utf-8")
    m = re.search(r"\(\*=([^*]*)\*\)", text)
    text = text[:m.end(1)] + ",L+" + text[m.end(1):] if m else "(*=L+*)" + text
    with tempfile.TemporaryDirectory() as d:
        lsrc = Path(d) / Path(src).name
        lsrc.write_text(text, encoding="utf-8")
        with Session(translator) as s:
            s.put_source(lsrc, [], ("-c", "-p", "-a"))
            out = s.dispak("арх вася,50,100\nпас нов - па зонгп 500300 20\n" + "\n" * 8
                           + "конец\n", timeout=300, native=False)
    return [l for l in out.replace("\r", "").splitlines() if WORDLINE.match(l)]


def first_diff(src):
    """The first differing listing lines of КВСЕ's and pc's, with the header."""
    k, p = listing(src, None), listing(src, PC)
    i = next((i for i in range(min(len(k), len(p))) if k[i] != p[i]), min(len(k), len(p)))
    if i == len(k) == len(p):
        return "    the listings are the same (a difference outside the text: pool, header)"
    head = next((k[j] for j in range(i, -1, -1) if j < len(k) and HEADER.search(k[j])), "")
    lines = [f"    at listing line {i + 1} of {len(k)} (КВСЕ) and {len(p)} (pc)", "    " + head.rstrip()]
    lines += ["    К: " + l.rstrip() for l in k[i:i + 4]]
    lines += ["    pc: " + l.rstrip() for l in p[i:i + 4]]
    return "\n".join(lines)


def build(src, img, translator=None):
    cmd = [sys.executable, str(ROOT / "tools/pult.py"), "build", str(src), "-o", str(img)]
    if translator:
        cmd += ["--translator", str(translator)]
    r = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT)
    return Path(img).exists(), (r.stdout + r.stderr).strip().splitlines()[-1:]


def words(img):
    b = Path(img).read_bytes()
    return [int.from_bytes(b[i:i + 6], "big") for i in range(0, len(b), 6)]


def compare(src):
    with tempfile.TemporaryDirectory() as d:
        k, p = Path(d) / "k.img", Path(d) / "p.img"
        okk, mk = build(src, k)
        okp, mp = build(src, p, PC)
        if not okk:
            return f"SKIP {src.name}: no image with КВСЕ here ({' '.join(mk)})"
        if not okp:
            return f"FAIL {src.name}: pc.img does not compile it ({' '.join(mp)})\n" + first_diff(src)
        wk, wp = words(k), words(p)
        diff = [i for i in range(max(len(wk), len(wp)))
                if i != 2 and (wk[i:i + 1] or [None]) != (wp[i:i + 1] or [None])]
        if diff:
            return f"FAIL {src.name}: {len(diff)} words differ: " + \
                " ".join("%05o" % i for i in diff[:12]) + "\n" + first_diff(src)
        return f"PASS {src.name}"


def main():
    srcs = [Path(a) for a in sys.argv[1:]] or [
        *sorted((ROOT / "tests/pascmp").glob("*.pas")),
        *sorted((ROOT / "tests/pascal").glob("*.pas")),
        *[RE / f"{n}.pas" for n in ("test", "lazy", "pretty") if (RE / f"{n}.pas").exists()],
        *sorted((RP / "pascal").glob("*.pas"))]
    with ThreadPoolExecutor(4) as ex:
        res = list(ex.map(compare, srcs))
    for r in res:
        print(r)
    failed = sum(r.startswith("FAIL") for r in res)
    print(f"{len(res) - failed}/{len(res)} passed or skipped")
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
