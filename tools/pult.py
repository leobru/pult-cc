#!/usr/bin/env python3
"""Build the translator and run programs under ПУЛЬТ on private volumes.

Every run gets a fresh HOME under build/tmp with private copies of the
volumes it writes, so the user's disks and input queue are never touched.
The source disks are hashed before and after each run.

  tools/pult.py build [SRC] [-o IMG] [--compare]
      Compile SRC (default cc.pas) with the installed Pascal translator
      (пас ... зонгп 500300 14) and save the 014-zone image to IMG
      (default build/cc.img). --compare checks it word by word against
      the installed translator, 2248:01101-01114; with --expect FILE,
      exactly the word addresses listed in FILE must differ.
      --translator IMG compiles with IMG installed (see run); --same-as IMG
      requires the result to equal IMG except the date word 00002.
  tools/pult.py test [TEST ...]
      Run tests/pascal/*.pas with the installed translator and
      tests/c/*.c with build/cc.img (or both with --translator IMG); compare the
      output with the .expected file beside each test. With a .diagnostics
      file instead, each of its lines must occur in the session output.
  tools/pult.py run SRC [--translator IMG] [--keep-log LOG] [-- ПАС options]
      Compile and run SRC with `пас`. With --translator, IMG is first
      written over u40 0101-0114 of a private copy of 2248, so `пас`
      runs that translator. Prints the program output (see extract()).
"""
import argparse
import hashlib
import os
import re
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "build"
SYSTEM = Path("/usr/local/share/besm6")
SEED_2345 = Path(os.environ.get("PULTCC_2345", str(Path.home() / ".besm6/2345")))
DISPAK = os.environ.get("DISPAK", "dispak")
TRANSLATOR_ZONE = 0o1101          # physical zone of u40 0101 on 2248
TRANSLATOR_ZONES = 0o14
ZONE_BYTES = 6144
ARCHIVE_SRC_ZONE = 0o101          # first zone of archive file НОВ
ARCHIVE_SRC_MAX = 0o30            # its length, from `з нов(30)`
IMAGE_ZONE = 0o300                # зонгп target, u50 z0300


def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def togost():
    exe = BUILD / "togost"
    src = ROOT / "tools/togost.c"
    if not exe.exists() or exe.stat().st_mtime < src.stat().st_mtime:
        BUILD.mkdir(exist_ok=True)
        subprocess.run([os.environ.get("CC", "cc"), "-O2", "-o", str(exe), str(src)],
                       check=True)
    return exe


