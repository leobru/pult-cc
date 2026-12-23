#!/usr/bin/env python3
"""Compares СИПРЕП's output with v7besm's preprocessor, token by token.

  python3 tests/cppcmp.py [SRC.c ...] [N]     (make checkcpp)

N: how many random sources to add (12).

СИПРЕП runs in ПУЛЬТ as for a real compile, but in the place of СИТРАН there
is a small program that asks for the preprocessor and then prints the text it
is given. The other side is b6cpp -P (B6CPP names it).
Names in the sources must differ in their first 6 characters.
"""
import os
import random
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from pult import BUILD, run_one, squeeze_c, togost  # noqa: E402

B6CPP = os.environ.get("B6CPP") or Path.home() / "git/v7besm/build/cmd/cpp/b6cpp"
SHOW = r"""
int main()
{
    int c, k;
    c = getchar();
    if (c != '#') asm("6ПА66000=10ПА56000,Э07074152=,6ПБ1706=,");
    k = 0;
    printf("%%%%%%\n");
    do {
        printf("%o ", c);
        if (++k % 15 == 0) putchar('\n');
        c = getchar();
    } while (c != 0172);
    printf("\n%%%%%%\n");
    asm("ПБ76002=,");
}
"""
TOKEN = re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[A-Z_0-9]+|\S')


def tokens(text):
    text = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)
    text = re.sub(r"^#.*$", "", text, flags=re.M)
    return [t[:6] if re.match(r"[A-Z_]", t) else t for t in TOKEN.findall(text.upper())]


def gost_chars():
    """GOST code -> character; СИ writes the braces _( and _)."""
    chars = {0o175: "\n"}
    for c in map(chr, range(32, 127)):
        r = subprocess.run([str(togost())], input=c.encode(), capture_output=True).stdout
        chars.setdefault(r[0], c.upper())
    return chars


def ours(src, image, chars):
    try:
        out = run_one(src, cc=image, timeout=15, pages=500)
    except SystemExit as e:                # dispak did not stop
        return str(e).split("\n")[0]
    m = re.search(r"%%%(.*?)%%%", out, re.S)
    if not m:
        return "".join(l for l in out.splitlines() if "ОШ" in l) or out
    codes = m.group(1).replace("ИДТИ?", "").split()
    return "".join(chars[int(c, 8)] for c in codes)


def theirs(src, tmp, gcc=False):
    """b6cpp keeps blanks around nothing, but the tokens are compared as
    characters outside names, so -  -1 and --1 are the same here."""
    d = Path(tempfile.mkdtemp(dir=tmp))
    text = squeeze_c(src.read_text()).replace("{", "_(").replace("}", "_)")
    text = re.sub(r"^#include <.*$", "", text, flags=re.M)     # СИПРЕП passes them over
    (d / src.name).write_text(text)
    for h in src.with_suffix(".inc").glob("*.h"):
        (d / h.name).write_text(h.read_text().rstrip("\n") + "\n")
    r = subprocess.run([*(["gcc", "-E", "-P", "-undef"] if gcc else [str(B6CPP), "-P"]), src.name],
                       cwd=d, capture_output=True, text=True)
    if r.returncode:
        return None                        # a random source it refuses
    return r.stdout


