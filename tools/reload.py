#!/usr/bin/env python3
"""Measure what reloading displays in the caller, as Pascal-autocode does,
would save against restoring Mi in ВЫХi, in weighted instructions (УИ, УМ,
ИК, У0, У1 count 2).

Usage: tools/reload.py LISTING PROFILE [-p]

With -p, plain counts: ИК and ПА count 1 each.

Now: Zik keeps the caller's Mi in frame word 2 and ВЫХi gives it back by
`13 ИК 2; i ПА` (3 weighted a return). The alternative keeps the static
link M(i-1) there (Pascal's `ВМ 2; 13 ЗЧ 2`, the same cost) and ВЫХi drops
the two instructions; after a call the caller reloads each register it
still needs that the call can have changed: the display of every level of
the functions reachable from the callee (the static call graph; a call
through a pointer reaches every file-level function and what they reach).
Its own display is `13 ПИ L` (1), each ancestor's one step of the static
chain, `ИК 2; ПА` (3), each pin its frame word, `ИК slot; ПА` (3), A kept
for the result. A call to a function of level j >= 3 also reads M(j-1),
the static link it stores.

Needed is computed twice: by liveness over the function's jumps and
branches from the return point (a held call returns to its ПА's label), a
register read before it is set or before the next call, which reloads
what it needs itself; and as an upper bound, a register the function reads
anywhere. Calls into
АДСИС change no register and cost nothing.
"""
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import leaves  # noqa: E402

PV, PA, PB = 0o31, 0o24, 0o30           # format 2: ПВ, ПА, ПБ
UI, UM, VI, VM, PI = 0o40, 0o41, 0o42, 0o43, 0o44


def reads_defs(h):
    """the registers 2..7 a half reads and sets"""
    reg, op, f2, a = h
    r, d = set(), set()
    if f2:
        if op == PA:
            d.add(reg)
        elif op != PV:
            r.add(reg)
    else:
        r.add(reg)
        if op in (VI, VM):
            r.add(a & 0o17)
        elif op in (UI, UM, PI):
            d.add(a & 0o17)
    return {x for x in r if 2 <= x <= 7}, {x for x in d if 2 <= x <= 7}


