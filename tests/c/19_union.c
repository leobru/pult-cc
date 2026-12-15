/* unions, tag-less and anonymous structs and unions */
struct id {
  int nm, lev;
  struct id *nxt;
  int cl;
  union {
    struct { int sz; int k; int lo, hi; };
    struct { struct id *vty; int off; int trace; };
  };
};
union w { int i; char c[6]; struct id *p; };
struct { int a, b; } pair;
int main() {
  struct id x, y;
  union w u, v;
  int *q;
  printi(sizeof(struct id)); printi(sizeof(union w)); putchar(' ');
  x.sz = 5; x.hi = 9;
  printi(x.sz); printi(x.vty == (struct id *)5); printi(x.hi); putchar(' ');
  q = &x.cl;
  printi(&x.off - q); printi(&x.hi - q); putchar(' ');
  x.vty = &y; y.cl = 7;
  printi(x.vty->cl); putchar(' ');
  u.i = 'ABCDEF';
  printi(u.c[0]); printi(u.c[5]); putchar(' ');
  v = u;
  printi(v.i == 'ABCDEF'); putchar(' ');
  pair.a = 1; pair.b = 2;
  printi(pair.a + pair.b); putchar('\n');
}
