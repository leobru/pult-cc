#!/usr/bin/env python3
"""Build the translator and run programs under ПУЛЬТ on private volumes.

Every run gets a fresh HOME under build/tmp with private volumes: the
user's volume 2345 on unit 050 starts zeroed (or as a copy of PULTCC_2345),
and a copy of 2248 is made when a run patches it, so the user's disks and
input queue are never touched. The source disks are hashed before and
after each run.

  tools/pult.py build [SRC] [-o IMG] [--compare]
      Compile SRC (default cc.pas) with the installed Pascal translator
      (пас ... зонгп 500300 20) and save the zones ЗОНГП wrote (at most 014)
      to IMG (default build/cc.img). --compare checks it word by word against
      the installed translator, 2248:01101-01114; with --expect FILE,
      exactly the word addresses listed in FILE must differ.
      --translator IMG compiles with IMG installed (see run); --same-as IMG
      requires the result to equal IMG except the date word 00002.
  tools/pult.py test [TEST ...]
      Run tests/pascal/*.pas with the installed translator and
      tests/c/*.c with `си` (see run); compare the
      output with the .expected file beside each test. With a .diagnostics
      file instead, each of its lines must occur in the session output.
  tools/pult.py run SRC [--translator IMG] [--cc IMG] [--keep-log LOG] [-- options]
      Compile and run SRC. A .c file is compiled with `си нов`: the archive
      also gets СИ (build/si.img, made by tools/mksi.py), the compiler
      СИТРАН (--cc, default build/cc.img) and the runtime СИАДС
      (build/siads.img, made by tools/mkrt.py), and an empty 2-zone file
      ДАН for programs to write. A .pas file is compiled with
      `пас нов`; with --translator, IMG is first written over u40 0101- of a
      private copy of 2248, so `пас` runs that translator. Without options
      after --, those in SRC.options are given, if it exists; SRC.input
      holds the lines the program reads from the terminal.
      Prints the program output (see extract()).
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
# the user's volume, on unit 050: every run makes its archive and files
# there, so a zeroed volume will do (PULTCC_2345 names another to start from)
SEED_2345 = os.environ.get("PULTCC_2345")
VOLUME_BYTES = 2154816            # a disk volume of dispak
DISPAK = os.environ.get("DISPAK", "dispak")
TRANSLATOR_ZONE = 0o1101          # physical zone of u40 0101 on 2248
TRANSLATOR_ZONES = 0o14
ZONE_BYTES = 6144
ARCHIVE_SRC_ZONE = 0o101          # first zone of archive file НОВ
ARCHIVE_SRC_MAX = 0o30            # its length, from `з нов(30)`
IMAGE_ZONE = 0o300                # зонгп target, u50 z0300


def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


OPCH = set('+-*/%&|^!=<>')


def squeeze_c(text):
    """A C source without the spaces ПУЛЬТ does not need: no indentation,
    no trailing blanks, a space inside a line only between two word
    characters or two operator characters (which could merge into one
    token), ordinary comments dropped but their line breaks kept, so that
    СИ's line numbers still match. /*=...*/ pseudo-comments and literals
    stay as they are. On a directive's line every run of blanks leaves one
    space: `#define X (a)` is not `#define X(a)`."""
    out = []
    i, n = 0, len(text)
    pending = False                  # a blank was seen since the last output
    directive = False
    def last():
        return out[-1][-1] if out and out[-1] else '\n'
    while i < n:
        c = text[i]
        if c in ' \t':
            pending = True
            i += 1
            continue
        if c == '\n':
            while out and out[-1] in (' ',):
                out.pop()
            directive = directive and last() == '\\'
            out.append('\n')
            pending = False
            i += 1
            continue
        if text.startswith('/*', i):
            j = text.find('*/', i + 2)
            j = n if j < 0 else j + 2
            com = text[i:j]
            if com.startswith('/*='):
                tok = com
            else:
                out.append('\n' * com.count('\n'))
                if com.count('\n') == 0:
                    pending = True
                i = j
                continue
        elif c in '"\'':
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == '\\' else 1
            j += 1
            tok = text[i:j]
        else:
            j = i + 1
            if c.isalnum() or c == '_':
                while j < n and (text[j].isalnum() or text[j] == '_'):
                    j += 1
            tok = text[i:j]
        if tok[0] == '#' and last() == '\n':
            directive = True
        if pending:
            a, b = last(), tok[0]
            if (directive and a != '\n') or (a.isalnum() and (b.isalnum() or b in '\'"')) or (a in OPCH and b in OPCH) \
                    or (a in '\'"' and b.isalnum()):
                out.append(' ')
            pending = False
        out.append(tok)
        i = j
    return ''.join(out)


def togost():
    exe = BUILD / "togost"
    src = ROOT / "tools/togost.c"
    if not exe.exists() or exe.stat().st_mtime < src.stat().st_mtime:
        BUILD.mkdir(exist_ok=True)
        subprocess.run([os.environ.get("CC", "cc"), "-O2", "-o", str(exe), str(src)],
                       check=True)
    return exe


def c_gost(src):
    """A C source or header as the archive holds it."""
    text = squeeze_c(Path(src).read_text()).encode()
    # GOST has no braces: C blocks are written _( and _)
    text = text.replace(b"{", b"_(").replace(b"}", b"_)")
    r = subprocess.run([str(togost())], input=text, capture_output=True, check=True)
    if r.stderr:
        sys.exit(f"{src}: {r.stderr.decode(errors='replace')}")
    return r.stdout


def c_files(src, cc=None):
    """The archive files a C run needs besides НОВ. The headers of SRC =
    dir/name.c are dir/name.inc/*.h, each under the first 6 characters of
    its name."""
    files = [("си", BUILD / "si.img"), ("ситран", Path(cc or BUILD / "cc.img")),
             ("сиадс", BUILD / "siads.img"), ("сипреп", BUILD / "siprep.img")]
    for h in sorted(Path(src).with_suffix(".inc").glob("*.h")):
        text = c_gost(h)
        files.append((h.stem[:6], text.ljust(-(-len(text) // ZONE_BYTES) * ZONE_BYTES, b"\0")))
    return files


class Session:
    """A private HOME with a volume 2345 (and optionally a copy of 2248)."""

    def __init__(self, translator=None):
        BUILD.mkdir(exist_ok=True)
        (BUILD / "tmp").mkdir(exist_ok=True)
        self.guard = [SYSTEM / "2248"] + ([Path(SEED_2345)] if SEED_2345 else [])
        self.before = {p: sha(p) for p in self.guard}
        self.tmp = tempfile.TemporaryDirectory(prefix="pult-", dir=BUILD / "tmp")
        self.home = Path(self.tmp.name)
        self.disks = self.home / ".besm6"
        self.disks.mkdir()
        if SEED_2345:
            shutil.copyfile(SEED_2345, self.disks / "2345")
        else:
            (self.disks / "2345").write_bytes(bytes(VOLUME_BYTES))
        self.env = dict(os.environ, HOME=str(self.home),
                        BESM6_PATH=f"{self.disks}:{SYSTEM}")
        self.log = []
        if translator is not None:
            image = Path(translator).read_bytes()
            if not image or len(image) % ZONE_BYTES or \
                    len(image) > TRANSLATOR_ZONES * ZONE_BYTES:
                sys.exit(f"{translator}: {len(image)} bytes, "
                         f"expected at most {TRANSLATOR_ZONES:o} whole zones")
            shutil.copyfile(SYSTEM / "2248", self.disks / "2248")
            self.besmtool("write", "2248", f"--start=0{TRANSLATOR_ZONE:o}",
                          f"--from-file={Path(translator).resolve()}")
            got = self.dump("2248", TRANSLATOR_ZONE, len(image) // ZONE_BYTES)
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

    def dispak(self, text, timeout=120, native=True):
        """Run one ПУЛЬТ session; return its stdout as text. native=False:
        no -x, the printout among the terminal's lines, as it comes."""
        self.log.append("<<< " + text)
        try:
            # -p: ПУЛЬТ is a dialogue task (тел in pult.b6), whose printout
            # dispak would drop by default; listings and `па` go there.
            # -x: Э64 natively, so the printout comes after the session
            # instead of among the terminal's lines (a program's output is
            # then easy to take); a build goes without it, to see the
            # compiler's messages where they come
            r = subprocess.run([DISPAK, *(["-x"] if native else []), "-p",
                                str(ROOT / "pult.b6")], env=self.env,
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

    def put_source(self, src, files=(), opts=()):
        """Create archive ВАСЯ on u50 z0100 with file НОВ(30) holding SRC,
        followed by the (name, image) pairs in FILES, one file each.
        OPTS are togost's options."""
        if Path(src).suffix == ".c":
            gtext = c_gost(src)
        else:
            r = subprocess.run([str(togost()), *opts], input=Path(src).read_bytes(),
                               capture_output=True, check=True)
            if r.stderr:
                sys.exit(f"{src}: {r.stderr.decode(errors='replace')}")
            gtext = r.stdout
        if len(gtext) > ARCHIVE_SRC_MAX * ZONE_BYTES:
            sys.exit(f"{src}: {len(gtext)} GOST bytes exceed {ARCHIVE_SRC_MAX:o} zones")
        images = [(name, f if isinstance(f, bytes) else Path(f).read_bytes())
                  for name, f in files]
        out = self.dispak("дай новарх,50,100,вася\nарх вася,50,100,100\nз нов(30)\n"
                          + "".join(f"з {name}({len(data) // ZONE_BYTES:o})\n"
                                    for name, data in images)
                          + "конец\n")
        # printed names have Cyrillic letters where the two alphabets agree
        same = str.maketrans("abcehkmoptxy", "авсенкмортху")
        zones = {n.lower().translate(same): 0o100 + int(z, 8)
                 for n, z in re.findall(r"МСВ +(\S+) +Н=(\d+)", out)}
        for name in ["нов"] + [name for name, _ in images]:
            if name.translate(same) not in zones:
                sys.exit(f"archive file {name} was not created:\n" + out)
        assert zones["нов"] == ARCHIVE_SRC_ZONE
        gost = self.home / "src.gost"
        gost.write_bytes(gtext)
        self.besmtool("write", "2345", f"--start=0{ARCHIVE_SRC_ZONE:o}",
                      f"--from-file={gost}")
        for name, data in images:
            assert len(data) % ZONE_BYTES == 0, name
            f = self.home / "file.img"
            f.write_bytes(data)
            self.besmtool("write", "2345", f"--start=0{zones[name.translate(same)]:o}", f"--from-file={f}")
        return len(gtext)


def extract(out):
    """Program output: the terminal's lines after the translator's banner
    (`СИ-АВТОКОД`, `ПАСКАЛЬ-АВТОКОД`), and СИПРЕП's count of errors after
    it, up to `ВСЕ СДЕЛАНО.` or, if the
    program stopped on an error, ПУЛЬТ's prompt `-`, without blank lines at
    either end, trailing spaces or the terminal's CRs. The printout (dispak
    -x) comes after the session."""
    lines = [l.rstrip() for l in out.replace("\r", "").splitlines()]
    start = next((i + 1 for i, l in enumerate(lines)
                  if re.match(r"-? *\S*-АВТОКОД ", l)), 0)
    if start < len(lines) and re.match(r" *ПРЕПРОЦЕССОР: ", lines[start]):
        start += 1                               # СИПРЕП's count of errors
    end = next((i for i in range(start, len(lines))
                if lines[i] == "-" or lines[i].startswith("ВСЕ СДЕЛАНО")),
               len(lines))
    body = lines[start:end]
    while body and not body[0]:
        body.pop(0)
    while body and not body[-1]:
        body.pop()
    return "\n".join(body) + "\n" if body else ""


def build(args):
    src = Path(args.src)
    c = src.suffix == ".c"                   # cc.c is compiled by СИ with --cc
    with Session(None if c else args.translator) as s:
        # СИПРЕП itself is built without one
        files = [f for f in c_files(src, args.cc) if f[0] != "сипреп" or f[1].exists()] if c else []
        # a translator's source is long: no % comments, spaces squeezed, := in a byte
        n = s.put_source(src, files, () if c else ("-c", "-p", "-a"))
        cmd = "си" if c else "пас"
        out = s.dispak(f"арх вася,50,100\n{cmd} нов - па зонгп 500300 20\n" + "\n" * 8
                       + "конец\n", timeout=args.timeout, native=False)
        saved = re.search(r"ЗАПИСЬ (\d+) ЗОН С 500300", out)
        if not saved:
            (BUILD / "build.log").write_text("\n".join(s.log))
            sys.exit("the image was not saved, see build/build.log")
        nzones = min(int(saved.group(1), 8), TRANSLATOR_ZONES)
        image = s.dump("2345", IMAGE_ZONE, nzones)
        reference = s.dump("2248", TRANSLATOR_ZONE, nzones)
        (BUILD / "build.log").write_text("\n".join(s.log))
    maxadr = re.search(r"МАХАDR=(\d+)", out)
    Path(args.output).write_bytes(image)
    words = [image[i:i+6] for i in range(0, len(image), 6)]
    print(f"{src}: {n} GOST bytes; МАХАDR={maxadr and maxadr.group(1)}, "
          f"{saved.group(1)} zones saved in {args.output}")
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
            sys.exit(f"{len(diff)} words differ from 2248:01101-, "
                     f"{len(expect)} expected.\n"
                     f"unexpected: {' '.join(sorted(set(diff) - set(expect))[:40])}\n"
                     f"missing: {' '.join(sorted(set(expect) - set(diff))[:40])}")
        print(f"matches 2248:01101- except the {len(expect)} expected words")


def run_one(src, translator=None, options=(), timeout=60, log=None, cc=None,
            pages=8):
    """Compile and run SRC: a .c file with `си` and the compiler image CC
    (default build/cc.img), a .pas file with `пас` and TRANSLATOR, if given,
    over the installed one."""
    c = Path(src).suffix == ".c"
    with Session(None if c else translator) as s:
        files = [*c_files(src, cc),
                 ("дан", bytes(2 * ZONE_BYTES))] if c else []   # for fopen(..., "w")
        s.put_source(src, files)
        # SRC.options: the command's options when none are given
        opt = Path(src).with_suffix(".options")
        if not options and opt.exists():
            options = opt.read_text(encoding="utf-8").split()
        cmd = " ".join(["си нов" if c else "пас нов", *options])
        # SRC.input: the lines the program reads from the terminal (bind)
        inp = Path(src).with_suffix(".input")
        term = inp.read_text(encoding="utf-8") if inp.exists() else ""
        # empty lines answer the runtime's paging prompt «ИДТИ?»
        out = s.dispak(f"арх вася,50,100\n{cmd}\n" + term + "\n" * pages + "конец\n",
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
        log = logs / (t.stem + ".log")
        out = run_one(t, args.translator, log=log, cc=args.cc)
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
    out = run_one(args.src, args.translator, args.options, args.timeout, args.keep_log,
                  args.cc)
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
    b.add_argument("--cc", help="for a .c source: the СИТРАН image to compile it with")
    b.set_defaults(func=build)
    r = sub.add_parser("run")
    r.add_argument("src")
    r.add_argument("--translator", help="Pascal translator image for .pas sources")
    r.add_argument("--cc", help="C compiler image for .c sources (default build/cc.img)")
    r.add_argument("--keep-log")
    r.add_argument("--raw", action="store_true", help="print the whole session")
    r.add_argument("--timeout", type=int, default=60)
    r.add_argument("options", nargs="*")
    r.set_defaults(func=run)
    t = sub.add_parser("test")
    t.add_argument("tests", nargs="*")
    t.add_argument("--translator", help="Pascal translator image for .pas tests")
    t.add_argument("--cc", help="C compiler image for .c tests (default build/cc.img)")
    t.set_defaults(func=test)
    args = ap.parse_args()
    args.func(args)


if __name__ == "__main__":
    main()
