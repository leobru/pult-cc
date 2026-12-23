/*=K12*/
/* СИПРЕП: the preprocessor of СИ (doc/driver.md, "The preprocessor").

   After v7besm's cmd/cpp, cut down: #define with and without parameters,
   #undef, #if, #ifdef, #ifndef, #elif, #else, #endif, #include. A name is one word of
   at most 6 characters, so there are no strings to compare. Instead of
   cpp's buffer with text pushed back there is a stack of texts being read
   (macro bodies and arguments) over the file.

   INPUT is the source, or an archive file while it is included; the output
   goes to the drum area that the driver has set for OUTPUT, a zone at a
   time from page 35, past АДСИС, whose OUTPUT is left for messages.
   Compiled by СИ itself: no preprocessor features here. */

enum {
    EOT = 0172,                         /* the end of a text */
    END = 0377,                         /* the end of a body or an argument */
    BLUE = 0176,                        /* before a name never to be replaced */
    PRM = 0200,                         /* PRM+n in a body: parameter n */
    OBUF = 072000, OEND = 074000,       /* page 35 */
    ODSC = 075223,                      /* the exchange word that writes it */
    OLIM = 075204,                      /* how many zones there are */
    HEAP = 12200,                       /* of the 12K of K12 */
    NPRM = 16, NBODY = 600, NARGS = 1500, NPRE = 3000, NIF = 32, NINC = 3
};
enum { ORD, LET, DIG, QUO, SLA, NL, DIR, FIN, BLU };         /* cls */

struct mac {
    unsigned nm;
    struct mac *nx;
    int np;                             /* -1: no parameter list */
    int use;                            /* bit n: the body names parameter n */
    char *body;
};
struct src {
    char *p;
    struct mac *m;                      /* whose body it is; 0: an argument */
    struct src *up;                     /* read after it */
    struct src *ctx;                    /* the text the call was in */
    int *arg;                           /* the arguments, as char * */
    int only;                           /* its end is the end of the text */
    int b0, b1, nb;                     /* bk, read ahead of it: after it */
};

int cls[128];
struct mac *tab[128];
struct src *sp;                         /* the top text; 0: the file */
int bk[4], bn;                          /* characters put back */
int raw;                                /* the file's, put back; -1 none */
int lev, ln[4];                         /* include depth, line numbers */
unsigned fn[4];                         /* file names; 0 for the source */
FILE *fl[4];
int owed;                               /* line ends read, not yet written */
int bol;                                /* only blanks since the line began */
int iflev, skip, els[33];               /* skip: the level it began at */
int done[33];                           /* a group of the level was taken */
char *ep;                               /* #if: the expression being read */
int tk, tv;                             /* its token and the token's value */
int hm, dirty;                          /* the heap before the expansions */
int hlim;                               /* and its end */
int *op, on, zones, last;               /* output: word, byte, zones left */
unsigned ow;
char bb[600], ab[1500], fnm[8];
int bi;
int drop;                               /* the argument is not kept: unused */
char pb[3000];                          /* the arguments being expanded */
int pi, deep;

void pname(unsigned w)
{
    ГГ(w);
}

void err(char *s)
{
    rewrite();
    printf("***ОШ.ПРЕП СТР.=%d", ln[lev]);
    if (fn[lev]) { printf(".ФАЙЛ="); pname(fn[lev]); }
    printf(": %s\n", s);
    asm("ПБ76002=,");
}

int alloc(int n)
{
    if (mark() + n > hlim) err("МАЛО ПАМЯТИ");
    return malloc(n);
}

void wzone()
{
    int *d;
    if (--zones < 0) err("ТЕКСТ ВЕЛИК");
    asm("Э07075223=,");
    d = (int *)ODSC;
    *d = *d + 1;
    op = (int *)OBUF;
}

void wword()
{
    *(unsigned *)op = ow;
    op++;
    on = 0;
    if (op == (int *)OEND) wzone();
}

