#!/usr/bin/env python3
"""Translate cc.pas (Pascal-autocode) into a first draft of cc.c for СИ.

  tools/p2c.py [cc.pas] [-o build/cc-draft.c]

The draft is meant to be finished by hand: what needs a decision is marked
FIXME. Done mechanically:
  - keywords, operators with C precedence (& and | become && and || between
    conditions), comments, literals (≡ooo -> \\ooo, alfa constants ->
    multi-character constants, B/C/T numbers -> octal words), the encoding
    pragmas (*=a0*)/(*=a1*) -> /*=A0*/ /*=A1*/, re-emitted where literals
    move;
  - constants -> enum, types -> struct/union/enum, arrays with their lower
    bounds subtracted at every index;
  - nested routines flattened; locals of programme and of routines with
    nested children become globals (marked);
  - var parameters -> pointers ((*p) in the body, &x at the call);
    function results -> a local rsl and return;
  - record constructors [a, , c] -> field assignments, by word offset;
    new(p; f) -> malloc of the words up to f; with -> p->field;
  - built-ins: write/writeln/ГГ, input@/get, output@/put, mapia/mapai,
    MAPГА/MAPЯГА, TNL, setup/rollup, pck/unpck, ord/chr/succ/odd/abs;
  - _case -> switch, _select -> if chains, named statements -> labels.
code(...) becomes asm("...") and x := ; after other code a FIXME.
"""
import argparse
import os
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

# ---------------------------------------------------------------- names
LAT = {'A': 'А', 'B': 'В', 'C': 'С', 'E': 'Е', 'H': 'Н', 'K': 'К', 'M': 'М', 'O': 'О',
       'P': 'Р', 'T': 'Т', 'X': 'Х', 'Y': 'У'}


def norm(name):
    """The identity of a name under GOST: one case, Latin look-alikes are
    Cyrillic, 6 characters."""
    s = ''.join(LAT.get(c, c) for c in name.upper())
    return s[:6]


C_RESERVED = {norm(w) for w in (
    'int char void struct union enum typedef return break continue switch case '
    'default sizeof if else while do for goto asm').split()}
BUILTINS = {norm(w) for w in ('putchar printi puts putstr ГГ rewrite release exit getchar '
                              'malloc mark tnl МАРГА МАРЯГА mapia mapai main').split()}

HELPERS = '''/* Pascal-autocode built-ins without a СИ counterpart */
int iabs(int x) { if (x < 0) return -x; return x; }
/* pck/unpck: six word-per-character elements <-> a word, first in the high byte */
unsigned pck(int *v) { unsigned w; w = v[0]; w = w << 8 | v[1]; w = w << 8 | v[2]; w = w << 8 | v[3]; w = w << 8 | v[4]; return w << 8 | v[5]; }
void unpck(int *v, int w) { int k; for (k = 5; k >= 0; k--) { v[k] = w & 0377; w = w >> 8; } }'''

# ---------------------------------------------------------------- lexer


class Tok:
    __slots__ = ('k', 'v', 'enc', 'line')

    def __init__(self, k, v, enc, line):
        self.k, self.v, self.enc, self.line = k, v, enc, line

    def __repr__(self):
        return f'{self.k}:{self.v!r}'


def lex(text):
    toks = []
    i, n, line = 0, len(text), 1
    enc = 1                      # (*=a1*) GOST is the start; a0 ITM
    while i < n:
        c = text[i]
        if c == '\n':
            line += 1
            i += 1
            continue
        if c.isspace():
            i += 1
            continue
        if text.startswith('(*', i):
            j = text.index('*)', i + 2)
            body = text[i + 2:j]
            line += body.count('\n')
            if body.startswith('='):
                m = re.search(r'[aA]([01])', body)
                if m:
                    enc = int(m.group(1))
                rest = re.sub(r'^=[^ ]*', '', body).strip()
                if rest and not re.match(r'^L \d', rest):
                    toks.append(Tok('com', rest, enc, line))
            elif not re.match(r'^\s*L \d+\s*$', body):
                toks.append(Tok('com', body.strip(), enc, line))
            i = j + 2
            continue
        if c == '%':
            j = text.find('\n', i)
            j = n if j < 0 else j
            toks.append(Tok('com', text[i + 1:j].strip(), enc, line))
            i = j
            continue
        if c == "'":
            j, s = i + 1, ''
            while True:
                if text[j] == "'":
                    if j + 1 < n and text[j + 1] == "'":
                        s += "'"
                        j += 2
                        continue
                    break
                s += text[j]
                j += 1
            toks.append(Tok('str', s, enc, line))
            i = j + 1
            continue
        if c.isdigit():
            j = i
            while j < n and text[j].isdigit():
                j += 1
            digits = text[i:j]
            if j + 1 < n and text[j] == '.' and text[j + 1].isdigit():
                k = j + 1
                while k < n and text[k].isdigit():
                    k += 1
                toks.append(Tok('num', text[i:k], enc, line))   # СИ has double
                i = k
                continue
            if j < n and text[j] in 'BCTВСТ' and not (j + 1 < n and (text[j + 1].isalnum())):
                suf = text[j]
                j += 1
                if suf in 'TТ':
                    val = '0' + digits + '0' * (16 - len(digits))
                else:
                    val = '0' + digits if not digits.startswith('0') else digits
                toks.append(Tok('num', val, enc, line))
            else:
                toks.append(Tok('num', digits, enc, line))
            i = j
            continue
        if c == '_' and i + 1 < n and text[i + 1] in '()':
            toks.append(Tok('op', '_' + text[i + 1], enc, line))
            i += 2
            continue
        if c == '_' or c.isalpha():
            j = i + 1
            while j < n and (text[j].isalnum()):
                j += 1
            w = text[i:j]
            if w.startswith('_'):
                toks.append(Tok('kw', w[1:].lower(), enc, line))
            else:
                toks.append(Tok('id', w, enc, line))
            i = j
            continue
        for op in (':=', '<=', '>=', '..'):
            if text.startswith(op, i):
                toks.append(Tok('op', op, enc, line))
                i += len(op)
                break
        else:
            toks.append(Tok('op', c, enc, line))
            i += 1
    toks.append(Tok('eof', None, enc, line))
    return toks

# ---------------------------------------------------------------- types


class T:
    """kind: int char bool alfa real ptr arr rec enum set; ptr: target;
    arr: lo, hi, elem; rec: name, fields {norm: (offset, type, name)}, size."""

    def __init__(self, kind, **kw):
        self.kind = kind
        self.__dict__.update(kw)

    def __repr__(self):
        return f'T({self.kind})'


INT, CHAR, BOOL, ALFA, REAL = (T(k) for k in ('int', 'char', 'bool', 'alfa', 'real'))
SET = T('set')
# --generic: sets are words of their own (unsigned, | & & ~); for cc.pas
# tools/ccfix.py rewrites the few set operations it has
GENERIC = False
ALL = '07777777777777777'                        # the set [0..47]


def cnum(e):
    """The value of a C integer literal (decimal or 0-octal), else None."""
    e = e.strip()
    m = re.fullmatch(r'(-?)\(?(0[0-7]*|[1-9]\d*)\)?', e)
    if not m:
        return None
    v = int(m.group(2), 8) if m.group(2).startswith('0') else int(m.group(2))
    return -v if m.group(1) else v


def setword(items):
    """A set of constant elements (pairs lo, hi) as a word: element k is the
    bit 1 << 47-k, as in Pascal-autocode."""
    w = 0
    for lo, hi in items:
        for k in range(lo, hi + 1):
            w |= 1 << (47 - k)
    return '0%o' % w if w else '0'

# ---------------------------------------------------------------- translator