class Session:
    """A private HOME with copies of 2345 (and optionally 2248)."""

    def __init__(self, translator=None):
        BUILD.mkdir(exist_ok=True)
        (BUILD / "tmp").mkdir(exist_ok=True)
        self.guard = [SYSTEM / "2248", SEED_2345]
        self.before = {p: sha(p) for p in self.guard}
        self.tmp = tempfile.TemporaryDirectory(prefix="pult-", dir=BUILD / "tmp")
        self.home = Path(self.tmp.name)
        self.disks = self.home / ".besm6"
        self.disks.mkdir()
        shutil.copyfile(SEED_2345, self.disks / "2345")
        self.env = dict(os.environ, HOME=str(self.home),
                        BESM6_PATH=f"{self.disks}:{SYSTEM}")
        self.log = []
        if translator is not None:
            image = Path(translator).read_bytes()
            if len(image) != TRANSLATOR_ZONES * ZONE_BYTES:
                sys.exit(f"{translator}: {len(image)} bytes, "
                         f"expected {TRANSLATOR_ZONES * ZONE_BYTES}")
            shutil.copyfile(SYSTEM / "2248", self.disks / "2248")
            self.besmtool("write", "2248", f"--start=0{TRANSLATOR_ZONE:o}",
                          f"--from-file={Path(translator).resolve()}")
            got = self.dump("2248", TRANSLATOR_ZONE, TRANSLATOR_ZONES)
            assert got == image, "translator was not written to the private 2248"

    def close(self):
        self.tmp.cleanup()
        after = {p: sha(p) for p in self.guard}
        assert after == self.before, "a source disk changed"

    def __enter__(self):
        return self

    def __exit__(self, *exc):
        self.close()

    def besmtool(self, *args):
        r = subprocess.run(["besmtool", *args], env=self.env, cwd=self.home,
                           capture_output=True, timeout=60)
        if r.returncode:
            sys.exit(f"besmtool {' '.join(args)}: {r.stderr.decode(errors='replace')}")
        return r

    def dump(self, volume, zone, length):
        target = self.home / "dump.bin"
        target.write_bytes(b"")
        self.besmtool("dump", volume, f"--start=0{zone:o}", f"--length=0{length:o}",
                      f"--to-file={target}")
        return target.read_bytes()

    def dispak(self, text, timeout=120):
        """Run one ПУЛЬТ session; return its stdout as text."""
        self.log.append("<<< " + text)
        try:
            r = subprocess.run([DISPAK, str(ROOT / "pult.b6")], env=self.env,
                               cwd=self.home, input=text.encode(),
                               capture_output=True, timeout=timeout)
        except subprocess.TimeoutExpired as e:
            out = (e.stdout or b"").decode("utf-8", errors="replace")
            self.log.append(out)
            raise SystemExit(f"dispak timed out after {timeout} s:\n{out}")
        out = r.stdout.decode("utf-8", errors="replace")
        self.log.append(out)
        if r.returncode:
            raise SystemExit(f"dispak exit {r.returncode}:\n{out}"
                             f"{r.stderr.decode(errors='replace')}")
        return out

    def put_source(self, src):
        """Create archive ВАСЯ on u50 z0100 with file НОВ(30) holding SRC."""
        text = Path(src).read_bytes()
        if Path(src).suffix == ".c":
            # GOST has no braces: C blocks are written _( and _)
            text = text.replace(b"{", b"_(").replace(b"}", b"_)")
        r = subprocess.run([str(togost())], input=text,
                           capture_output=True, check=True)
        if r.stderr:
            sys.exit(f"{src}: {r.stderr.decode(errors='replace')}")
        if len(r.stdout) > ARCHIVE_SRC_MAX * ZONE_BYTES:
            sys.exit(f"{src}: {len(r.stdout)} GOST bytes exceed {ARCHIVE_SRC_MAX:o} zones")
        out = self.dispak("дай новарх,50,100,вася\nарх вася,50,100,100\n"
                          "з нов(30)\nконец\n")
        if "МСВ" not in out:
            sys.exit("archive file НОВ was not created:\n" + out)
        gost = self.home / "src.gost"
        gost.write_bytes(r.stdout)
        self.besmtool("write", "2345", f"--start=0{ARCHIVE_SRC_ZONE:o}",
                      f"--from-file={gost}")
        return len(r.stdout)


def extract(out):
    """Program output: the lines after the last autocode page header
    (`АВТОКОД ... ЛИСТ`) up to `ВСЕ СДЕЛАНО.`, without blank lines at
    either end and without trailing spaces."""
    lines = [l.rstrip() for l in out.splitlines()]
    try:
        end = max(i for i, l in enumerate(lines) if l.startswith("ВСЕ СДЕЛАНО"))
    except ValueError:
        end = len(lines)
    heads = [i for i, l in enumerate(lines[:end]) if "АВТОКОД" in l and "ЛИСТ" in l]
    body = lines[heads[-1] + 1:end] if heads else lines[:end]
    while body and not body[0]:
        body.pop(0)
    while body and not body[-1]:
        body.pop()
    return "\n".join(body) + "\n" if body else ""


def build(args):
    src = Path(args.src)
    with Session(args.translator) as s:
        n = s.put_source(src)
        out = s.dispak("арх вася,50,100\nпас нов - па зонгп 500300 20\nконец\n",
                       timeout=args.timeout)
        image = s.dump("2345", IMAGE_ZONE, TRANSLATOR_ZONES)
        reference = s.dump("2248", TRANSLATOR_ZONE, TRANSLATOR_ZONES)
        (BUILD / "build.log").write_text("\n".join(s.log))
    saved = re.search(r"ЗАПИСЬ (\d+) ЗОН С 500300", out)
    maxadr = re.search(r"МАХАDR=(\d+)", out)
    if not saved:
        sys.exit("the image was not saved, see build/build.log")
    Path(args.output).write_bytes(image)
    words = [image[i:i+6] for i in range(0, len(image), 6)]
    used = max((i for i, w in enumerate(words) if any(w)), default=-1) + 1
    print(f"{src}: {n} GOST bytes; МАХАDR={maxadr and maxadr.group(1)}, "
          f"{saved.group(1)} zones saved; first {TRANSLATOR_ZONES:o} in {args.output}, "
          f"last nonzero word {used - 1:05o}")
    if args.same_as:
        other = Path(args.same_as).read_bytes()
        diff = [f"{i:05o}" for i in range(1, len(words))
                if i != 2 and words[i] != other[6*i:6*i+6]]
        if diff:
            sys.exit(f"{len(diff)} words differ from {args.same_as}: {' '.join(diff[:40])}")
        print(f"identical to {args.same_as} except the date word")
    if args.compare or args.expect:
        diff = [f"{i:05o}" for i in range(len(words))
                if words[i] != reference[6*i:6*i+6]]
        expect = []
        if args.expect:
            expect = [l.split()[0] for l in Path(args.expect).read_text().splitlines()
                      if l.strip() and not l.startswith("#")]
        if diff != expect:
            sys.exit(f"{len(diff)} words differ from 2248:01101-01114, "
                     f"{len(expect)} expected.\n"
                     f"unexpected: {' '.join(sorted(set(diff) - set(expect))[:40])}\n"
                     f"missing: {' '.join(sorted(set(expect) - set(diff))[:40])}")
        print(f"matches 2248:01101-01114 except the {len(expect)} expected words")