void out(int c)
{
    if (deep) {
        if (pi >= NPRE - 2) err("ДЛИННЫЕ АРГУМЕНТЫ");
        pb[pi++] = c;
        return;
    }
    last = c;
    ow = ow << 8 | c;
    if (++on == 6) wword();
}

void outw(unsigned w)
{
    int i, c;
    for (i = 0; i < 6; i++) {
        c = w >> 40;
        w = w << 8;
        if (c != 0 || i == 5) break;
    }
    out(c);
    while (++i < 6) { out((int)(w >> 40)); w = w << 8; }
}

void outn(int n)
{
    if (n > 9) outn(n / 10);
    out('0' + n % 10);
}

/* #12 NAME: what follows is line 12 */
void marker()
{
    owed = 0;
    if (last != '\n') out('\n');
    out('#');
    outn(ln[lev]);
    if (fn[lev]) { out(' '); outw(fn[lev]); }
    out('\n');
}

void pay()
{
    if (deep) return;
    while (owed) { out('\n'); owed--; }
}

int rawc()
{
    int c;
    if (raw >= 0) { c = raw; raw = -1; return c; }
    if (lev == 0) return getchar();
    c = getc(fl[lev]);
    return c < 0 ? EOT : c;
}

void push(char *p, struct mac *m, struct src *ctx, int *arg)
{
    struct src *s;
    s = (struct src *)alloc(sizeof(struct src));
    s->p = p;
    s->m = m;
    s->up = sp;
    s->ctx = ctx;
    s->arg = arg;
    if (bn > 2) err("СБОЙ СИПРЕП");
    s->b0 = bk[0];
    s->b1 = bk[1];
    s->nb = bn;
    bn = 0;
    s->only = 0;
    dirty = 1;
    sp = s;
}

/* The next character. A text and what surrounds it are kept apart by a
   blank, so that -X with X = -1 is not --1. A line end read from the file
   is counted, and so is one after a backslash, which is dropped. */
int gc()
{
    int c;
    if (bn) return bk[--bn];
    if (sp) {
        c = *sp->p;
        if (c == END) {
            if (sp->only) return EOT;
            bk[0] = sp->b0;
            bk[1] = sp->b1;
            bn = sp->nb;
            sp = sp->up;                /* one blank, however many ends */
            if (bn && bk[bn - 1] == ' ') bn--;
            return ' ';
        }
        sp->p++;
        if (c < PRM) return c;
        push((char *)sp->arg[c - PRM], (struct mac *)0, sp, (int *)0);
        return ' ';
    }
    for (;;) {
        c = rawc();
        if (c == '\n') { ln[lev]++; return c; }
        if (c == EOT) { raw = c; return c; }
        if (c != '\\') return c;
        raw = rawc();
        if (raw != '\n') return c;
        raw = -1;
        ln[lev]++;
        owed++;
    }
}

void unget(int c)
{
    if (bn == 4) err("СБОЙ СИПРЕП");
    bk[bn++] = c;
}

/* The name or number that starts with c, 6 characters of it. A _ before a
   parenthesis is a brace, as in СИ's getId */
unsigned wcont(unsigned w, int k, int c);

unsigned word(int c)
{
    return wcont((unsigned)0, 0, c);
}

/* the same, with k characters of it in w */
unsigned wcont(unsigned w, int k, int c)
{
    int d;
    for (;;) {
        if (c == '_') {
            d = gc();
            unget(d);
            if (d == '(' || d == ')') break;
        }
        if (k < 6) { w = w << 8 | c; k++; }
        c = gc();
        d = cls[c];
        if (d != LET && d != DIG) break;
    }
    unget(c);
    return w;
}

int isword(int c)
{
    int d;
    if (cls[c] != LET) return 0;
    if (c != '_') return 1;
    d = gc();
    unget(d);
    return d != '(' && d != ')';
}

/* after a slash: 1 if a comment was there, which is skipped */
int commt()
{
    int c;
    c = gc();
    if (c != '*') { unget(c); return 0; }
    c = gc();
    for (;;) {
        if (c == '*') {
            c = gc();
            if (c == '/') return 1;
        } else {
            if (c == '\n') owed++;
            if (c == EOT) err("КОММЕНТАРИЙ НЕ ЗАКРЫТ");
            c = gc();
        }
    }
}

