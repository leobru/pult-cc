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


TRANSLATOR = "СИТРАН"
PATCHES = [
    # (address, old, new)
    (0o0472, insn(0o30101116, 0o32600526), insn(0o33001700, 0o02200000)),
    (0o1144, gost("КВСЕ"), gost(TRANSLATOR)),
    (0o1145, 0o400101, 0),
    (0o1700, 0, insn(0o30101116, 0o32600526)),   # сч 1116(6); по 526(6)  no translation
    (0o1701, 0, insn(0o30101145, 0o32700473)),   # сч 1145(6); пе 473(6)  комп given
    (0o1702, 0, insn(0o30101144, 0o30000032)),   # сч 1144(6); зп 32(6)   CMD
    (0o1703, 0, insn(0o32200000, 0o22401144)),   # мода (6);   уиа 1144(4) descriptor
    (0o1704, 0, insn(0o32200000, 0o16400473)),   # мода (6);   уиа 473(3)  return
    (0o1705, 0, insn(0o33000273, 0o02200000)),   # пб 273(6)   filenm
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