class P2C:
    def __init__(self, toks, share=None):
        self.t = toks
        self.helpers = set()                    # shift, card: written when used
        # routines nested in another (but programme, hoisted()) go to file
        # scope too, taking what they use of their parent's frame as var
        # parameters (OUTER); share is the first pass's answer, name -> [the
        # parent's names], with what the siblings they call need
        self.share = share
        self.uses = {}            # first pass: nested routine -> its parent's names it uses
        self.calls = {}           # first pass: nested routine -> the routines it calls
        self.levels = {}          # first pass: routine -> its level
        self.rstack = []          # the routines being translated, a scope each
        self.i = 0
        self.types = {norm(k): v for k, v in (('integer', INT), ('int', INT), ('char', CHAR),
                                                ('boolean', BOOL), ('bool', BOOL),
                                                ('alfa', ALFA), ('real', REAL))}
        self.consts = {}          # norm -> (cname, type)
        self.enum_lines = []      # (enc or None, text)
        self.type_lines = []
        self.glob_lines = []
        self.statics = {}               # routine name: the static declarations it takes
        self.pstate = []                # the fields of pg (hoisted)
        self.psave = []                 # those of pg.s
        self.sglobs = []                # SHARED variables, after pg
        self.protos = []
        self.funcs = []           # finished function texts
        self.procs = {}           # norm -> dict(cname, params=[(norm, cname, type, var)], ret)
        self.scopes = [{}]        # norm -> dict(cname, type, var, arr)
        self.used_names = set(BUILTINS)
        self.fn_names = set()     # norm() of the C functions' names
        self.protod = set()       # parents of moved routines, given a prototype
        self.out_enc = 1
        self.withs = []
        self.cur = None           # current routine info
        self.labels_named = []
        self.scope_procs = []

    # -- token helpers
    def peek(self, k=0):
        j = self.i
        while self.t[j].k == 'com':
            j += 1
        while k:
            j += 1
            while self.t[j].k == 'com':
                j += 1
            k -= 1
        return self.t[j]

    def next(self):
        while self.t[self.i].k == 'com':
            self.i += 1
        tok = self.t[self.i]
        self.i += 1
        return tok

    def comments(self):
        """Pending comments before the next token, as C."""
        out = []
        while self.t[self.i].k == 'com':
            txt = self.t[self.i].v.replace('*/', '* /')
            if txt:
                out.append('/* ' + txt + ' */')
            self.i += 1
        return out

    def isop(self, v, k=0):
        tk = self.peek(k)
        return tk.k == 'op' and tk.v == v

    def iskw(self, v, k=0):
        tk = self.peek(k)
        return tk.k == 'kw' and tk.v == v

    def expect_op(self, v):
        tk = self.next()
        if not (tk.k == 'op' and tk.v == v):
            raise SyntaxError(f'line {tk.line}: expected {v!r}, got {tk!r}')

    def expect_kw(self, v):
        tk = self.next()
        if not (tk.k == 'kw' and tk.v == v):
            raise SyntaxError(f'line {tk.line}: expected _{v}, got {tk!r}')

    # -- names
    def fresh(self, name):
        """A C name for a Pascal name that will be global."""
        base = name
        if norm(base) in C_RESERVED:
            base = 'k' + base
        cand, k = base, 0
        while norm(cand) in self.used_names or norm(cand) in self.fn_names:
            k += 1
            cand = (base[:5 - len(str(k))] if len(base) > 5 - len(str(k)) else base) + 'Ж' + str(k)
        self.used_names.add(norm(cand))
        return cand

    def lookup(self, name):
        nm = norm(name)
        for k in range(len(self.scopes) - 1, -1, -1):
            if nm in self.scopes[k]:
                if self.share is None and 1 <= k < len(self.scopes) - 1 and self.nested_out() \
                        and not self.scopes[k][nm]['cname'].startswith('pg.') \
                        and not self.scopes[k][nm].get('static'):
                    self.uses.setdefault(self.cur['nm'], set()).add(nm)
                return self.scopes[k][nm]
        return None

    def nested_out(self, info=None):
        """Is the routine a nested one that goes to file scope?"""
        info = info or self.cur
        return info is not None and info.get('parent') is not None and \
            not info['parent'].get('hoist') and info['nm'] not in KEEP

    # -- literals
    def lit(self, tok, want=None):
        """A Pascal string literal as C: 'c', a multi-character constant, or a
        string. want='str' forces a string."""
        s = tok.v
        pre = f'\x00{tok.enc}'             # resolved by emit() in output order
        body = ''
        k = 0
        chars = 0
        while k < len(s):
            ch = s[k]
            if ch == '≡' and re.match(r'[0-7]{3}', s[k + 1:k + 4]):
                body += '\\' + s[k + 1:k + 4]
                k += 4
            elif ch in '\\\'"':
                body += '\\' + ch
                k += 1
            else:
                body += ch
                k += 1
            chars += 1
        if want == 'str' or chars > 6:
            return pre + '"' + body + '"', 'str'
        return pre + "'" + body + "'", (CHAR if chars == 1 else ALFA)

    # -- program
    def program(self):
        self.expect_kw('program')
        self.next()
        self.expect_op(';')
        body = self.block(level=1, info=None)
        self.main = 'int main()\n{\n  ich = getchar();                /* input@ */\n' + body.lstrip()[1:].lstrip('\n')
        self.expect_op('.')

    def block(self, level, info):
        """Declarations and the body of the program or a routine; returns the
        body text (for routines)."""
        while True:
            if self.iskw('label'):
                self.next()
                while not self.isop(';'):
                    self.next()
                self.next()
            elif self.iskw('const'):
                self.next()
                self.const_section()
            elif self.iskw('type'):
                self.next()
                self.type_section()
            elif self.iskw('var'):
                self.next()
                self.var_section(level, info)
            elif self.iskw('proced') or self.iskw('procedure') or self.iskw('function'):
                self.routine(level + 1)
            else:
                break
        self.comments()
        return self.compound(top=True)

    def const_section(self):
        while self.peek().k == 'id' and self.isop('=', 1):
            name = self.next().v
            self.next()
            val, ty = self.const_value()
            cname = self.fresh(name)
            self.consts[norm(name)] = (cname, ty)
            self.enum_lines.append(f'{cname} = {val}')
            if self.isop(';'):
                self.next()

    def const_value(self):
        neg = ''
        if self.isop('-'):
            self.next()
            neg = '-'
        tok = self.next()
        if tok.k == 'num':
            return neg + tok.v, INT
        if tok.k == 'str':
            txt, ty = self.lit(tok)
            return txt, ty
        if tok.k == 'id':
            c = self.consts.get(norm(tok.v))
            if c:
                return neg + c[0], c[1]
            if norm(tok.v) in (norm('true'),):
                return '1', BOOL
            if norm(tok.v) in (norm('false'),):
                return '0', BOOL
        raise SyntaxError(f'line {tok.line}: constant {tok!r}')

    def type_section(self):
        # pointer types may be used before their declaration (idptr, pInst)
        j = self.i
        while self.t[j].k != 'kw' or self.t[j].v not in ('var', 'proced', 'procedure', 'function'):
            a, b, c = self.t[j], self.t[j + 1], self.t[j + 2]
            if a.k == 'id' and b.k == 'op' and b.v == '=' and c.k == 'op' and c.v == '@':
                self.types[norm(a.v)] = T('ptr', target=norm(self.t[j + 3].v), tname=self.t[j + 3].v)
            j += 1
        while self.peek().k == 'id' and self.isop('=', 1):
            name = self.next().v
            self.next()
            ty = self.type_expr(name)
            self.types[norm(name)] = ty
            if self.isop(';'):
                self.next()

    def type_expr(self, name=None):
        if self.isop('@'):
            self.next()
            target = self.next().v
            return T('ptr', target=norm(target), tname=target)
        if self.iskw('record'):
            self.next()
            return self.record(name)
        if self.iskw('array'):
            self.next()
            self.expect_op('[')
            dims = []
            while True:
                lo = self.const_int()
                self.expect_op('..')
                hi = self.const_int()
                dims.append((lo, hi))
                if self.isop(','):
                    self.next()
                    continue
                break
            self.expect_op(']')
            self.expect_kw('of')
            elem = self.type_expr()
            for lo, hi in reversed(dims):
                elem = T('arr', lo=lo, hi=hi, elem=elem)
            return elem
        if self.iskw('set'):
            self.next()
            self.expect_kw('of')
            self.type_expr()
            return T('set')
        if self.isop('('):
            self.next()
            names = []
            while not self.isop(')'):
                tok = self.next()
                if tok.k == 'id':
                    names.append(tok.v)
            self.next()
            for k, nm in enumerate(names):
                cname = self.fresh(nm)
                self.consts[norm(nm)] = (cname, INT)
                self.enum_lines.append(f'{cname} = {k}')
            return INT
        tok = self.next()
        if tok.k == 'str' or tok.k == 'num':        # subrange
            self.expect_op('..')
            self.next()
            return CHAR if tok.k == 'str' else INT
        ty = self.types.get(norm(tok.v))
        if ty is None:
            raise SyntaxError(f'line {tok.line}: type {tok.v}')
        return ty

    def const_int(self):
        neg = 1
        if self.isop('-'):
            self.next()
            neg = -1
        tok = self.next()
        if tok.k == 'num':
            return neg * int(tok.v, 8 if tok.v.startswith('0') and len(tok.v) > 1 else 10)
        if tok.k == 'str':
            return ord(tok.v[0])
        c = self.consts.get(norm(tok.v))
        if c and re.fullmatch(r'-?\d+', self.const_text(c[0])):
            return neg * int(self.const_text(c[0]))
        raise SyntaxError(f'line {tok.line}: bound {tok.v}')

    def const_text(self, cname):
        for line in self.enum_lines:
            if line.startswith(cname + ' = '):
                return line.split(' = ', 1)[1]
        return ''

    def record(self, name):
        rec = T('rec', name=name, fields={}, size=0, order=[])
        lines = []
        size = self.fields(rec, 0, lines, '  ')
        self.expect_kw('end')
        rec.size = size
        sname = name or self.fresh('rec')
        rec.sname = sname
        self.type_lines.append(f'struct {sname} {{\n' + '\n'.join(lines) + '\n};')
        return rec

    def fields(self, rec, off, lines, ind):
        """Field list at offset off; returns the end offset."""
        while True:
            self.comments()
            if self.iskw('case'):
                self.next()
                tag = self.next().v
                if self.isop(':'):
                    self.next()
                    tagty = self.next().v
                    self.add_field(rec, tag, INT, off, lines, ind)
                    off += 1
                self.expect_kw('of')
                lines.append(ind + 'union {')
                end = off
                while not self.iskw('end') and not self.isop(')'):
                    while not self.isop(':'):
                        self.next()
                    self.next()
                    self.expect_op('(')
                    sub = []
                    e = self.fields(rec, off, sub, ind + '    ')
                    self.expect_op(')')
                    if self.isop(';'):
                        self.next()
                    lines.append(ind + '  struct {\n' + '\n'.join(sub) + '\n' + ind + '  };')
                    end = max(end, e)
                lines.append(ind + '};')
                return end
            if self.peek().k != 'id':
                return off
            names = [self.next().v]
            while self.isop(','):
                self.next()
                names.append(self.next().v)
            self.expect_op(':')
            ty = self.type_expr()
            for nm in names:
                self.add_field(rec, nm, ty, off, lines, ind)
                off += self.size(ty)
            self.comments()
            if self.isop(';'):
                self.next()

    def add_field(self, rec, nm, ty, off, lines, ind):
        rec.fields.setdefault(norm(nm), (off, ty, nm))
        rec.order.append((off, nm, ty))
        lines.append(ind + self.decl(ty, nm) + ';')

    def size(self, ty):
        if ty.kind == 'arr':
            return (ty.hi - ty.lo + 1) * self.size(ty.elem)
        if ty.kind == 'rec':
            return ty.size
        return 1

    def ctype(self, ty):
        if ty.kind == 'ptr':
            tgt = self.types.get(ty.target)
            if tgt is not None and tgt.kind == 'rec':
                return f'struct {tgt.sname} *'
            return f'struct {ty.tname} *'
        if ty.kind == 'rec':
            return f'struct {ty.sname} '
        if ty.kind == 'alfa' or ty.kind == 'set' and GENERIC:
            return 'unsigned '                       # a whole word: << keeps all 48 bits
        if ty.kind == 'real':
            return 'double '
        return 'int '

    def decl(self, ty, nm):
        dims = ''
        while ty.kind == 'arr':
            dims += f'[{ty.hi - ty.lo + 1}]'
            ty = ty.elem
        return self.ctype(ty) + nm + dims

    def var_section(self, level, info):
        while self.peek().k == 'id':
            names = [self.next().v]
            while self.isop(','):
                self.next()
                names.append(self.next().v)
            self.expect_op(':')
            ty = self.type_expr()
            owner = None
            if self.isop(';'):
                semi = self.next()
                # a global that one routine alone uses: `% static in NAME`
                # on its line makes it a static of NAME (tools/globuse.py)
                tk = self.t[self.i]
                m = re.match(r'static in (\w+)', tk.v) if tk.k == 'com' and tk.line == semi.line else None
                if m and level == 1:
                    owner = norm(m.group(1))
            for nm in names:
                if level == 1:
                    cname = self.fresh(nm)
                    if owner:
                        self.statics.setdefault(owner, []).append('static ' + self.decl(ty, cname) + ';')
                    else:
                        self.glob_lines.append(self.decl(ty, cname) + ';')
                    self.scopes[-1][norm(nm)] = dict(cname=cname, type=ty, var=False)
                else:
                    cname = nm if norm(nm) not in C_RESERVED else 'k' + nm
                    st = norm(nm) in SHARED.get(info['nm'], ())
                    if info.get('hoist'):
                        cname = self.pfield(norm(nm), self.decl(ty, cname) + ';', cname)
                    elif st:                         # see SHARED
                        cname = self.fresh(cname)
                        self.sglobs.append(self.decl(ty, cname) + ';')
                    else:
                        info['locals'].append(self.decl(ty, cname) + ';')
                    self.scopes[-1][norm(nm)] = dict(cname=cname, type=ty, var=False, static=st)

    def routine(self, level):
        kind = self.next().v
        name = self.next().v
        nm = norm(name)
        params = None
        if self.isop('('):
            self.next()
            params = self.param_list()
        self.comments()
        ret = None
        if self.isop(':'):
            self.next()
            ret = self.type_expr()
        if self.isop(';'):
            self.next()
        forward = False
        if self.isop('+'):
            self.next()
            if self.isop(';'):
                self.next()
            forward = nm not in self.procs
        self.comments()
        if nm in self.procs and params is None:
            pinfo = self.procs[nm]
        elif nm in self.procs:
            pinfo = self.procs[nm]
        else:
            cname = name if norm(name) not in C_RESERVED | BUILTINS else 'k' + name
            out = self.cur is not None and not self.cur.get('hoist') and nm not in KEEP
            if out and (norm(cname) in self.fn_names or norm(cname) in self.used_names):
                cname = self.fresh(cname)
            params = list(params or [])
            extra = []
            if out and self.share is not None:
                for n in self.share.get(nm, ()):
                    v = self.lookup(n)
                    if v is None:                # its own local, which a routine
                        continue                 # nested in it uses (the closure)
                    params.append((n, v['cname'], v['type'], True))
                    extra.append(n)
            pinfo = dict(cname=cname, params=params, ret=ret, level=level, nm=nm, extra=extra)
            if out and self.cur['nm'] not in self.protod:      # it may call its parent
                self.protod.add(self.cur['nm'])
                self.protos.append(self.proto(self.procs[self.cur['nm']]) + ';')
            self.fn_names.add(norm(cname))
            self.procs[nm] = pinfo
            self.levels[nm] = level
            self.scope_procs.append(nm)
            if forward:
                (self.cur['protos'] if self.cur and not self.cur.get('hoist') and not out
                 else self.protos).append(self.proto(pinfo) + ';')
        if forward:
            return
        # body
        info = dict(pname=pinfo['cname'], locals=list(self.statics.pop(nm, [])), level=level,
                    protos=[], nested=[], ret=pinfo['ret'], nm=nm, hoist=nm == HOIST,
                    parent=self.cur)
        if info['hoist']:                                # its routines call it
            self.protos.append(self.proto(pinfo) + ';')
        outer_procs = len(self.scope_procs)
        sc = {}
        for (pn, cn, ty, var) in pinfo['params']:
            if info['hoist']:                            # a field of pg, see hoisted()
                cn = self.pfield(pn, self.ctype(ty) + ('*' if var else '') + cn + ';', cn)
            sc[pn] = dict(cname=cn, type=ty, var=var, param=True)
            if pn in pinfo.get('extra', ()):
                src = self.lookup(pn)
                sc[pn]['result'] = src.get('result')
                sc[pn]['var'] = ty.kind != 'arr'
        if self.nested_out(info):                        # the parent's scratch, its own here
            for n in OWN.get(nm, ()):
                v = self.lookup(n)
                info['locals'].append(self.decl(v['type'], v['cname']) + ';')
                sc[n] = dict(cname=v['cname'], type=v['type'], var=False)
        if pinfo['ret'] is not None:
            sc[nm] = dict(cname='rsl', type=pinfo['ret'], var=False, result=True)
        self.scopes.append(sc)
        saved = self.cur
        self.cur = info
        body = self.block(level, info)
        self.scopes.pop()
        self.cur = saved
        for k in self.scope_procs[outer_procs:]:     # the nested names go out of scope
            self.procs.pop(k, None)
        del self.scope_procs[outer_procs:]
        # a var parameter of a record type, or a pointer to a record passed by
        # value, whose fields the body reaches four times or more is a
        # register formal, as ccom's (three at most, the most used first), as
        # pas2c's register pins of with. A pointer whose address is taken, or
        # that a nested routine names (it could assign the frame word), stays
        # in memory: the register would go stale. A var parameter of a pointer
        # type needs 16 uses: *p is one ИК shorter, and few uses run in one
        # call (spec's t, with 12, took 8 words less but more time)
        cnt = []
        nested = '\n'.join(info['nested'])
        for (_, cn, ty, var) in pinfo['params']:
            if var and ty.kind == 'ptr':
                n = len(re.findall(rf'\(\*{cn}\)', body))
                if n >= 16:
                    cnt.append((-n, cn))
                continue
            if var:
                ok = ty.kind != 'arr' and self.rec_of(ty) is not None and self.rec_of(ty).sname
            else:
                tgt = self.types.get(ty.target) if ty.kind == 'ptr' else None
                ok = (tgt is not None and tgt.kind == 'rec' and tgt.sname
                      and not re.search(rf'&{cn}\b', body)
                      and not re.search(rf'(?<![.>])\b{cn}\b', nested))
            if ok:
                n = path_uses(re.sub(rf'\(\*{cn}\)\.', cn + '->', body), cn)
                if n >= 4:
                    cnt.append((-n, cn))
        head = self.proto(pinfo, [cn for _, cn in sorted(cnt)[:3]])
        loc = ''
        if pinfo['ret'] is not None:                 # nested routines may assign it
            loc += f'  {self.ctype(pinfo["ret"])}rsl;\n'
        loc += ''.join('  ' + l + '\n' for l in info['locals'])
        loc += ''.join('  ' + l + '\n' for l in info['protos'])
        loc += ''.join(self.indent(t) + '\n' for t in info['nested'])
        if pinfo['ret'] is not None:
            body = body.rstrip()
            assert body.endswith('}')
            body = body[:-1] + '  return rsl;\n}'
        text = head + '\n{\n' + loc + body.lstrip()[1:].lstrip('\n')
        if self.isop(';'):
            self.next()
        if info['hoist']:
            self.funcs.append(self.hoisted(pinfo, body))
        elif self.nested_out(info):
            self.funcs.append(text)
        elif self.cur is not None and not self.cur.get('hoist'):
            self.cur['nested'].append(text)
        else:
            self.funcs.append(text)

    def pfield(self, nm, decl, cname):
        """A local or parameter of programme as a field of pg: in pg.s if a
        nested programme must not change it (PSAVE)."""
        if nm in PSAVE:
            self.psave.append(decl)
            return 'pg.s.' + cname
        self.pstate.append(decl)
        return 'pg.' + cname

    def hoisted(self, pinfo, body):
        """The routine everything is nested in (programme), at file scope:
        its locals and parameters are the fields of one global struct, pg,
        and its routines are at file scope too (two levels: more registers
        for pins, and the parts of a future split need it). It recurses once
        for each C function (from funDef), so it keeps its caller's pg.s in a
        local copy, a struct assignment, which СИ makes a loop on registers;
        not when it is called for the file (level 1 or below), where nothing
        of the caller's pg is used afterwards. A var parameter can point
        into the caller's pg (funDef passes &pg.v27, &pg.obj1), so the body
        works on a copy, and the value goes out after pg.s is back."""
        self.glob_lines[0:0] = self.sglobs
        self.glob_lines[0:0] = ['struct psave {'] + ['  ' + l for l in self.psave] + ['};'] + \
            ['struct pstate {', '  struct psave s;                /* kept across a nested programme */'] + \
            ['  ' + l for l in self.pstate] + ['} pg;                            /* programme\'s frame */']
        ps = pinfo['params']
        sets, outs, keep = [], [], []
        for (pn, cn, ty, var) in ps:
            f = ('pg.s.' if pn in PSAVE else 'pg.') + cn
            if var:
                keep.append(f'  {self.ctype(ty)}{cn}0;')
                sets.append(f'  {cn}0 = *{cn};\n  {f} = &{cn}0;')
                outs.append(f'  *{cn} = {cn}0;')
            else:
                sets.append(f'  {f} = {cn};')
        body_fn = f'void {HOIST_BODY}(void)\n{{\n' + body.lstrip()[1:].lstrip('\n')
        wrap = (self.proto(pinfo) + '\n{\n  struct psave sv;\n  int nest;\n' + '\n'.join(keep) + '\n'
                "  nest = level > '1';            /* for a C function: keep the caller's */\n"
                '  if (nest)\n    sv = pg.s;\n' + '\n'.join(sets) + f'\n  {HOIST_BODY}();\n'
                '  if (nest)\n    pg.s = sv;\n' + '\n'.join(outs) + '\n}')
        return body_fn + '\n' + wrap

    def indent(self, text):
        return '\n'.join(('  ' + l) if l else l for l in text.split('\n'))

    def has_children(self):
        """Does the routine starting here contain nested routines?"""
        j = self.i
        depth = 0
        while True:
            tk = self.t[j]
            if tk.k == 'kw' and tk.v in ('proced', 'procedure', 'function') and depth == 0:
                return True
            if tk.k == 'op' and tk.v == '_(':
                return False
            if tk.k == 'eof':
                return False
            j += 1

    def param_list(self):
        params = []
        while not self.isop(')'):
            var = False
            if self.iskw('var'):
                self.next()
                var = True
            names = [self.next().v]
            while self.isop(','):
                self.next()
                names.append(self.next().v)
            self.expect_op(':')
            ty = self.type_expr()
            for nm in names:
                cn = nm if norm(nm) not in C_RESERVED else 'k' + nm
                params.append((norm(nm), cn, ty, var))
            if self.isop(';'):
                self.next()
        self.next()
        return params

    def proto(self, p, regs=()):
        ret = 'void ' if p['ret'] is None else self.ctype(p['ret'])
        ps = []
        for (_, cn, ty, var) in p['params']:
            if ty.kind == 'arr':
                ps.append(self.ctype(ty.elem) + '*' + cn)
            elif var:
                ps.append(('register ' if cn in regs else '') + self.ctype(ty) + '*' + cn)
            else:
                ps.append(('register ' if cn in regs else '') + self.ctype(ty) + cn)
        return f'{ret}{p["cname"]}({", ".join(ps) or "void"})'

    # -- statements
    def compound(self, top=False, ind='  '):
        self.expect_op('_(')
        out = []
        prev_asg = None
        while not self.isop('_)'):
            out += [ind + c for c in self.comments()]
            if self.isop('_)'):
                break
            s, prev_asg = self.statement(ind, prev_asg)
            # output@ := x; put(output): putchar(x), so that a constant x
            # needs no '\n' test at run time and och no store and load
            if (s == ind + 'putchar(och);' and out and out[-1].startswith(ind + 'och = ')
                    and out[-1].endswith(';') and '/*' not in out[-1]):
                out[-1] = ind + 'putchar(' + out[-1][len(ind) + 6:].rstrip(';') + ');'
                s = ''
            if s:
                out.append(s)
            out += [ind + c for c in self.comments()]
            if self.isop(';'):
                self.next()
        self.next()
        if top:
            return '{\n' + '\n'.join(out) + '\n}'
        return '{\n' + '\n'.join(out) + '\n' + ind[:-2] + '}'

    def statement(self, ind, prev_asg=None):
        """One statement as C text; returns (text, lhs of an assignment)."""
        tk = self.peek()
        if (tk.k == 'op' and tk.v in (';', '_)')) or (tk.k == 'kw' and tk.v in ('end', 'else', 'until')):
            return '', None
        if tk.k == 'op' and tk.v == '_(':
            return ind + self.compound(ind=ind + '  '), None
        if tk.k == 'num' and self.isop(':', 1):          # numeric label
            self.next()
            self.next()
            s, a = self.statement(ind, prev_asg)
            return f'{ind[:-1]}L{tk.v}:\n' + (s or ind + ';'), a
        if tk.k == 'op' and tk.v == '(' and self.peek(1).k == 'id' and self.isop(')', 2):
            self.next()
            lab = self.next().v
            self.next()
            self.labels_named.append(lab)
            s, a = self.statement(ind, prev_asg)
            self.labels_named.pop()
            return f'{ind[:-1]}{lab}:\n{s}\n{ind[:-1]}{lab}X: ;', a
        if tk.k == 'kw':
            v = tk.v
            if v == 'if':
                self.next()
                c = self.expr_bool()
                self.expect_kw('then')
                s1, _ = self.statement(ind + '  ')
                out = f'{ind}if ({c})\n{s1 or ind + "  ;"}'
                if self.iskw('else'):
                    self.next()
                    s2, _ = self.statement(ind + '  ')
                    out += f'\n{ind}else\n{s2 or ind + "  ;"}'
                    # both branches assign the same variable: one store of
                    # c ? a : b (an else-if chain is already one by then);
                    # its address once, so no call in it
                    m1 = re.fullmatch(re.escape(ind + '  ') + r'([^=\n]+?) = ([^\n]*);', s1 or '')
                    m2 = re.fullmatch(re.escape(ind + '  ') + r'([^=\n]+?) = ([^\n]*);', s2 or '')
                    if m1 and m2 and m1[1] == m2[1] and not re.search(r'\w\s*\(', m1[1]) \
                            and '/*' not in m1[2] + m2[2] and m1[1] != 'ich':
                        return f'{ind}{m1[1]} = {c} ? {m1[2]} : {m2[2]};', None
                return out, None
            if v == 'while':
                self.next()
                c = self.expr_bool()
                self.expect_kw('do')
                s1, _ = self.statement(ind + '  ')
                return f'{ind}while ({c})\n{s1 or ind + "  ;"}', None
            if v == 'repeat':
                self.next()
                body = []
                pa = None
                while not self.iskw('until'):
                    body += [ind + '  ' + c for c in self.comments()]
                    if self.iskw('until'):
                        break
                    s, pa = self.statement(ind + '  ', pa)
                    if s:
                        body.append(s)
                    if self.isop(';'):
                        self.next()
                self.next()
                c = self.expr_bool()
                return f'{ind}do {{\n' + '\n'.join(body) + f'\n{ind}}} while (!({c}));', None
            if v == 'for':
                self.next()
                var = self.designator()[0]
                self.expect_op(':=')
                a = self.expr()[0]
                down = self.next().v == 'downto'
                b = self.expr()[0]
                self.expect_kw('do')
                s1, _ = self.statement(ind + '  ')
                op, step = ('>=', '--') if down else ('<=', '++')
                return f'{ind}for ({var} = {a}; {var} {op} {b}; {var}{step})\n{s1}', None
            if v == 'case':
                return self.case_stmt(ind), None
            if v == 'select':
                return self.select_stmt(ind), None
            if v == 'with':
                return self.with_stmt(ind), None
            if v == 'goto':
                self.next()
                lab = self.next().v
                return f'{ind}goto {"L" + lab if lab[0].isdigit() else lab};', None
            if v == 'exit':
                self.next()
                lab = self.next().v
                return f'{ind}goto {lab}X;', None
            raise SyntaxError(f'line {tk.line}: statement _{v}')
        if tk.k == 'id':
            nm = norm(tk.v)
            if nm == norm('exit'):
                self.next()
                if self.cur and self.cur['ret'] is not None:
                    return f'{ind}return rsl;', None
                return f'{ind}return;', None
            if nm == norm('code') or nm == norm('СОDЕ'):
                return ind + self.code_stmt(), None
            # assignment or call
            save = self.i
            lhs, lty = self.designator()
            if self.isop(':='):
                self.next()
                if self.isop(';') or self.isop('_)') or self.iskw('else') or self.iskw('end') \
                        or self.peek().k == 'com':
                    if prev_asg:
                        return f'{ind}{lhs} = {prev_asg};', lhs
                    return f'{ind}{lhs} = 0; /* FIXME A := ; */', lhs
                if self.isop('[') and (lty is None or lty.kind != 'set'):
                    return self.constructor(ind, lhs, lty), None
                rhs, rty = self.expr()
                if lhs == 'ich':
                    return f'{ind}ich = {rhs}; /* FIXME input@ := */', None
                return f'{ind}{lhs} = {rhs};', lhs
            self.i = save
            t = self.call_stmt()
            return ind + (t if t.startswith('{') else t + ';'), None
        raise SyntaxError(f'line {tk.line}: statement at {tk!r}')

    def case_stmt(self, ind):
        self.next()
        e = self.expr()[0]
        self.expect_kw('of')
        out = [f'{ind}switch ({e}) {{']
        bare_end = lambda: self.iskw('end') or (self.peek().k == 'id' and self.peek().v == 'end')
        while not bare_end():
            out += [ind + c for c in self.comments()]
            if bare_end():
                break
            labs = []
            while True:
                labs.append(self.case_label())
                if self.isop(','):
                    self.next()
                    continue
                break
            self.expect_op(':')
            s, _ = self.statement(ind + '  ')
            out.append(''.join(f'{ind}case {l}:\n' for l in labs) + (s or '') + f'\n{ind}  break;')
            out += [ind + c for c in self.comments()]
            if self.isop(';'):
                self.next()
        self.next()
        out.append(ind + '}')
        return '\n'.join(out)

    def case_label(self):
        tok = self.peek()
        if tok.k == 'str':
            self.next()
            return self.lit(tok)[0]
        return self.expr()[0]

    def select_stmt(self, ind):
        self.next()
        out = []
        first = True
        while not self.iskw('end'):
            self.comments()
            if self.iskw('end'):
                break
            if self.peek().k == 'id' and norm(self.peek().v) == norm('T') and self.isop(':', 1):
                self.next()
                c = None
            else:
                c = self.expr_bool()
            self.expect_op(':')
            s, _ = self.statement(ind + '  ')
            if c is None:
                out.append(f'{ind}else\n{s}' if not first else s)
            else:
                out.append(f'{ind}{"" if first else "else "}if ({c})\n{s}')
            first = False
            if self.isop(';'):
                self.next()
        self.next()
        return '\n'.join(out)

    def with_stmt(self, ind):
        self.next()
        target, ty = self.designator()
        self.expect_kw('do')
        rec = self.rec_of(ty)
        # with p@ (or a var parameter, (*p)): pin p as pas2c's `register`,
        # which binds the record once, as Pascal's with does, when it is used
        # four times or more (a pin survives calls: the callee saves the registers it pins)
        m = re.fullmatch(r'\(\*(\w+)\)', target) or re.fullmatch(r'(\w+)\[0\]', target)
        # not a parameter of this routine: the with uses it as it is, and the
        # register formals (see proc) count those uses; a pin would copy it,
        # from a register if it is one
        if m and any(v.get('param') and v['cname'] == m.group(1)
                     for v in self.scopes[-1].values()):
            m = None
        if m and rec is not None and rec.sname:
            save = self.i
            wp = f'wp{len(self.withs)}'
            self.withs.append(('(*' + wp + ')', rec))
            s, _ = self.statement(ind + '  ')
            self.withs.pop()
            # Pascal-autocode's with reads the fields through the pointer
            # each time: a body that assigns the pointer must not see a pin
            moved = re.search(rf'(?<![\w.>]){re.escape(m.group(1))} = (?!=)', s)
            if path_uses(s, wp) >= 4 and not moved:
                return (f'{ind}{{\n{ind}  register struct {rec.sname} *{wp} = {m.group(1)};\n'
                        f'{s}\n{ind}}}')
            self.i = save                             # not worth it: as before
        self.withs.append((target, rec))
        s, _ = self.statement(ind)
        self.withs.pop()
        return s

    def code_stmt(self):
        self.next()
        self.expect_op('(')
        depth = 1
        parts = []
        # raw text: re-read characters between the parentheses
        tokstart = self.t[self.i]
        while True:
            tk = self.next()
            if tk.k == 'op' and tk.v == '(':
                depth += 1
            if tk.k == 'op' and tk.v == ')':
                depth -= 1
                if depth == 0:
                    break
            parts.append(tk.v if tk.k != 'kw' else '_' + tk.v)
        return 'asm("' + ''.join(str(p) for p in parts) + '"); /* FIXME code(): registers */'

    def constructor(self, ind, lhs, lty):
        self.expect_op('[')
        vals = []
        cur = ''
        while True:
            if self.isop(']'):
                vals.append(cur)
                self.next()
                break
            if self.isop(','):
                vals.append(cur)
                cur = ''
                self.next()
                continue
            cur = self.expr()[0]
        rec = self.rec_of(lty)
        if rec is None:
            return f'{ind}/* FIXME constructor */ {lhs} = [{", ".join(vals)}];'
        out = []
        tag = None
        for k, v in enumerate(vals):
            if not v:
                continue
            fields = [f for (off, f, ty) in rec.order if off == k]
            if not fields:
                out.append(f'{ind}/* FIXME constructor offset {k} */')
                continue
            f = fields[0]
            if len(fields) > 1 and tag is not None:
                f = self.variant_field(rec, k, tag) or f
            if k == 4 or norm(fields[0]) == norm('cl'):
                tag = v
            out.append(f'{ind}  {self.member(lhs, f)} = {v};')
        # through a pointer, pin it as pas2c's `register` does, for four
        # fields or more (a pin survives calls: the callee saves the registers it pins)
        m = re.fullmatch(r'\(\*(\w+)\)', lhs) or re.fullmatch(r'(\w+)\[0\]', lhs)
        if m and rec.sname and len(out) >= 4:
            ptr = m.group(1)
            out = [o.replace(self.member(lhs, ''), 'rp->', 1) if self.member(lhs, '') else o for o in out]
            out.insert(0, f'{ind}  register struct {rec.sname} *rp = {ptr};')
        return f'{ind}{{\n' + '\n'.join(out) + f'\n{ind}}}'

    def variant_field(self, rec, off, tag):
        return None

    def member(self, lhs, f):
        if lhs.endswith('->') or lhs.endswith('.'):
            return lhs + f
        if lhs.startswith('(*') and lhs.endswith(')'):
            return lhs[2:-1] + '->' + f
        if lhs.endswith('[0]'):
            return lhs[:-3] + '->' + f
        return lhs + '.' + f

    def rec_of(self, ty):
        if ty is None:
            return None
        if ty.kind == 'rec':
            return ty
        return None

    # -- calls
    def args(self):
        out = []
        if not self.isop('('):
            return out
        self.next()
        while not self.isop(')'):
            out.append(self.arg())
            if self.isop(','):
                self.next()
            elif self.isop(';'):
                self.next()
        self.next()
        return out

    def arg(self):
        """(text, type, width) of an actual parameter, with an optional :w."""
        tok = self.peek()
        e, ty = self.expr()
        w = None
        if self.isop(':'):
            self.next()
            w = self.expr()[0]
        return e, ty, w, tok

    def put_lit(self, body, enc):
        """Printing the literal text body (C escapes): up to 6 characters
        are one word for ГГ (a load and a call, the word shared in the
        constant pool) rather than putstr's address, call and string; one
        character is putchar. ГГ drops leading zero bytes, so a text that
        starts with code 0 ('0' in both encodings) stays putstr, and so
        does a line end, which only putchar and putstr print as one."""
        t = re.findall(r'\\[0-7]{3}|\\.|.', body)
        if '\\n' in t or not 1 <= len(t) <= 6 or t[0] in ('0', '\\000'):
            return f'putstr(\x00{enc}"{body}")'
        return f"{'putchar' if len(t) == 1 else 'ГГ'}(\x00{enc}'{body}')"

    def with_nl(self, call):
        """call, then a line end: putstr(s) becomes puts(s), as in C"""
        if call.startswith('putstr('):
            return 'puts(' + call[len('putstr('):]
        return call + "; putchar('\\n')"

    def write_printf(self, args, ln):
        """write(a, b, ...) of several arguments: one printf, the literals in
        its format; x:0 is %d, a char %c, a string variable %s. СИАДС's
        printf reads % and the conversion letters in GOST, so in an ITM
        (a0) literal they are octal escapes, which СИ takes as written in
        every encoding. Literals alone make one putstr."""
        encs = {t0.enc for e, ty, w, t0 in args if t0.k == 'str'}
        assert len(encs) <= 1, 'write with literals of both encodings'
        enc = encs.pop() if encs else 1
        conv = {'d': '%d', 'c': '%c', 's': '%s'} if enc else \
               {'d': '\\126\\077', 'c': '\\126\\061', 's': '\\126\\110'}
        pieces, rest = [], []                  # (text, is a literal's)
        for e, ty, w, t0 in args:
            if w is not None:
                assert w.strip() == '0', 'write with a width other than 0'
                pieces.append((conv['d'], False))
                rest.append(e)
            elif t0.k == 'str' and e == self.lit(t0)[0]:      # a literal
                pre = f'\x00{t0.enc}'
                pieces.append((self.lit(t0, 'str')[0][len(pre) + 1:-1], True))
            else:
                pieces.append((conv['s' if ty == 'str' else 'c'], False))
                rest.append(e)
        if ln and rest:
            pieces.append(('\\n', True))
        if not rest:                    # chunks of at most 400 characters,
            chunks = ['']               # for cc.c's lines under 512
            for p, _ in pieces:         # (not inside an escape \ooo)
                for t in re.findall(r'\\[0-7]{3}|\\.|.', p):
                    if len(chunks[-1]) + len(t) > 400:
                        chunks.append('')
                    chunks[-1] += t
            calls = [self.put_lit(c, enc) for c in chunks]
            if ln:
                calls[-1] = self.with_nl(calls[-1])
            return calls[0] if len(calls) == 1 else '{ ' + '; '.join(calls) + '; }'
        # a % of a GOST literal is printf's own: %%; an ITM % is another code
        fmt = ''.join(p.replace('%', '%%') if lit and enc else p for p, lit in pieces)
        return f'printf(\x00{enc}"{fmt}", {", ".join(rest)})'

    def call_stmt(self):
        tok = self.next()
        nm = norm(tok.v)
        if nm in (norm('write'), norm('writeln')):
            args = self.args()
            if len(args) > 1:
                return self.write_printf(args, nm == norm('writeln'))
            parts = []
            for e, ty, w, t0 in args:
                if w is not None:
                    parts.append(f'printi({e})')
                elif ty == 'str' or (ty is ALFA and e.lstrip().endswith("'") and len(t0.v) > 1):
                    if ty == 'str' and (t0.k != 'str' or e != self.lit(t0)[0]):
                        parts.append(f'putstr({e})')
                    else:
                        pre = f'\x00{t0.enc}'
                        parts.append(self.put_lit(self.lit(t0, 'str')[0][len(pre) + 1:-1], t0.enc))
                else:
                    parts.append(f'putchar({e})')
            if nm == norm('writeln'):
                if parts:
                    parts[-1:] = self.with_nl(parts[-1]).split('; ')
                else:
                    parts.append("putchar('\\n')")
            if len(parts) > 1:
                return '{ ' + '; '.join(parts) + '; }'
            return parts[0] if parts else ''
        if nm == norm('ГГ'):
            parts = [f'ГГ({e})' for e, ty, w, t0 in self.args()]
            if len(parts) > 1:
                return '{ ' + '; '.join(parts) + '; }'
            return parts[0]
        if nm == norm('get'):
            self.args()
            return 'ich = getchar()'
        if nm == norm('put'):
            self.args()
            return 'putchar(och)'
        if nm == norm('rewrite'):
            self.args()
            return 'rewrite()'
        if nm == norm('mapia') or nm == norm('mapai'):
            a = self.args()
            return f'{a[1][0]} = {tok.v.lower()}({a[0][0]})'
        if nm == norm('MAPГА'):
            a = self.args()
            return f'{a[1][0]} = МАРГА({a[0][0]})'
        if nm == norm('MAPЯГА'):
            a = self.args()
            return f'{a[1][0]} = МАРЯГА({a[0][0]})'
        if nm == norm('TNL'):                        # a char sets the prefix (SL)
            a = self.args()
            if a[0][1] is CHAR:
                return f'tnlset({a[0][0]})'
            return f'{a[0][0]} = tnl()'
        if nm == norm('setup'):
            a = self.args()
            return f'{a[0][0]} = mark()'
        if nm == norm('rollup'):
            a = self.args()
            return f'release({a[0][0]})'
        if nm == norm('pck'):
            a = self.args()
            return f'{a[1][0]} = pck(&{a[0][0]})'
        if nm == norm('unpck'):
            a = self.args()
            return f'unpck(&{a[0][0]}, {a[1][0]})'
        if nm == norm('new'):
            self.expect_op('(')
            p, pty = self.designator()
            upto = None
            if self.isop(';'):
                self.next()
                upto = self.next().v
            self.expect_op(')')
            tgt = self.types.get(pty.target) if pty is not None and pty.kind == 'ptr' else None
            if tgt is None:
                return f'{p} = malloc(1) /* FIXME new */'
            n = tgt.size if upto is None else tgt.fields[norm(upto)][0] + 1
            return f'{p} = ({self.ctype(pty)})malloc({n})'
        p = self.procs.get(nm)
        if p is None:
            a = self.args()
            return f'{tok.v}({", ".join(x[0] for x in a)}) /* FIXME unknown */'
        return self.call(p)

    def call(self, p):
        a = self.args()
        if self.share is None and self.cur is not None:
            self.calls.setdefault(self.cur['nm'], set()).add(p.get('nm'))
        texts = []
        for k, (e, ty, w, t0) in enumerate(a):
            if k < len(p['params']) and p['params'][k][3] and p['params'][k][2].kind != 'arr':
                if e.startswith('(*') and e.endswith(')') and e.count('(') == 1:
                    texts.append(e[2:-1])
                else:
                    texts.append('&' + e)
            else:
                texts.append(e)
        for n in p.get('extra', ()):                # the parent's variables it uses
            v = self.lookup(n)
            if v.get('var') or v['type'].kind == 'arr':
                texts.append(v['cname'])
            else:
                texts.append('&' + v['cname'])
        return f'{p["cname"]}({", ".join(texts)})'

    # -- expressions: (text, type), Pascal precedence, C output with parentheses
    def expr_bool(self):
        e, ty = self.expr()
        return e

    def expr(self):
        a, at = self.simple()
        tk = self.peek()
        if tk.k == 'op' and tk.v in ('=', '#', '<', '>', '<=', '>=', '⩽', '⩾', '≠'):
            self.next()
            b, bt = self.simple()
            op = {'=': '==', '#': '!=', '≠': '!=', '⩽': '<=', '⩾': '>='}.get(tk.v, tk.v)
            return f'{a} {op} {b}', BOOL
        if tk.k == 'kw' and tk.v == 'in':
            self.next()
            nb = self.next()
            # the letter range, inline: 103,303 calls of a helper compiling
            # cc.c (tools/leaves.py), each costing more than its test
            if nb.k == 'id' and norm(nb.v) == norm('letter') and \
                    re.fullmatch(r'\w+', a):
                return f'({a} >= 040 && {a} <= 0114)', BOOL
            self.i -= 1
            if nb.k == 'op' and nb.v == '[':             # constant elements: compare
                items = self.set_items()
                if re.fullmatch(r'[\w.>\-\[\]]+', a):
                    alts = [f'{a} == {lo}' if lo == hi else f'{a} >= {lo} && {a} <= {hi}'
                            for lo, hi in items]
                    return ' || '.join(f'({x})' if len(alts) > 1 and '&&' in x else x
                                       for x in alts) if len(alts) == 1 else \
                        '(' + ' || '.join(f'({x})' if '&&' in x else x for x in alts) + ')', BOOL
                vals = [(cnum(lo), cnum(hi)) for lo, hi in items]
                b = setword(vals)
            else:
                b, _ = self.simple()
            # a set is all 48 bits: an int's << would keep 41
            return f'(((unsigned){self.par(b, "<<")} << {self.par(a, "<<")} & 04000000000000000) != 0)', BOOL
        return a, at

    def simple(self):
        neg = ''
        if self.isop('-'):
            self.next()
            neg = '-'
        elif self.isop('+'):
            self.next()
        a, at = self.term()
        if neg:
            a = '-' + a
        while True:
            tk = self.peek()
            if tk.k == 'op' and tk.v in ('+', '-', '|', '∨'):
                self.next()
                b, bt = self.term()
                if tk.v in ('|', '∨'):
                    if at is BOOL or bt is BOOL:
                        a, at = f'{self.par(a, "||")} || {self.par(b, "||")}', BOOL
                    else:
                        a, at = f'({a} | {b})', INT
                elif GENERIC and (at.kind == 'set' or bt.kind == 'set'):
                    a, at = (f'({a} | {b})' if tk.v == '+' else f'({a} & ~{self.par(b, "~")})'), SET
                else:
                    a, at = f'{a} {tk.v} {self.par(b, "+")}', INT
                continue
            return a, at

    def term(self):
        a, at = self.factor()
        while True:
            tk = self.peek()
            if tk.k == 'op' and tk.v in ('*', '/', '&', '∧'):
                self.next()
                b, bt = self.factor()
                if tk.v in ('&', '∧'):
                    if at is BOOL or bt is BOOL:
                        a, at = f'{self.par(a, "&&")} && {self.par(b, "&&")}', BOOL
                    else:
                        a, at = f'({a} & {b})', INT
                elif GENERIC and tk.v == '*' and (at.kind == 'set' or bt.kind == 'set'):
                    a, at = f'({a} & {b})', SET
                else:
                    a, at = f'{self.par(a, "*")} {tk.v} {self.par(b, "*")}', INT
                continue
            if tk.k == 'kw' and tk.v in ('div', 'mod'):
                self.next()
                b, bt = self.factor()
                a, at = f'{self.par(a, "*")} {"/" if tk.v == "div" else "%"} {self.par(b, "*")}', INT
                continue
            return a, at

    def set_items(self):
        """[a, b..c]: the pairs (lo, hi) of C texts."""
        self.expect_op('[')
        items = []
        while not self.isop(']'):
            a, _ = self.simple()
            b = a
            if self.isop('..'):
                self.next()
                b, _ = self.simple()
            items.append((a, b))
            if self.isop(','):
                self.next()
        self.next()
        return items

    def par(self, e, op):
        if re.fullmatch(r"[\w\[\]\.\->*()'&]+", e) and ' ' not in e:
            return e
        return f'({e})'

    def factor(self):
        tk = self.peek()
        if tk.k == 'num':
            self.next()
            return tk.v, INT
        if tk.k == 'str':
            self.next()
            return self.lit(tk)
        if tk.k == 'op' and tk.v == '(':
            self.next()
            e, ty = self.expr()
            self.expect_op(')')
            return f'({e})', ty
        if tk.k == 'op' and tk.v in ('~', '¬'):
            self.next()
            e, ty = self.factor()
            if ty is BOOL:
                return f'!{self.par(e, "!")}', BOOL
            return f'~{self.par(e, "~")}', INT
        if tk.k == 'op' and tk.v == '[':
            items = self.set_items()
            vals = [(cnum(a), cnum(b)) for a, b in items]
            if all(a is not None and b is not None for a, b in vals):
                return setword(vals), SET
            parts = []
            for a, b in items:
                if a == b:
                    parts.append(f'(04000000000000000 >> {self.par(a, ">>")})')
                elif cnum(b) == 47:
                    parts.append(f'({ALL} >> {self.par(a, ">>")})')
                else:
                    parts.append(f'({ALL} >> {self.par(a, ">>")} & ~({ALL} >> {self.par(b, ">>")} >> 1))')
            return ' | '.join(parts) if len(parts) > 1 else parts[0], SET
        if tk.k == 'kw' and tk.v == 'nil':
            self.next()
            return '0', INT
        if tk.k == 'id':
            nm = norm(tk.v)
            if nm in self.consts and not self.lookup(tk.v) and not self.with_field(tk.v):
                self.next()
                c = self.consts[nm]
                return c[0], c[1]
            fn = {norm('ord'): '', norm('chr'): '', norm('ptr'): ''}
            if nm in fn and self.isop('(', 1):
                self.next()
                a = self.args()
                return a[0][0], INT
            if nm == norm('succ') or nm == norm('pred'):
                self.next()
                a = self.args()
                return f'{self.par(a[0][0], "+")} {"+" if nm == norm("succ") else "-"} 1', INT
            if nm == norm('ref'):
                self.next()
                a = self.args()
                return f'(int)&{a[0][0]}', INT
            if nm in (norm('false'), norm('true')) and not self.lookup(tk.v):
                self.next()
                return ('1' if nm == norm('true') else '0'), BOOL
            if nm == norm('odd'):
                self.next()
                a = self.args()
                return f'({a[0][0]} & 1)', BOOL
            if nm == norm('shift') and not self.lookup(tk.v):   # СД 64+n: n > 0 right
                self.next()
                a = self.args()
                n = cnum(a[1][0])
                if n is not None:
                    return (f'({a[0][0]} >> {n})' if n >= 0 else f'({a[0][0]} << {-n})'), a[0][1]
                self.helpers.add('shift')
                return f'shift({a[0][0]}, {a[1][0]})', a[0][1]
            if nm in (norm('card'), norm('minel')) and not self.lookup(tk.v):
                self.next()
                a = self.args()
                f = 'card' if nm == norm('card') else 'minel'
                self.helpers.add(f)
                return f'{f}({a[0][0]})', INT
            if nm == norm('trunc'):                 # C's (int) truncates toward zero too
                self.next()
                a = self.args()
                return f'(int)({a[0][0]})', INT
            if nm == norm('abs'):
                self.next()
                a = self.args()
                return f'iabs({a[0][0]})', INT
            if nm == norm('time') and not self.lookup(tk.v) and nm not in self.procs:
                pass
            v = self.lookup(tk.v)
            if v is not None and v.get('result') and (self.isop('(', 1) or True) \
                    and nm in self.procs and self.isop('(', 1):
                v = None                             # a recursive call
            if v is None and nm in self.procs and not self.with_field(tk.v):
                self.next()
                p = self.procs[nm]
                self.i -= 1
                self.next()
                text = self.call(p)
                return text, p['ret'] if p['ret'] is not None else INT
            d, ty = self.designator()
            return d, ty
        raise SyntaxError(f'line {tk.line}: factor {tk!r}')

    def with_field(self, name):
        for target, rec in reversed(self.withs):
            if rec is not None and norm(name) in rec.fields:
                return target, rec
        return None

    def designator(self):
        tok = self.next()
        nm = norm(tok.v)
        if nm == norm('input') and self.isop('@'):
            self.next()
            return 'ich', CHAR
        if nm == norm('output') and self.isop('@'):
            self.next()
            return 'och', CHAR
        wf = self.with_field(tok.v)
        v = self.lookup(tok.v)
        if wf and not v:
            target, rec = wf
            off, ty, fname = rec.fields[nm]
            text, ty = self.member(target, fname), ty
        elif v is None:
            c = self.consts.get(nm)
            if c:
                return c[0], c[1]
            text, ty = tok.v + ' /* FIXME ? */', None
        else:
            ty = v['type']
            if v.get('var') and ty.kind != 'arr':
                text = f'(*{v["cname"]})'
            else:
                text = v['cname']
        while True:
            if self.isop('['):
                self.next()
                idx = [self.expr()[0]]
                while self.isop(','):
                    self.next()
                    idx.append(self.expr()[0])
                self.expect_op(']')
                for e in idx:
                    if ty is not None and ty.kind == 'arr':
                        lo = ty.lo
                        sub = e if lo == 0 else (f'{e} - {lo}' if lo > 0 else f'{e} + {-lo}')
                        text = f'{text}[{sub}]'
                        ty = ty.elem
                    else:
                        text = f'{text}[{e}]'
                continue
            if self.isop('@'):
                self.next()
                tgt = self.types.get(ty.target) if ty is not None and ty.kind == 'ptr' else None
                if self.isop('.'):
                    self.next()
                    f = self.next().v
                    if tgt is not None and norm(f) in tgt.fields:
                        off, fty, fname = tgt.fields[norm(f)]
                        text, ty = f'{text}->{fname}', fty
                    else:
                        text, ty = f'{text}->{f}', None
                else:
                    text, ty = f'{text}[0]', tgt
                continue
            if self.isop('.'):
                self.next()
                f = self.next().v
                if ty is not None and ty.kind == 'rec' and norm(f) in ty.fields:
                    off, fty, fname = ty.fields[norm(f)]
                    text, ty = f'{text}.{fname}', fty
                else:
                    text, ty = f'{text}.{f}', None
                continue
            break
        return text, ty

    # -- output
    def emit(self):
        out = ['/* cc.c: СИ in C, translated from cc.pas by tools/p2c.py and then by hand */', '']
        if self.kopt:
            out.insert(0, f'/*=K{self.kopt}*/')       # the heap size of the Pascal option
        out.append('enum {')
        out += ['  ' + l + ',' for l in self.enum_lines]
        out.append('  ENDENUM\n};')
        out += self.type_lines
        out += ['int ich, och;                 /* input@, output@ */']
        out += [HELPERS]
        if 'shift' in self.helpers:
            out.append('/* shift(x, n): СД 64+n, right for n > 0, left for n < 0 */\n'
                       'unsigned shift(unsigned x, int n) { if (n >= 0) return x >> n; return x << -n; }')
        if 'minel' in self.helpers:
            out.append('/* minel(s): the least element of a set, the highest bit */\n'
                       'int minel(unsigned s) { int n; n = 0; while (s && !(s >> 47)) { n++; s = s << 1; } return n; }')
        if 'card' in self.helpers:
            out.append('/* card(s): the elements of a set */\n'
                       'int card(unsigned s) { int n; n = 0; while (s) { n = n + (s >> 47); s = s << 1; } return n; }')
        out += self.glob_lines
        out += self.protos
        out += self.funcs
        out.append(self.main)
        text = '\n'.join(out) + '\n'
        res, enc = [], 1
        for part in text.split('\x00')[1:]:
            pass
        pieces = text.split('\x00')
        res.append(pieces[0])
        for piece in pieces[1:]:
            e, rest = int(piece[0]), piece[1:]
            if e != enc:
                res.append(f'/*=A{e}*/ ')
                enc = e
            res.append(rest)
        return ''.join(res)