/* the first character past blanks and comments; the line end is one */
int skipbl()
{
    int c;
    for (;;) {
        c = gc();
        if (c == '/') {
            if (!commt()) return c;
        } else if (c != ' ') return c;
    }
}

/* the rest of the line, with its end */
void skipln(int c)
{
    int q;
    for (;;) {
        if (c == '\n') return;
        if (c == EOT) { unget(c); return; }
        if (c == '"') {
            do {
                c = gc();
                if (c == '\\') { gc(); c = gc(); }
            } while (c != '"' && c != '\n' && c != EOT);
            if (c != '"') continue;
        } else if (c == '/') commt();
        c = gc();
    }
}

struct mac *find(unsigned w)
{
    struct mac *m;
    for (m = tab[w & 0177]; m && m->nm != w; m = m->nx) ;
    return m;
}

void put(int c)
{
    if (bi >= NBODY - 8) err("ДЛИННОЕ #DЕFINЕ");
    bb[bi++] = c;
}

/* s[0..n) in the heap, ended */
char *keep(char *s, int n)
{
    char *d;
    int k;
    d = (char *)(alloc((n + 6) / 6) * 6);          /* a byte address */
    s[n] = END;
    for (k = 0; k <= n; k++) d[k] = s[k];
    return d;
}

unsigned name()
{
    int c;
    c = skipbl();
    if (!isword(c)) err("НЕТ ИМЕНИ");
    return word(c);
}

void define()
{
    unsigned w, x, par[16];
    struct mac *m;
    int c, k, np, i, use;
    char *b;
    w = name();
    np = -1;
    c = gc();
    if (c == '(') {
        np = 0;
        c = skipbl();
        if (c != ')') {
            unget(c);
            do {
                if (np == NPRM) err("МНОГО ПАРАМЕТРОВ");
                par[np++] = name();
                c = skipbl();
            } while (c == ',');
            if (c != ')') err("НЕТ )");
        }
        c = gc();
    }
    bi = 0;
    use = 0;
    while (c != '\n' && c != EOT) {
        k = cls[c];
        if (k == QUO) {                 /* a literal, as it is */
            i = c;
            do {
                put(c);
                if (c == '\\') put(gc());
                c = gc();
                if (c == '\n' || c == EOT) err("СТРОКА НЕ ЗАКРЫТА");
            } while (c != i);
            put(c);
        } else if (k == DIG) {          /* a number, of any length */
            do {
                put(c);
                c = gc();
                k = cls[c];
            } while (k == DIG || k == LET && c != '_');
            continue;
        } else if (k == LET && isword(c)) {
            x = word(c);
            i = np;
            while (--i >= 0 && par[i] != x) ;
            if (i >= 0) {
                put(PRM + i);
                use = use | 1 << i;
            }
            else for (i = 40; i >= 0; i -= 8) {
                c = x >> i & 0377;
                if (x >> i) put(c);
                else if (i == 0) put(c);
            }
        } else if (c == ' ' || c == '/' && commt()) {
            if (bi && bb[bi - 1] != ' ') put(' ');
        } else put(c);
        c = gc();
    }
    if (c == EOT) unget(c);
    if (bi && bb[bi - 1] == ' ') bi--;
    m = find(w);
    if (m) {                            /* the same again is no error */
        bb[bi] = END;
        b = m->body;
        for (k = 0; bb[k] != END && bb[k] == b[k]; k++) ;
        if (bb[k] != b[k] || m->np != np) err("ДРУГОЕ #DЕFINЕ ТОГО ЖЕ ИМЕНИ");
        return;
    }
    m = (struct mac *)alloc(sizeof(struct mac));
    m->nm = w;
    m->np = np;
    m->use = use;
    m->body = keep(bb, bi);
    k = w & 0177;
    m->nx = tab[k];
    tab[k] = m;
}

