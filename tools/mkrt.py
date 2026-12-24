#!/usr/bin/env python3
"""Make the СИ runtime: АДСИС (page 36, 074000-075777) with printf and
files put in the place of its Pascal-only parts (doc/runtime.md).

  tools/mkrt.py [siads.itm] [-o build/siads.img] [--page build/siads-page.bin]
  tools/mkrt.py --refs

--refs lists the words that refer to FREE or VECTOR from outside them: the
code of АДСИС that stays (by re-pult's syms/АДСИС.sym), СБОЙ (76000-77777)
and ПАСК, each half of each word decoded as an address (data words give
false hits, which are to be looked at).

siads.itm is ITM autocode (`%` starts a comment to the end of the line;
it is stripped, since ITM has no line comments). It is translated by the
2148 АИТМ under dispak, and the words of 074000-075777 are read from the
listing (key П). Every such word must lie in FREE: the ranges of АДСИС that
no C program, ПАСК or the C-built translator runs (tools/adscov.py over
`make test` and checkself) and that no kept word refers to, plus the vector
slots of the Pascal entries given up.

The output is one zone, the archive file СИАДС: runs of words, each after
a header word ((1-n) & 077777) << 24 | address, and a zero word at the end.
The start-up of a program that uses the runtime reads it into page 34 and
copies the runs into page 36, so the words ПАСК and the translator set in
АДСИС (the stream descriptors, the heap pair) stay as they were.
--page writes the whole patched page too (for tools/profile.py, ADSIS_BIN).
"""
import argparse
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ADSIS = Path(os.environ.get("ADSIS_BIN",
                            Path.home() / "git/leobru/re-pult/images/2248/АДСИС.bin"))
DISPAK = os.environ.get("DISPAK", "dispak")

# Pascal-only parts: typed files (RF, buffers, REWRITE, VR), PF/GF and
# packing, RC, BIND (Ф), RSR and sets; the width printers of characters
# and booleans; the index error OV (СИ never checks bounds); the REAL
# comparisons with a tolerance (СР, АВ, ОВ: СИ compares reals itself).
# What stays: СПЛ, СПТ (74666-74714) and 74654, which ПАСК calls; 75074
# (real printing reads it); 75245-75250 (75255 prints 75250); 75273-75274
# (G75273, the return of 75323, WA's printer, which is freed: unchecked);
# 75770-75777, where ПАСК keeps a word (75777). 75416-75417 (the boolean
# texts) and 75673-75674 are free: only freed code read them. INTEGER
# (75422, 75424-75472) is rewritten in place, its entry 75442 kept; 75420,
# 75421, 75423 and 75473 stay, as REAL, 75301/75303 and СБОЙ read them.
# tools/mkrt.py --refs
FREE = [(0o74362, 0o74653), (0o74655, 0o74665), (0o74715, 0o75073),
        (0o75241, 0o75244), (0o75270, 0o75272), (0o75275, 0o75300),
        (0o75314, 0o75316),
        (0o75400, 0o75417), (0o75650, 0o75767),
        (0o75422, 0o75422), (0o75424, 0o75472),  # INTEGER, rewritten
        (0o75236, 0o75237),                     # DISPOSE's lists
        (0o75317, 0o75350),                     # WA, OWA: СБОЙ's Pascal dump
        (0o75365, 0o75376),                     # ГГ, rewritten
        (0o75074, 0o75074), (0o75473, 0o75647)]  # REAL printing: the program's ftoa
# the vector slots of those entries, and of 74013 and 74015, which only
# the typed files and RC call
VECTOR = [0o74071, 0o74073, 0o74100, 0o74102, 0o74076, 0o74105,
          0o74013, 0o74015, 0o74035, 0o74040, 0o74041, 0o74042, 0o74055,
          0o74061, 0o74062, 0o74063, 0o74064, 0o74065, 0o74066, 0o74072,
          0o74074, 0o74101, 0o74103, 0o74110, 0o74111, 0o74112]

