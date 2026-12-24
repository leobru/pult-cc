#!/usr/bin/env python3
"""Make СИ, the C driver: a copy of ПАСК (2248 zone 01050) whose default
translator is the archive file СИТРАН instead of u40 zones 0101-0114.

  tools/mksi.py [-o build/si.img]

ПАСК can already run from an archive: its word 7 carries the ::: tag that
БАВТ requires, and its start copies the zone into page 33 with Э75.
ПАСК also has the option КОМП NAME, which looks NAME up in the current
archive (filenm, 00273) and stores the result in the translator descriptor
pascmp (01144: name, НУЗЗЗЗ, length). СИ changes:

  01144  name КВСЕ -> СИТРАН
  01145  НУЗЗЗЗ 400101 -> 0, meaning "not looked up yet"
  00472  rdpasc: `сч tpflag; по skip` -> `пб 1700`
  01700  hook in the free area (пам 310 at 01440-01747): first the
         replaced test (no translation: go to skip, 00526); then, if
         pascmp's НУЗЗЗЗ is still 0 (no КОМП option), look the name up with
         filenm as КОМП does, which returns to 00473. A missing СИТРАН
         ends with filenm's own message.
  01706  a second pass (doc/driver.md, "The preprocessor"): СИТРАН comes
         here when it meets a directive. Runs the archive file СИПРЕП with
         the source as INPUT and drum 25 as OUTPUT, then goes on at 00472,
         which starts СИТРАН again, now with drum 25 as INPUT.

Addresses are offsets in the zone; the code runs at 066000 with M6 = 066000.
Every patched word is checked against its old value first.
"""
import argparse
import os
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
SYSTEM = Path("/usr/local/share/besm6")

G = ('0123456789+-/,. ' '⏨↑()×=;[]*‘’≠<>:'
     'АБВГДЕЖЗИЙКЛМНОП' 'РСТУФХЦЧШЩЫЬЭЮЯD'
     'FGIJLNQRSUVWZ‾⩽⩾' '∨∧⊃¬÷≡%◇|―_!"Ъ°′')


def gost(name):
    return int.from_bytes(bytes(G.index(c) for c in name.ljust(6)), "big")


def insn(left, right):
    return (left << 24) | right


def ins(m, op, a):
    """One 24-bit instruction; op is 000-017, 070 (short) or 020-037 with
    long=True below."""
    return (m << 20) | (op << 12) | a


def lng(m, op, a):
    return (m << 20) | (op << 15) | a


СЧ, ЗП, НТЖ, ИЛИ, УИ, СЧИ, Э70 = 0o10, 0, 0o12, 0o15, 0o40, 0o42, 0o70
МОДА, УИА, СЛИА, ПЕ, ПБ, ПВ = 0o22, 0o24, 0o25, 0o27, 0o30, 0o31
NOP = lng(0, МОДА, 0)