void undef()
{
    unsigned w;
    struct mac *m, *q;
    w = name();
    m = find(w);
    if (!m) return;
    q = tab[w & 0177];
    if (q == m) tab[w & 0177] = m->nx;
    else {
        while (q->nx != m) q = q->nx;
        q->nx = m->nx;
    }
}

/* #include "name.h": the archive file with the first 6 characters of the
   name before its point. A missing <name> is passed over: what the usual
   headers declare СИ knows already */
void includ()
{
    int c, q, k;
    unsigned w;
    q = skipbl();
    if (q == '<') q = '>';
    else if (q != '"') err("НЕТ ИМЕНИ ФАЙЛА");
    k = 0;
    w = 0;
    while ((c = gc()) != q && c != '.') {
        if (c == '\n' || c == EOT) err("НЕТ ИМЕНИ ФАЙЛА");
        if (k < 6) { fnm[k++] = c; w = w << 8 | c; }
    }
    fnm[k] = '\0';
    while (c != q && c != '\n' && c != EOT) c = gc();
    if (c == q) c = skipbl();
    skipln(c);
    if (lev == NINC) err("ГЛУБОКИЙ #INСLUDЕ");
    fl[lev + 1] = fopen(fnm, "r");
    if (!fl[lev + 1]) {
        if (q == '"') { ln[lev]--; err("НЕТ ФАЙЛА"); }
        owed++;
        pay();
        return;
    }
    lev++;
    fn[lev] = w;
    ln[lev] = 1;
    marker();
}

/* #if's expression (v7besm cmd/cpp parser.c): its tokens, read from ep.
   Two-character operators are codes past 0377, a number or a name (0) is
   NUM with its value in tv */
enum { NUM = 0400, OROR, ANDAND, EQ, NE, LE, GE, LS, RS };
void addch(int c);
char *prescn(char *a, struct src *cx);

int hexv(int c)
{
    if (c <= 9) return c;
    if (c == 'a') return 10;
    if (c == 'b') return 11;
    if (c == 'c') return 12;
    if (c == 'd') return 13;
    if (c == 'e') return 14;
    if (c == 'f') return 15;
    return -1;
}

void etok()
{
    int c, d, n, k;
    for (;;) {
        c = *ep;
        if (c != ' ' && c != BLUE) break;
        ep++;
    }
    if (c == END) { tk = END; return; }
    ep++;
    tk = NUM;
    tv = 0;
    if (c < 128 && cls[c] == DIG) {
        if (c == 0 && (*ep == 'x')) {
            ep++;
            while ((d = hexv(*ep)) >= 0) { tv = tv * 16 + d; ep++; }
        } else if (c == 0)
            while (*ep <= 7) tv = tv * 8 + *ep++;
        else {
            tv = c;
            while (*ep <= 9) tv = tv * 10 + *ep++;
        }
        return;
    }
    if (c < 128 && cls[c] == LET) {             /* a name no macro replaced */
        while (*ep < 128 && (cls[*ep] == LET || cls[*ep] == DIG)) ep++;
        return;
    }
    if (c == '\'') {                    /* as СИТРАН's litCh, packed as alfa */
        while ((c = *ep++) != '\'') {
            if (c == END) err("ОШИБКА В #IF");
            if (c == '\\') {
                c = *ep++;
                if (c == 'n') c = 0175;
                else if (c <= 7) {
                    n = c;
                    for (k = 1; k < 3 && *ep <= 7; k++) n = n * 8 + *ep++;
                    c = k == 1 && n == 0 ? 0377 : n;
                }
            }
            tv = tv << 8 | c;
        }
        return;
    }
    d = *ep;
    tk = c;
    if (c == '|' && d == '|') tk = OROR;
    else if (c == '&' && d == '&') tk = ANDAND;
    else if (c == '=' && d == '=') tk = EQ;
    else if (c == '!' && d == '=') tk = NE;
    else if (c == '<' && d == '=') tk = LE;
    else if (c == '>' && d == '=') tk = GE;
    else if (c == '<' && d == '<') tk = LS;
    else if (c == '>' && d == '>') tk = RS;
    if (tk != c) ep++;
}

