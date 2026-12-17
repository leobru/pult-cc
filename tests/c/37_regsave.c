/* a function that pins М5..М7 saves the caller's values on entry (ZiS,
   bits 16..30 of its frame's link words) and restores them on return
   (ВЫХiS), as ccom's entry saves its pin registers: the caller's pins
   survive calls without reloads */
struct s { int a; struct s *nx; };
struct s x, y, z, w;
int g(int v) {                                 /* pins М5, М6: one argument */
  _( register struct s *q = &y; register struct s *r = &z;
     return q->a * 10 + r->a + v; _)
}
int h(int u, int v) {                          /* two arguments: ZiU */
  _( register struct s *q = &w; return q->a + u + v; _)
}
int deep(struct s *n, int d) {                 /* recursion, a pin at each depth */
  _( register struct s *p = n;
     if (d == 0) return p->a;
     return p->a + deep(p->nx, d - 1) * 10; _)
}
int (*fp)(int);
int main() {
  int t;
  x.a = 1; y.a = 2; z.a = 3; w.a = 4;
  x.nx = &y; y.nx = &z; z.nx = &w;
  _(
    register struct s *p = &x;
    register struct s *pp = &w;
    t = g(5);
    printi(p->a); printi(pp->a); putchar(' '); printi(t); putchar(' ');
    t = h(1, 2); printi(p->a); printi(pp->a); putchar(' '); printi(t); putchar(' ');
    fp = g; t = fp(0); printi(p->a); printi(t); putchar(' ');
    printi(deep(p, 3)); printi(p->a); putchar(' ');
    _( int nest(int k) { _( register struct s *q = &z; return q->a + k; _) }
       t = nest(10); printi(p->a); printi(pp->a); putchar(' '); printi(t); _)
  _)
  putchar('\n');
  return 0;
}