# the 2148 АИТМ from ЛЕНТ 40(2148), as ~/.claude/skills/itm-autocode's
# itmjob.py loads it; the text follows А0
# The text goes to memory from 07000 and cell 3 gets 06776 + N, N its words:
# the translator then copies it to the drum itself, whatever its length
# (re-aitm tools/itmdeck.py). The usual entry, text at 020000 and one Э70
# to drum 23 zone 0, keeps only 02000 words: past some 6100 characters the
# text wrapped round, and АИТМ reported errors (02, 06, 40, 41) all over it.
HEADER = """ШИФР 419900000012^
АЦП 10^
ТРАК 32^
ЛИСТ 0-24^
ВХОД 4237^
ФИЗО МБ21^
РОСП 0^
ЛЕНТ 40(2148)^
ВРЕМ 600^
СПЕЦ^
Е
В 3
С %s
В 4237
К 00 000 0000
К 00 010 4243 00 050 0112
К 00 070 4244
К 00 010 0003 00 30 06770
С 0000 0000 0040 0010
С 4014 0301 0021 0111
С 0000 1000 0023 0000
В 7000
А0
"""

CMD = r'(\d\d) (\d{2,3}) (\d{4,5})'
WORD = re.compile(r'(\d{5})  ' + CMD + ' ' + CMD + r'\s*$')


def half(r, op, a):
    """format 1: a 3-digit opcode over a 12-bit address; format 2: 2 digits, 15 bits"""
    return int(r, 8) << 20 | int(op, 8) << (12 if len(op) == 3 else 15) | int(a, 8)


RE_PULT = ADSIS.parent.parent.parent


def image(path):
    d = Path(path).read_bytes()
    return [int.from_bytes(d[i:i + 6], "big") for i in range(0, len(d), 6)]


def target(h):
    """the address a 24-bit instruction names: 15 bits in format 2, 12 bits
    and the 070000 of S in format 1"""
    if h & (1 << 19):
        return h & 0o77777
    return (h & 0o7777) + (0o70000 if h & (1 << 18) else 0)


def refs():
    code = set()
    for line in open(RE_PULT / "syms/АДСИС.sym", encoding="utf-8"):
        p = line.split()
        if len(p) >= 2 and p[1] == "C":
            x, _, y = p[0].partition("-")
            code.update(range(int(x, 8), int(y or x, 8) + 1))
    sources = [("АДСИС", 0o74000, image(ADSIS), lambda a: a in code and not allowed(a)),
               ("СБОЙ", 0o76000, image(RE_PULT / "images/2248/СБОЙ.bin"), lambda a: True),
               ("ПАСК", 0, image(RE_PULT / "images/2248/ПАСК.bin"), lambda a: True)]
    n = 0
    for name, base, words, use in sources:
        for i, w in enumerate(words):
            a = base + i
            if not use(a):
                continue
            for h in (w >> 24, w & 0o77777777):
                t = target(h)
                if 0o74000 <= t <= 0o75777 and allowed(t):
                    print("%s %05o %016o -> %05o" % (name, a, w, t))
                    n += 1
    return n


def allowed(a):
    return a in VECTOR or any(x <= a <= y for x, y in FREE)