int prec(int t)
{
    switch (t) {
    case '?': case ':': return 3;
    case OROR: return 4;
    case ANDAND: return 5;
    case '|': return 6;
    case '^': return 7;
    case '&': return 8;
    case EQ: case NE: return 9;
    case '<': case '>': case LE: case GE: return 10;
    case LS: case RS: return 11;
    case '+': case '-': return 12;
    case '*': case '/': case '%': return 13;
    }
    return 0;
}

int apply(int op, int a, int b)
{
    switch (op) {
    case '*': return a * b;
    case '/': case '%':
        if (b == 0) err("ДЕЛЕНИЕ НА 0 В #IF");
        return op == '/' ? a / b : a % b;
    case '+': return a + b;
    case '-': return a - b;
    case LS: return a << b;
    case RS: return a >> b;
    case '<': return a < b;
    case '>': return a > b;
    case LE: return a <= b;
    case GE: return a >= b;
    case EQ: return a == b;
    case NE: return a != b;
    case '&': return a & b;
    case '^': return a ^ b;
    case '|': return a | b;
    case ANDAND: return a && b;
    case OROR: return a || b;
    }
    err("ОШИБКА В #IF");
    return 0;
}

int ebin(int min);

int eterm()
{
    int v;
    if (tk == '-') { etok(); return -eterm(); }
    if (tk == '+') { etok(); return eterm(); }
    if (tk == '!') { etok(); return !eterm(); }
    if (tk == '~') { etok(); return ~eterm(); }
    if (tk == '(') {
        etok();
        v = ebin(1);
        if (tk != ')') err("НЕТ ) В #IF");
        etok();
        return v;
    }
    if (tk != NUM) err("ОШИБКА В #IF");
    v = tv;
    etok();
    return v;
}

int ebin(int min)
{
    int v, op, p, m, r;
    v = eterm();
    for (;;) {
        op = tk;
        p = prec(op);
        if (p == 0 || p < min || op == ':') break;
        etok();
        if (op == '?') {
            m = ebin(1);
            if (tk != ':') err("НЕТ : В #IF");
            etok();
            r = ebin(p);
            v = v ? m : r;
        } else {
            r = ebin(p + 1);
            v = apply(op, v, r);
        }
    }
    return v;
}

/* the rest of the #if or #elif line: 1 if its expression is not 0. defined
   NAME and defined(NAME) are 1 or 0 before macros are replaced (a name is
   6 characters: `define`) */
int ifexp()
{
    int c, p, h, v;
    unsigned w;
    bi = 0;
    for (;;) {
        c = gc();
        if (c == '\n' || c == EOT) { unget(c); break; }
        if (cls[c] == LET && isword(c)) {
            w = word(c);
            if (w == 'define') {
                c = skipbl();
                p = c == '(';
                if (!p) unget(c);
                w = name();
                addch(find(w) ? 1 : 0);
                if (p && skipbl() != ')') err("НЕТ ) В #IF");
            } else
                for (c = 40; c >= 0; c -= 8) if (w >> c) addch((int)(w >> c & 0377));
            addch(' ');
            continue;
        }
        if (cls[c] == DIG) {
            do {
                addch(c);
                c = gc();
                p = cls[c];
            } while (p == DIG || p == LET && c != '_');
            unget(c);
            continue;
        }
        if (c == '\'') {
            p = c;
            do {
                addch(c);
                if (c == '\\') addch(gc());
                c = gc();
                if (c == '\n' || c == EOT) err("СТРОКА НЕ ЗАКРЫТА");
            } while (c != p);
        } else if (c == '/' && commt()) c = ' ';
        addch(c);
    }
    h = mark();
    p = bol;                            /* the expansion's scan clears it */
    ep = prescn(keep(ab, bi), (struct src *)0);
    bol = p;
    etok();
    v = ebin(1);
    if (tk != END) err("ОШИБКА В #IF");
    release(h);
    return v != 0;
}