def main():
    plain = '-p' in sys.argv
    listing, profile = [x for x in sys.argv[1:] if x != '-p'][:2]
    step = 2 if plain else 3                    # ИК; ПА
    fns, equ, saves = leaves.parse(listing)
    prof = {}
    for line in open(profile):
        a, l, r = line.split()
        prof[int(a, 8)] = (int(l), int(r))
    entry = {f.words[0][0]: f for f in fns if f.words}
    # the calls of each function: (half index, callee or None, return address)
    halves, calls = {}, defaultdict(list)
    for f in fns:
        hs = [(a, i, h) for a, l, r, _ in f.words for i, h in ((0, l), (1, r))]
        halves[f] = hs
        for k, (a, i, h) in enumerate(hs):
            reg, op, f2, x = h
            if f2 and reg == 0o16 and op == PV:
                if x >= 0o74000:
                    continue
                if x and x not in entry:
                    continue                    # SJ, LJ, …: not a function
                calls[f].append((k, entry.get(x), a + 1, prof.get(a, (0, 0))[i]))
            elif f2 and reg == 0o16 and op == PA and k + 1 < len(hs):
                _, i2, (_, op2, f22, y) = hs[k + 1]
                if f22 and op2 == PB and y in entry:
                    calls[f].append((k + 1, entry[y], x, prof.get(hs[k + 1][0], (0, 0))[i2]))
    # the levels each function can run, with what it reaches
    level2 = [f for f in fns if f.level == 2]
    reach = {}

    def levels(f, seen):
        if f in reach:
            return reach[f]
        if f in seen:
            return {f.level}
        seen.add(f)
        out = {f.level}
        for _, c, _, _ in calls[f]:
            for g in ([c] if c else level2):
                out |= levels(g, seen)
        reach[f] = out
        return out
    for f in fns:
        levels(f, set())
    allv = set().union(*(reach[g] for g in level2)) if level2 else set()
    pins = {f: leaves_saves(f, saves) for f in fns}

    def cost(f, need):
        L = f.level
        c = 0
        if L in need:
            c += 1
        anc = [r for r in need if r < L]
        if anc:
            c += step * (L - min(anc))
        c += step * len([r for r in need if L < r <= L + pins[f]])
        return c

    lower = upper = n = 0
    held = [0]
    rows = []
    for f in fns:
        if f.level < 2:
            continue
        hs = halves[f]
        pos = {a: k for k, (a, i, h) in reversed(list(enumerate(hs))) if i == 0}
        anywhere = set()
        for _, _, h in hs:
            anywhere |= reads_defs(h)[0]
        anywhere |= {c.level - 1 for _, c, _, _ in calls[f] if c and c.level >= 3}
        mine = set(range(2, f.level + 1 + pins[f]))
        live = liveness(hs, pos, entry)
        lo = up = 0
        for k, c, ret, cnt in calls[f]:
            if not cnt:
                continue
            clob = (reach[c] if c else allv) & mine
            j = pos.get(ret)
            need = live[j] if j is not None else set()
            c1 = cost(f, need & clob)
            if c1 and hs[k][2][1] == PB:                 # a held call: ПВ, reload, ПБ T
                c1 += 1
                held[0] += cnt
            lo += cnt * c1
            up += cnt * cost(f, anywhere & clob)
            n += cnt
        lower += lo
        upper += up
        if lo or up:
            rows.append((up, lo, f.name, f.level, pins[f]))
    returns = sum(cnt for f in fns for _, _, _, cnt in calls[f])
    save = step * returns
    unit = 'instructions' if plain else 'weighted'
    print(f'{returns} calls of C functions: ВЫХi without 13 ИК 2; i ПА saves {save} {unit}')
    print(f'reloads after the calls: {lower} (by liveness; {held[0]} held calls lose '
          f'the peephole, 1 each), {upper} (upper bound)')
    print(f'net: {save - lower} {unit} saved ({save - upper} at worst)')
    print('\n    upper  liveness  L pins  function')
    for up, lo, name, L, p in sorted(rows, reverse=True)[:25]:
        print(f'{up:9} {lo:9}  {L} {p:4}  {name}')


def liveness(hs, pos, entry):
    """live_in of each half: registers read before set, a call a barrier
    that reads only the static link of its callee"""
    n = len(hs)
    gen, kill, succ = [], [], []
    for j, (a, i, h) in enumerate(hs):
        reg, op, f2, x = h
        rd, df = reads_defs(h)
        nxt = [j + 1] if j + 1 < n else []
        if f2 and reg == 0o16 and op in (PV, PA):       # a call: a barrier
            t = entry.get(x) if op == PV else (
                entry.get(hs[j + 1][2][3]) if j + 1 < n else None)
            gen.append({t.level - 1} if t and t.level >= 3 else set())
            kill.append(set())
            succ.append([])
            continue
        s = []
        if f2 and op == PB:
            if reg:                                     # a switch table follows
                k = j + 1
                while k < n and hs[k][2][2] and hs[k][2][1] == PB:
                    s.append(k)
                    k += 1
            elif x in pos:
                s.append(pos[x])
        elif f2 and op in (0o26, 0o27, 0o34, 0o35, 0o37):  # У0 У1 ПИО ПИНО КЦ
            s = nxt + ([pos[x]] if x in pos else [])
        else:
            s = nxt
        gen.append(rd)
        kill.append(df - rd)
        succ.append(s)
    live = [set() for _ in range(n)]
    changed = True
    while changed:
        changed = False
        for j in range(n - 1, -1, -1):
            out = set().union(*(live[k] for k in succ[j])) if succ[j] else set()
            new = gen[j] | (out - kill[j])
            if new != live[j]:
                live[j] = new
                changed = True
    return live


def leaves_saves(f, saves):
    for _, _, _, text in f.words:
        if '14 ПВ   Z' in text:
            name = text.split('14 ПВ   ', 1)[1].split(',')[0].split('=')[0].strip()
            return saves.get(name, 0)
    return 0


if __name__ == '__main__':
    main()