def run_one(src, translator=None, options=(), timeout=60, log=None):
    with Session(translator) as s:
        s.put_source(src)
        cmd = " ".join(["пас нов", *options])
        # empty lines answer the runtime's paging prompt «ИДТИ?»
        out = s.dispak(f"арх вася,50,100\n{cmd}\n" + "\n" * 8 + "конец\n",
                       timeout=timeout)
        if log:
            Path(log).write_text("\n".join(s.log))
    return out


def test(args):
    tests = [Path(t).resolve() for t in args.tests] or sorted(
        [*ROOT.glob("tests/pascal/*.pas"), *ROOT.glob("tests/c/*.c")])
    failed = 0
    logs = BUILD / "tests"
    logs.mkdir(parents=True, exist_ok=True)
    for t in tests:
        if t.suffix == ".pas":
            translator = args.translator     # the installed Pascal translator by default
        else:
            translator = args.translator or str(BUILD / "cc.img")
        log = logs / (t.stem + ".log")
        out = run_one(t, translator, log=log)
        got = extract(out)
        diag = t.with_suffix(".diagnostics")
        if diag.exists():
            # every line must occur in the session; the program does not run
            lines = [l for l in diag.read_text().splitlines() if l.strip()]
            missing = [l for l in lines if l not in out]
            got = "".join(l + "\n" for l in missing)
            want = ""
        else:
            want = t.with_suffix(".expected").read_text()
        ok = got == want
        failed += not ok
        print(f"{'PASS' if ok else 'FAIL'} {t.relative_to(ROOT)}"
              + ("" if ok else f" (session in {log.relative_to(ROOT)})"), flush=True)
        if not ok:
            sys.stdout.write("".join(f"  want| {l}\n" for l in want.splitlines())
                             + "".join(f"  got | {l}\n" for l in got.splitlines()))
    print(f"{len(tests) - failed}/{len(tests)} passed")
    sys.exit(1 if failed else 0)


def run(args):
    out = run_one(args.src, args.translator, args.options, args.timeout, args.keep_log)
    if args.raw:
        sys.stdout.write(out)
    else:
        sys.stdout.write(extract(out))


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    b = sub.add_parser("build")
    b.add_argument("src", nargs="?", default=str(ROOT / "cc.pas"))
    b.add_argument("-o", "--output", default=str(BUILD / "cc.img"))
    b.add_argument("--compare", action="store_true")
    b.add_argument("--expect", help="file of word addresses expected to differ")
    b.add_argument("--translator", help="compile with IMG installed on a private 2248")
    b.add_argument("--same-as", help="require the image to equal IMG except the date word 00002")
    b.add_argument("--timeout", type=int, default=300)
    b.set_defaults(func=build)
    r = sub.add_parser("run")
    r.add_argument("src")
    r.add_argument("--translator")
    r.add_argument("--keep-log")
    r.add_argument("--raw", action="store_true", help="print the whole session")
    r.add_argument("--timeout", type=int, default=60)
    r.add_argument("options", nargs="*")
    r.set_defaults(func=run)
    t = sub.add_parser("test")
    t.add_argument("tests", nargs="*")
    t.add_argument("--translator")
    t.set_defaults(func=test)
    args = ap.parse_args()
    args.func(args)


if __name__ == "__main__":
    main()