def generate(path, seed):
    """Random macros that name each other and themselves, and their uses."""
    r = random.Random(seed)
    objs = [f"O{i}" for i in range(6)]
    funs = {f"F{i}": r.randint(0, 3) for i in range(5)}

    def text(depth, extra=()):
        out = []
        for _ in range(r.randint(1, 3)):
            k = r.random()
            if k < 0.3:
                out.append(r.choice(objs))
            elif k < 0.6 and depth:
                f = r.choice(list(funs))
                args = ["" if r.random() < 0.1 else text(depth - 1, extra)
                        for _ in range(funs[f])]
                out.append(f"{f}({', '.join(args)})")
            elif k < 0.65:
                out.append(r.choice(list(funs)) + " ;")
            elif k < 0.8 and extra:
                out.append(r.choice(extra))
            else:
                out.append(r.choice(["v", "12", "0x1F", "'O1'", '"F1(O2)"', "(a, b)", "->", "_x9"]))
        return r.choice([" ", " + ", "-"]).join(out)

    def cond(depth):
        """an expression for #if: small values, so that 48 and 64 bits agree"""
        k = r.random()
        if depth == 0 or k < 0.3:
            return r.choice(["0", "1", "7", "012", "0x1F", "K0", "K1", "U1",   # 'A' is GOST here
                             f"B({r.randint(0, 10)})", f"defined({r.choice(objs)})",
                             "defined U2"])
        if k < 0.4:
            return r.choice(["!", "-", "~"]) + "(" + cond(depth - 1) + ")"
        if k < 0.5:
            return f"({cond(depth - 1)} ? {cond(depth - 1)} : {cond(depth - 1)})"
        op = r.choice(["+", "-", "*", "<", ">", "<=", ">=", "==", "!=", "&&", "||",
                       "&", "|", "^", "<<"])
        right = str(r.randint(0, 4)) if op == "<<" else cond(depth - 1)
        return f"({cond(depth - 1)} {op} {right})"

    lines = [";"]                          # SHOW takes a leading # for ours
    for o in objs:
        lines.append(f"#define {o} {text(1)}")
    for f, n in funs.items():
        ps = ["p", "q", "s"][:n]
        lines.append(f"#define {f}({', '.join(ps)}) {text(1, ps)}")
    lines += ["#define K0 (3 * 4 - 2)", "#define K1 (K0 + 1)", "#define B(x) (1 << (x))"]
    for i in range(12):
        if r.random() < 0.3:
            n = r.choice(objs + ["U1", "U2"])
            lines += [f"#if{r.choice(['', 'n'])}def {n}", text(1), "#else", text(1), "#endif"]
        if r.random() < 0.3:
            lines += [f"#if {cond(3)}", text(1)]
            for _ in range(r.randint(0, 2)):
                lines += [f"#elif {cond(3)}", text(1)]
            if r.random() < 0.5:
                lines += ["#else", text(1)]
            lines.append("#endif")
        lines.append(text(2) + ";")
    path.write_text("\n".join(lines) + "\n")


def main():
    if not Path(B6CPP).exists():
        sys.exit(f"{B6CPP}: no v7besm preprocessor; set B6CPP")
    seeds = int(sys.argv.pop()) if len(sys.argv) > 1 and sys.argv[-1].isdigit() else 12
    with tempfile.TemporaryDirectory(dir=BUILD) as tmp:
        tmp = Path(tmp)
        srcs = [Path(a).resolve() for a in sys.argv[1:]] or [ROOT / "tests/c/60_cpp.c",
                                                              ROOT / "tests/c/70_cppif.c"]
        seed = 0
        while seeds:                       # those that do not grow without measure
            src = tmp / f"rnd{seed}.c"
            generate(src, seed)
            seed += 1
            if 200 < len(theirs(src, tmp) or "") < 12000:
                srcs.append(src)
                seeds -= 1
        (tmp / "show.c").write_text(SHOW)
        image = tmp / "show.img"
        subprocess.run([sys.executable, str(ROOT / "tools/pult.py"), "build",
                        str(tmp / "show.c"), "-o", str(image)], check=True, stdout=subprocess.DEVNULL)
        chars = gost_chars()

        def one(src):
            # joined: b6cpp can print two adjacent names as one
            a, b = tokens(ours(src, image, chars)), tokens(theirs(src, tmp) or "b6cpp failed")
            c = tokens(theirs(src, tmp, True) or "gcc failed")
            if "".join(a) == "".join(c) != "".join(b):
                return f"PASS {src.name}: as gcc, not as b6cpp"
            if "".join(a) == "".join(b):
                return f"PASS {src.name}: {len(a)} tokens"
            a, b, c = "".join(a), "".join(b), "".join(c)
            k = next((i for i, (x, y) in enumerate(zip(a, c)) if x != y), min(len(a), len(c)))
            return (f"FAIL {src.name} at character {k}\n  ours   {''.join(a[max(0, k - 50):k + 40])}"
                    f"\n  b6cpp  {''.join(b[max(0, k - 50):k + 40])}"
                    f"\n  gcc    {c[max(0, k - 50):k + 40]}")

        with ThreadPoolExecutor(6) as pool:
            results = list(pool.map(one, srcs))
    print("\n".join(results))
    sys.exit(any(r.startswith("FAIL") for r in results))


if __name__ == "__main__":
    main()
