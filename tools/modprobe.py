#!/usr/bin/env python3
"""modprobe.py TEXT.itm [--lib VOL] [--zagr IMG]: AITM's module
library (key Р, unit 067) inside ПУЛЬТ, the first step of building cc.c in
parts.

A translator that only prints TEXT (ITM autocode, keys first, without the
closing `!`) is built from C (build/fake.c, by build/cc.img) and run as
СИТРАН by `си` in a ПУЛЬТ session whose job also mounts VOL (default: a
zeroed copy of re-aitm's 2222) on unit 067, writable. ПАСК hands the text to
its АИТМ (2248:01007-01013), so key `РАГК,ИМЯ!` stores the module there.
With --zagr IMG (re-aitm zagr/parts/zagr.new, one zone), IMG becomes the
fake translator's second zone, which ПАСК loads into page 1 with its
instruction tags, and the translator first writes that page to drum unit
010 zone 014: ПАСК puts its АИТМ in zones 6-12 of that unit, and ЗАВЕР
reads the linking loader from zone 014 (0010000000100014; the copy re-aitm
documents reads physical drum 21 instead).
Prints the session, then the library catalogue
(re-aitm tools/vol.py). The library volume ends up in build/modprobe.vol.
"""
import argparse
import re
import shutil
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import pult  # noqa: E402

ROOT = pult.ROOT
BUILD = pult.BUILD
REAITM = Path.home() / "git/re-aitm"
ZONE_BYTES = pult.ZONE_BYTES


def fake_source(text, zagr=False):
    """A C program that prints TEXT as autocode and ends as СИТРАН does."""
    lit = text.replace("\\", "\\\\").replace('"', '\\"').replace("\n", "")
    parts = [lit[i:i + 300] for i in range(0, len(lit), 300)]
    puts = "\n".join(f'  putstr(/*=A0*/ "{p}");' for p in parts)
    # Э70: zone write, unit 010 zone 014, from page 1
    drum = ("  *(unsigned *)07700 = 010000100014;\n"
            '  asm("Э0707700=,");\n') if zagr else ""
    return f"""int main()
{{
{drum}{puts}
  putstr(/*=A0*/ "\\1400000000");
  asm("СЧ=,ПБZ0=,");
}}
"""


class LibSession(pult.Session):
    def __init__(self, vol):
        super().__init__()
        shutil.copyfile(vol, self.disks / "2222")
        b6 = (ROOT / "pult.b6").read_text()
        b6 = b6.replace("лент 57(2248-1000)^", "лент 57(2248-1000)^\nлент 67(2222-ЗП)^")
        self.b6 = self.home / "pult67.b6"
        self.b6.write_text(b6)

    def dispak(self, text, timeout=120):
        self.log.append("<<< " + text)
        r = subprocess.run([pult.DISPAK, str(self.b6)], env=self.env, cwd=self.home,
                           input=text.encode(), capture_output=True, timeout=timeout)
        out = r.stdout.decode("utf-8", errors="replace")
        self.log.append(out)
        return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("text")
    ap.add_argument("--lib", help="volume for unit 067 (default: zeroed 2222)")
    ap.add_argument("--zagr", help="the linking loader's zone")
    args = ap.parse_args()
    text = Path(args.text).read_text()
    fake = BUILD / "fake.c"
    fake.write_text(fake_source(text, bool(args.zagr)))
    r = subprocess.run([sys.executable, str(ROOT / "tools/pult.py"), "build", str(fake),
                        "-o", str(BUILD / "fake.img")], capture_output=True, text=True)
    print(r.stdout + r.stderr, end="")
    if r.returncode:
        sys.exit(1)
    if args.zagr:
        img = (BUILD / "fake.img").read_bytes()
        assert len(img) == ZONE_BYTES, "the fake translator is more than a zone"
        z = Path(args.zagr).read_bytes()
        assert len(z) == ZONE_BYTES, args.zagr
        (BUILD / "fake.img").write_bytes(img + z)
    vol = args.lib
    if not vol:
        vol = BUILD / "zero.vol"
        if not vol.exists():
            vol.write_bytes(bytes(len((REAITM / "2222").read_bytes())))
    with LibSession(vol) as s:
        files = [f for f in pult.c_files(fake, BUILD / "fake.img") if f[0] != "сипреп"]
        s.put_source(ROOT / "tests/c/01_putchar.c", files)
        out = s.dispak("арх вася,50,100\nси нов\n" + "\n" * 4 + "конец\n")
        print(out)
        shutil.copyfile(s.disks / "2222", BUILD / "modprobe.vol")
    r = subprocess.run([sys.executable, str(REAITM / "tools/vol.py"), str(BUILD / "modprobe.vol")],
                       capture_output=True, text=True)
    print(r.stdout[:3000] + r.stderr[-2000:])


if __name__ == "__main__":
    main()