HOIST = norm('programme')    # the routine everything is nested in


class Everything:
    """A set that holds every name."""
    def __contains__(self, x):
        return True
HOIST_BODY = 'pgbody'
# programme's locals and parameters that a nested programme (funDef's) must
# leave as they were, found with tools/pglive.py: the state of the function
# being compiled, which stmt, decl, L4225, exitL and the end of pgbody read
# after a nested function, and funDef's own v2L, v25, v28, read after its
# call. The rest are written before they are read (e1, e2, obj2, v26, v2D),
# come back through the var parameters (v27, obj1), or funDef sets them
# after the call (protoD).
# the parent's variables that a routine moved out of it writes before it
# reads them, and that the parent does not read after the call: its own
OWN = {norm(r): {norm(v) for v in vs} for r, vs in
       (('rtFun', ['i']), ('declStFun', ['i']), ('lineMk', ['m']), ('getId', ['c']),
        ('put1', ['c']))}
# a parent's variables that the routines moved out of it share as file
# statics, not var parameters: the parent does not read them after a
# recursive call (decl's end after funDef's definition; typeCheck returns
# what chain gave; form1's recursion is its last statement; form2 does not
# recurse). Placed after pg, for short addresses
SHARED = {norm(r): {norm(v) for v in vs} for r, vs in ()}
# routines left nested in their parent: those that use its variables, each
# of which costs 22 to 40 words at file scope (parameters or statics);
# P2C_KEEP replaces the list, to measure
KEEP = {norm(n) for n in os.environ.get(
    'P2C_KEEP', 'chain,readTg,addInst,put1,addVar').split(',') if n}