def assemble(src):
    text = "\n".join(line.split("%")[0].replace(" ", "") for line in
                     Path(src).read_text(encoding="utf-8").splitlines())
    text = re.sub(r"\n\s*\n", "\n", text).strip()
    with tempfile.TemporaryDirectory() as d:
        job = Path(d) / "rt.b6"
        body = "П\n" + text
        n = "%016o" % (0o6776 + len(body) // 6 + 0o100)   # with a margin
        job.write_text(HEADER % " ".join(n[i:i + 4] for i in range(0, 16, 4))
                       + body + "_$\nЕКОНЕЦ\n", encoding="utf-8")
        r = subprocess.run(["timeout", "120", DISPAK, str(job)], capture_output=True)
    out = r.stdout.decode("utf-8", errors="replace")
    errs = [l for l in out.splitlines() if "ОШИБКА" in l]
    words, twice = {}, []
    for line in out.splitlines():
        m = WORD.search(line)
        if m:
            g = m.groups()
            if int(g[0], 8) in words:           # a block ran into the next
                twice.append(g[0])
            words[int(g[0], 8)] = half(*g[1:4]) << 24 | half(*g[4:7])
    if twice:
        sys.exit("mkrt: words placed twice: " + " ".join(twice))
    end = re.findall(r"^ *(\d{5}): \d\d 074", out, re.M)
    if errs or not end or end[-1] != "00100":
        sys.exit("mkrt: АИТМ failed\n" + "\n".join(errs) + "\n" + out[-3000:])
    words.pop(0o100, None)                      # the start for АИТМ
    check_entries(out)
    return words


# the runtime's entries and the names cc.pas's header gives their addresses
# under (`РRNТF=74413,...`): compiled C calls them directly, not through a
# vector slot, so they must not move unnoticed
ENTRIES = {'ЕФИ': 'FILES', 'ЕТФ': 'ТМРFL', 'ЕРВ': 'RЕWND', 'ЧПФ': 'ПФ', 'ТЕ': 'Ф', 'ЕПЧ': 'РRNТF', 'ЕЗП': 'РUТС', 'ЕФП': 'FРRNТ', 'ЕЧТ': 'GЕТС', 'ЕОТ': 'FОРЕN', 'ЕЗК': 'FСLОS'}


def check_entries(out):
    text = (ROOT / "cc.pas").read_text(encoding="utf-8")
    bad = []
    for label, name in ENTRIES.items():
        m = re.search(r"(?:^|\s)%s: .*?(\d{5})  \d\d \d" % label, out, re.M)
        n = re.search(re.escape(name) + r"=(\d{5})", text)
        if not m or not n or m.group(1) != n.group(1):
            bad.append("%s=%s (%s)" % (name, m and m.group(1), label))
    if bad:
        sys.exit("mkrt: cc.pas must give " + ", ".join(bad))


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("src", nargs="?", default=str(ROOT / "siads.itm"))
    ap.add_argument("-o", default=str(ROOT / "build/siads.img"))
    ap.add_argument("--page", default=str(ROOT / "build/siads-page.bin"))
    ap.add_argument("--refs", action="store_true")
    a = ap.parse_args()
    if a.refs:
        refs()
        return
    words = assemble(a.src)
    bad = sorted(x for x in words if not allowed(x))
    if bad:
        sys.exit("mkrt: words outside the freed ranges: "
                 + " ".join("%05o" % x for x in bad))
    runs = []
    for x in sorted(words):
        if runs and x == runs[-1][0] + len(runs[-1][1]):
            runs[-1][1].append(words[x])
        else:
            runs.append((x, [words[x]]))
    zone = []
    for x, ws in runs:
        zone.append(((1 - len(ws)) & 0o77777) << 24 | x)
        zone += ws
    zone.append(0)
    if len(zone) > 1024:
        sys.exit(f"mkrt: {len(zone)} words do not fit in a zone")
    Path(a.o).parent.mkdir(exist_ok=True)
    Path(a.o).write_bytes(b"".join(w.to_bytes(6, "big") for w in zone + [0] * (1024 - len(zone))))
    page = bytearray(ADSIS.read_bytes())
    for x, w in words.items():
        page[(x - 0o74000) * 6:(x - 0o74000) * 6 + 6] = w.to_bytes(6, "big")
    Path(a.page).write_bytes(page)
    free = sum(y - x + 1 for x, y in FREE)
    used = sum(1 for x in words if not x in VECTOR)
    print(f"{a.o}: {len(words)} words in {len(runs)} runs, "
          f"{used} of the {free} freed words used")


if __name__ == "__main__":
    main()