/* after the # that starts a line */
void direct()
{
    unsigned w;
    int c, was;
    c = skipbl();
    was = skip;
    if (c == '\n' || c == EOT) { if (c == EOT) unget(c); w = 0; }
    else if (!isword(c)) {
        if (!skip) err("НЕТ ТАКОЙ ДИРЕКТИВЫ");
        skipln(c);
        return;
    } else {
        w = word(c);
        if (w == 'ifdef' || w == 'ifndef' || w == 'if') {
            if (iflev == NIF) err("МНОГО #IF");
            iflev++;
            els[iflev] = 0;
            done[iflev] = 0;
            if (!skip) {
                if (w == 'if') c = ifexp();
                else c = (find(name()) != 0) == (w == 'ifdef');
                if (c) done[iflev] = 1;
                else skip = iflev;
            }
        } else if (w == 'else' || w == 'endif' || w == 'elif') {
            if (!iflev) err("НЕТ #IFDЕF");
            if (w == 'endif') {
                if (skip == iflev) skip = 0;
                iflev--;
            } else if (w == 'elif') {
                if (els[iflev]) err("#ЕLIF ПОСЛЕ #ЕLSЕ");
                if (!skip) skip = iflev;
                else if (skip == iflev && !done[iflev] && ifexp()) {
                    skip = 0;
                    done[iflev] = 1;
                }
            } else {
                if (els[iflev]) err("ВТОРОЙ #ЕLSЕ");
                els[iflev] = 1;
                if (!skip) skip = iflev;
                else if (skip == iflev && !done[iflev]) skip = 0;
            }
        } else if (!skip) {
            if (w == 'define') { define(); owed++; pay(); return; }
            if (w == 'includ') { includ(); return; }
            if (w == 'undef') undef();
            else err("НЕТ ТАКОЙ ДИРЕКТИВЫ");
        }
        skipln(gc());
    }
    if (was) { if (!skip) marker(); }
    else { owed++; pay(); }
}

/* A macro inside its own expansion is not one: the texts that the name was
   found in, s and out */
int paint(struct mac *m, struct src *s)
{
    while (s) {
        if (s->m == m) return 1;
        s = s->ctx;
    }
    return 0;
}

void addch(int c)
{
    if (drop) return;
    if (bi >= NARGS - 8) err("ДЛИННЫЕ АРГУМЕНТЫ");
    ab[bi++] = c;
}

void scan();

/* the argument a, in the text cx, with its macros replaced */
char *prescn(char *a, struct src *cx)
{
    struct src *s;
    int b, n, h;
    char *t;
    s = sp;
    h = mark();
    push(a, (struct mac *)0, cx, (int *)0);
    sp->only = 1;
    b = pi;
    deep++;
    scan();
    deep--;
    bk[0] = sp->b0;
    bk[1] = sp->b1;
    bn = sp->nb;
    sp = s;
    release(h);                         /* the result is in pb */
    n = pi - b;
    t = (char *)(alloc((n + 6) / 6) * 6);
    pb[pi] = END;
    for (pi = 0; pi <= n; pi++) t[pi] = pb[b + pi];
    pi = b;
    return t;
}