PSAVE = {norm(n) for n in ('a21', 'a22', 'v2B', 'v2V', 'v2T', 'lb0', 'lb1', 'v2J',
                           'hiB', 'dSeen', 'swBase', 'swDef', 'v2L', 'v25', 'v28')}


def path_uses(s, wp):
    """wp's uses in s on one way through it: a switch's arms are
    alternatives, of which one runs, so only the arm with the most uses
    counts (the pin costs its load, and a save and restore by the entry and
    exit, against one instruction a use)"""
    def uses(t):
        return len(re.findall(rf'\b{wp}->', t))
    m = re.search(r'^( *)switch \(.*\) \{\n', s, re.M)
    if not m:
        return uses(s)
    ind = m.group(1)
    end = s.index('\n' + ind + '}', m.end())
    arms = re.split(rf'^{ind}(?:case [^\n]*|default):\n', s[m.end():end], flags=re.M)
    return uses(s[:m.start()] + s[end:]) + max(uses(a) for a in arms)


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('src', nargs='?', default=str(ROOT / 'cc.pas'))
    ap.add_argument('-o', default=str(ROOT / 'build/cc-draft.c'))
    ap.add_argument('--generic', action='store_true',
                    help="another source than cc.pas: none of cc.pas's own lists "
                    "(OWN, KEEP), and a nested programme keeps all of pg")
    args = ap.parse_args()
    if args.generic:
        global GENERIC, PSAVE
        GENERIC = True
        OWN.clear()
        KEEP.clear()
        PSAVE = Everything()       # what a nested programme must keep is not known
    text = Path(args.src).read_text()
    toks = lex(text)
    first = P2C(toks)                            # what the nested routines use
    try:
        first.program()
    except SyntaxError as e:
        sys.exit(f'{args.src}: {e}')
    share = {}
    for r, ns in first.uses.items():
        share[r] = set(ns) - OWN.get(r, set())
    lev = first.levels
    changed = True                               # and what the siblings they call use
    while changed:
        changed = False
        for r, cs in first.calls.items():
            for c in cs:
                # one that uses nothing itself may call one that does, but
                # not through a call of its own parent
                if c in share and r not in share and lev.get(c, 0) >= lev.get(r, 99):
                    share[r] = set()
                if c in share and r in share and c != r and not share[c] <= share[r]:
                    share[r] |= share[c]
                    changed = True
    share = {r: sorted(ns) for r, ns in share.items()}
    p = P2C(toks, share)
    m = re.match(r'\(\*=[^*]*?\bk(\d+)', text)
    # 2K more than cc.pas's for cc.c: the C-built compiler is smaller, and its
    # stack, which lies above the heap, has to start above 057777. НАБЛ's
    # cells at 57760-57777 (57770: the archive's name) must survive the
    # compiler; and pc.c, the Pascal translator in C, needs the second K.
    # Another source keeps its own K (pc.c: the stack ends below ПАСК)
    p.kopt = (int(m.group(1)) + (0 if GENERIC else 2)) if m else None
    try:
        p.program()
    except SyntaxError as e:
        tk = p.t[p.i] if p.i < len(p.t) else None
        sys.exit(f'{args.src}: {e} (near token {p.i}: {tk!r})')
    Path(args.o).parent.mkdir(parents=True, exist_ok=True)
    Path(args.o).write_text(p.emit())
    print(f'{args.o}: {sum(1 for _ in Path(args.o).open())} lines, '
          f'{Path(args.o).read_text().count("FIXME")} FIXME')


if __name__ == '__main__':
    main()
