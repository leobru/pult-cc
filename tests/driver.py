#!/usr/bin/env python3
"""Checks of the `си` driver beyond make test (doc/driver.md).

  python3 tests/driver.py      (make checkdriver)

1. `си нов` without СИТРАН in the archive prints «СИТРАН!» (the formatter
   shows `!` as `.I` without a terminal) and compiles nothing.
   `си нов - нтп` (no translation) does not need СИТРАН, as with ПАСК.
2. `си нов - комп аа` takes the translator from archive file АА.
3. `пас нов - комп ситран`, with the unmodified ПАСК, compiles C.
4. `пас нов - па зонгп ситран` builds cc.pas into СИТРАН inside ПУЛЬТ;
   the file equals build/cc.img except the date word 00002.
5. A source with a directive: СИПРЕП runs, also before the translator of
   `комп аа`; without it in the archive «СИПРЕП!» is printed; stock ПАСК,
   which cannot run it, gives the error ЛЕКС=10 and does not hang.
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from pult import BUILD, ZONE_BYTES, Session, extract  # noqa: E402

PUTCHAR = ROOT / "tests/c/01_putchar.c"
WANT = PUTCHAR.with_suffix(".expected").read_text()
SI = BUILD / "si.img"
CC = BUILD / "cc.img"
failed = 0


def check(name, ok, detail=""):
    global failed
    failed += not ok
    print(f"{'PASS' if ok else 'FAIL'} {name}" + ("" if ok else f"\n{detail}"), flush=True)


def session(cmd, files, src=PUTCHAR, timeout=60):
    with Session() as s:
        s.put_source(src, files)
        out = s.dispak(f"арх вася,50,100\n{cmd}\n" + "\n" * 8 + "конец\n", timeout)
        return s, out


_, out = session("си нов", [("си", SI)])
check("си without СИТРАН", re.search(r"СИТРАН *(!|\.I)", out) and "СИ-АВТОКОД" not in out, out)

_, out = session("си нов - нтп", [("си", SI)])
check("си - нтп without СИТРАН", "ВСЕ СДЕЛАНО" in out and "СИТРАН" not in out, out)

_, out = session("си нов - комп аа", [("си", SI), ("аа", CC)])
check("си - комп АА", extract(out) == WANT, out)

_, out = session("пас нов - комп ситран", [("ситран", CC)])
check("пас - комп СИТРАН", extract(out) == WANT, out)

PP = BUILD / "siprep.img"
RT = BUILD / "siads.img"
MACRO = BUILD / "driver_macro.c"
MACRO.write_text("#define N 6\nint main() { printi(N * 7); putchar('\\n'); return 0; }\n")

_, out = session("си нов", [("си", SI), ("ситран", CC), ("сипреп", PP), ("сиадс", RT)], MACRO)
check("си with a directive", extract(out) == "42\n", out)

_, out = session("си нов - комп аа", [("си", SI), ("аа", CC), ("сипреп", PP), ("сиадс", RT)], MACRO)
check("си - комп АА with a directive", extract(out) == "42\n", out)

_, out = session("си нов", [("си", SI), ("ситран", CC)], MACRO)
check("си without СИПРЕП", re.search(r"СИПРЕП *(!|\.I)", out) and "42" not in out, out)

_, out = session("пас нов - комп ситран", [("ситран", CC), ("сипреп", PP), ("сиадс", RT)], MACRO)
check("пас with a directive", "ЛЕКС=10" in out.translate(str.maketrans("E", "Е")), out)

with Session() as s:
    nzones = len(CC.read_bytes()) // ZONE_BYTES
    # the text as `pult.py build` puts it: spaces squeezed, % comments
    # dropped, := one byte; with the comments it no longer fits НОВ(30)
    s.put_source(ROOT / "cc.pas", [("ситран", CC)], ("-c", "-p", "-a"))
    out = s.dispak("арх вася,50,100\nпас нов - па зонгп ситран\nконец\n", timeout=300)
    m = re.search(r"ЗАПИСЬ (\d+) ЗОН С 50(\d+) ЗОНЫ\(СИТРАН", out)
    ok = m and int(m.group(1), 8) == nzones
    if ok:
        got, ref = s.dump("2345", int(m.group(2), 8), nzones), CC.read_bytes()
        diff = [f"{i // 6:05o}" for i in range(0, len(ref), 6)
                if i != 12 and got[i:i + 6] != ref[i:i + 6]]
        ok = not diff
        out = f"words differ: {' '.join(diff[:20])}"
    check("зонгп ситран equals build/cc.img", ok, out)

sys.exit(1 if failed else 0)