TRANSLATOR = "СИТРАН"
PREPROCESSOR = "СИПРЕП"
DRUM, DRUM_ZONES = 0o250000, 0o40       # the preprocessed text
PP, FILE, SAVE, D25, D25N = 0o1706, 0o1733, 0o1736, 0o1740, 0o1741
PASS = [
    (ins(6, СЧ, FILE), ins(6, ЗП, 0o32)),           # CMD := СИПРЕП
    (lng(6, МОДА, 0), lng(4, УИА, FILE)),           # descriptor to fill
    (lng(6, МОДА, 0), lng(3, УИА, PP + 4)),         # filenm returns below
    (lng(6, ПБ, 0o273), NOP),                       # filenm
    (ins(6, СЧ, FILE + 2), ins(6, НТЖ, 0o1213)),    # load it, as 00473 does
    (ins(0, УИ, 1), lng(1, СЛИА, 2)),
    (ins(6, СЧ, 0o1211), ins(6, ЗП, 0o403)),
    (ins(6, СЧ, FILE + 1), ins(6, ИЛИ, 0o403)),
    (lng(6, МОДА, 0), lng(0o14, ПВ, 0o376)),
    (ins(6, СЧ, 0o1161), ins(6, ЗП, SAVE)),         # OUTPUT: drum 25
    (ins(6, СЧ, 0o1162), ins(6, ЗП, SAVE + 1)),
    (ins(6, СЧ, D25), ins(6, ЗП, 0o1161)),
    (ins(6, СЧ, D25N), ins(6, ЗП, 0o1162)),
    (lng(6, МОДА, 0), lng(7, ПВ, 0o505)),           # set the streams
    (ins(6, СЧ, SAVE), ins(6, ЗП, 0o1161)),
    (ins(6, СЧ, SAVE + 1), ins(6, ЗП, 0o1162)),
    (ins(6, СЧ, D25), ins(6, ЗП, 0o1120)),          # СИТРАН's INPUT from now on
    (ins(6, СЧ, D25N), ins(6, ЗП, 0o1121)),
    (lng(4, УИА, 0o472), ins(0, СЧИ, 4)),           # where the program returns
    (ins(6, ЗП, 6), ins(6, Э70, 0o1201)),           # this page to drum 17:37
    (lng(0, ПБ, 7), NOP),
]
assert PP + len(PASS) == FILE and D25N < 0o1750
# The option ФАЙЛЫ N: the number of FILEs, in word 4 of the program (СИАДС's
# ЕФИ). ПАСК's table of options (00153-00236) is full, so its "no such
# option" (00137) comes here first; 00247 is its handler of a number
# option (ТЕЛЕ, ПЕЧ, ЛИСТ), which stores the number at М1 + М6.
OPT, NFILES = 0o1742, 0o1747
FILES = [
    (ins(6, СЧ, 0o32), ins(6, НТЖ, NFILES - 1)),    # the option word
    (lng(6, ПЕ, OPT + 3), lng(1, УИА, NFILES)),     # ФАЙЛЫ: its number here
    (lng(6, ПБ, 0o247), NOP),
    (lng(1, УИА, 5), lng(6, ПБ, 0o1022)),           # else, as ПАСК: error 5
]
assert OPT + len(FILES) == NFILES - 1 and D25N < OPT
PATCHES = [
    # (address, old, new)
    (0o0472, insn(0o30101116, 0o32600526), insn(0o33001700, 0o02200000)),
    (0o1144, gost("КВСЕ"), gost(TRANSLATOR)),
    (0o1145, 0o400101, 0),
    # ПАСК puts the signature РАSСАL (its 01243) in word 4 before it starts
    # the program, and on a crash СБОЙ then walks the stack as Pascal frames,
    # which a СИ program does not have: the store goes, and СБОЙ prints the
    # АВОСТ alone.
    # In its place word 4 gets the number of FILEs, 0 without ФАЙЛЫ.
    (0o0656, insn(0o30101243, 0o00000004), insn(ins(6, СЧ, NFILES), ins(0, ЗП, 4))),
    (0o0137, insn(lng(1, УИА, 5), lng(6, ПБ, 0o1022)), insn(lng(6, ПБ, OPT), NOP)),
    *((OPT + i, 0, insn(*w)) for i, w in enumerate(FILES)),
    (NFILES - 1, 0, gost("ФАЙЛЫ")),
    (0o1700, 0, insn(0o30101116, 0o32600526)),   # сч 1116(6); по 526(6)  no translation
    (0o1701, 0, insn(0o30101145, 0o32700473)),   # сч 1145(6); пе 473(6)  комп given
    (0o1702, 0, insn(0o30101144, 0o30000032)),   # сч 1144(6); зп 32(6)   CMD
    (0o1703, 0, insn(0o32200000, 0o22401144)),   # мода (6);   уиа 1144(4) descriptor
    (0o1704, 0, insn(0o32200000, 0o16400473)),   # мода (6);   уиа 473(3)  return
    (0o1705, 0, insn(0o33000273, 0o02200000)),   # пб 273(6)   filenm
    *((PP + i, 0, insn(*w)) for i, w in enumerate(PASS)),
    (FILE, 0, gost(PREPROCESSOR)),
    (D25, 0, DRUM),
    (D25N, 0, DRUM_ZONES),
]


def read_paskal():
    with tempfile.TemporaryDirectory() as tmp:
        out = Path(tmp) / "z.bin"
        subprocess.run(["besmtool", "dump", "2248", "--start=01050",
                        "--length=1", f"--to-file={out}"],
                       check=True, capture_output=True, env=dict(os.environ, HOME=tmp, BESM6_PATH=str(SYSTEM)))
        data = out.read_bytes()
    assert len(data) == 6144
    return [int.from_bytes(data[i:i + 6], "big") for i in range(0, 6144, 6)]


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-o", "--output", default=str(ROOT / "build/si.img"))
    args = ap.parse_args()
    words = read_paskal()
    for addr, old, new in PATCHES:
        if words[addr] != old:
            raise SystemExit(f"{addr:05o}: {words[addr]:016o}, expected {old:016o}")
        words[addr] = new
    Path(args.output).parent.mkdir(exist_ok=True)
    Path(args.output).write_bytes(b"".join(w.to_bytes(6, "big") for w in words))
    print(f"{args.output}: ПАСК with default translator {TRANSLATOR}, "
          f"{len(PATCHES)} words patched")


if __name__ == "__main__":
    main()