/* m, found in the text cx: its body becomes the text to read */
void expand(struct mac *m, struct src *cx)
{
    int c, d, n, was, *arg, at[17];
    unsigned w;
    char *t;
    struct mac *q;
    struct src *s;
    arg = (int *)0;
    if (m->np >= 0) {
        was = owed;
        for (;;) {
            c = skipbl();
            if (c != '\n') break;
            owed++;
        }
        if (c != '(') {                 /* only a name */
            outw(m->nm);
            if (owed > was && !deep) { bol = !sp; pay(); }
            else out(' ');
            unget(c);
            return;
        }
        d = 0;
        n = 0;
        bi = 0;
        at[0] = 0;
        drop = m->np > 0 && !(m->use & 1);
        for (;;) {
            s = sp;
            c = gc();
            if (c == EOT) err("НЕТ ) В ВЫЗОВЕ");
            if (c == '\n') { owed++; c = ' '; }
            if (cls[c] == LET && isword(c)) {
                w = word(c);
                q = find(w);
                if (q && paint(q, s)) addch(BLUE);
                for (c = 40; c >= 0; c -= 8) if (w >> c) addch((int)(w >> c & 0377));
                continue;
            }
            if (cls[c] == DIG) {
                do {
                    addch(c);
                    c = gc();
                    was = cls[c];
                } while (was == DIG || was == LET && c != '_');
                unget(c);
                continue;
            }
            if (c == BLUE) {
                addch(c);
                w = word(gc());
                for (c = 40; c >= 0; c -= 8) if (w >> c) addch((int)(w >> c & 0377));
                continue;
            }
            if (c == '"' || c == '\'') {
                was = c;
                do {
                    addch(c);
                    if (c == '\\') addch(gc());
                    c = gc();
                    if (c == '\n' || c == EOT) err("СТРОКА НЕ ЗАКРЫТА");
                } while (c != was);
            } else if (c == '/') {
                if (commt()) c = ' ';
            } else if (c == '(') d++;
            else if (c == ')') {
                if (d == 0) break;
                d--;
            } else if (c == ',' && d == 0) {
                addch(END);
                if (++n > NPRM) err("МНОГО АРГУМЕНТОВ");
                drop = n < m->np && !(m->use >> n & 1);
                at[n] = bi;
                continue;
            }
            addch(c);
        }
        drop = 0;
        n++;
        if (m->np == 0 && n == 1) {     /* f(): one argument of blanks */
            for (c = 0; c < bi && ab[c] == ' '; c++) ;
            if (c == bi) n = 0;
        }
        if (n != m->np) err("ЧИСЛО АРГУМЕНТОВ");
        if (n) {
            t = keep(ab, bi);
            arg = (int *)alloc(n);
            for (c = 0; c < n; c++)     /* an argument the body leaves out */
                arg[c] = m->use >> c & 1 ? (int)prescn(t + at[c], cx) : 0;   /* is not expanded */
        }
    }
    push(m->body, m, cx, arg);
    pay();
    out(' ');
}

/* the name w, found in the text cx */
void name1(unsigned w, struct src *cx)
{
    struct mac *m;
    m = find(w);
    if (!m) outw(w);
    else if (!paint(m, cx)) expand(m, cx);
    else { if (deep) out(BLUE); outw(w); }
}

/* Copies the source while there is nothing in it but plain characters and
   names that are no macros: what scan does below, without a call for each
   character. Leaves the first other character to scan */
void quick()
{
    int c, d, k, b;
    unsigned w, u;
    b = bol;
    c = getchar();
    for (;;) {
        d = cls[c];
        if (d == ORD) {
            if (c != ' ') {
                b = 0;
                if (c == '\\') break;
            }
            ow = ow << 8 | c;
            if (++on == 6) wword();
            c = getchar();
        } else if (d == LET) {
            if (c == '_') break;
            b = 0;
            w = 0;
            k = 0;
            do {
                if (k < 6) { w = w << 8 | c; k++; }
                c = getchar();
                d = cls[c];
            } while ((d == LET || d == DIG) && c != '_');
            if (c == '_' || tab[w & 0177] && find(w)) {
                last = 0;
                bol = 0;
                unget(c);
                if (c == '_') {
                    c = gc();
                    w = wcont(w, k, c);
                }
                name1(w, (struct src *)0);
                return;
            }
            u = w << (6 - k) * 8;
            do {
                ow = ow << 8 | u >> 40;
                u = u << 8;
                if (++on == 6) wword();
            } while (--k);
        } else if (d == DIG) {
            b = 0;
            do {
                ow = ow << 8 | c;
                if (++on == 6) wword();
                c = getchar();
                d = cls[c];
            } while (d == DIG || d == LET && c != '_');
        } else if (d == NL) {
            ln[0]++;
            ow = ow << 8 | c;
            if (++on == 6) wword();
            if (owed) { last = c; bol = 1; pay(); return; }
            b = 1;
            c = getchar();
            if (c == '#') { last = '\n'; bol = 1; unget(c); return; }
        } else break;
    }
    last = 0;
    bol = b;
    if (c == '\\' || c == EOT) raw = c;        /* gc looks at these */
    else unget(c);
}

/* the text up to its end; in an argument (deep) there are no directives */
void scan()
{
    int c, d, k;
    struct src *cx;
    for (;;) {
        if (!sp) {
            if (dirty) { release(hm); dirty = 0; }
            if (skip) {
                c = skipbl();
                if (c == '#') { direct(); hm = mark(); continue; }
                if (c != EOT) { skipln(c); continue; }
            } else {
                if (!bn && !lev && raw < 0) quick();
                if (sp) continue;
                c = gc();
            }
        } else c = gc();
        d = cls[c];
        if (d == ORD) {
            if (c != ' ') bol = 0;
            out(c);
        } else if (d == LET) {
            bol = 0;
            cx = sp;
            if (!isword(c)) { out(c); out(gc()); continue; }
            name1(word(c), cx);
        } else if (d == BLU) {
            if (deep) out(c);
            outw(word(gc()));
        } else if (d == NL) {
            owed++;
            pay();
            bol = 1;
        } else if (d == DIG) {          /* a number: its letters are not names */
            bol = 0;
            do {
                out(c);
                c = gc();
                d = cls[c];
            } while (d == DIG || d == LET && c != '_');
            unget(c);
        } else if (d == QUO) {
            bol = 0;
            k = c;
            do {
                out(c);
                if (c == '\\') out(gc());
                c = gc();
                if (c == '\n' || c == EOT) err("СТРОКА НЕ ЗАКРЫТА");
            } while (c != k);
            out(c);
        } else if (d == SLA) {
            c = gc();
            unget(c);
            if (c != '*') { bol = 0; out('/'); continue; }
            c = gc();
            c = gc();
            unget(c);
            if (c == '=') {             /* an option for the compiler */
                out('/');
                out('*');
                do {
                    c = gc();
                    if (c == EOT) err("КОММЕНТАРИЙ НЕ ЗАКРЫТ");
                    out(c);
                    if (c == '*') { c = gc(); unget(c); if (c == '/') break; }
                } while (1);
                out(gc());
            } else {
                unget('*');
                commt();
                out(' ');
                pay();
            }
        } else if (d == DIR) {
            if (bol && !sp) { direct(); hm = mark(); }
            else out(c);
        } else {                        /* the end of a file */
            if (deep || lev == 0) break;
            fclose(fl[lev]);
            lev--;
            raw = -1;
            bn = 0;
            marker();
            bol = 1;
        }
    }
}

void main()
{
    int k;
    for (k = 0; k < 128; k++) {
        cls[k] = ORD;
        tab[k] = (struct mac *)0;
    }
    for (k = 040; k <= 077; k++) cls[k] = LET;          /* GOST letters */
    for (k = 0100; k <= 0114; k++) cls[k] = LET;
    for (k = '0'; k <= '9'; k++) cls[k] = DIG;
    cls['_'] = LET;
    cls['"'] = QUO;
    cls['\''] = QUO;
    cls['/'] = SLA;
    cls['\n'] = NL;
    cls['#'] = DIR;
    cls[EOT] = FIN;
    cls[BLUE] = BLU;
    op = (int *)OBUF;
    zones = *(int *)OLIM;
    raw = -1;
    last = '\n';
    ln[0] = 1;
    bol = 1;
    marker();
    hm = mark();
    hlim = hm + HEAP;
    scan();
    if (iflev) err("НЕТ #ЕNDIF");
    pay();
    if (last != '\n') out('\n');
    out(EOT);
    while (on) out(0);
    while (op != (int *)OBUF) {
        *op++ = 0;
        if (op == (int *)OEND) wzone();
    }
}
