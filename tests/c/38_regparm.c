/* register formals, as ccom's: a pointer to a struct declared register
   among the parameters is loaded into M(level+1).. after the prologue */
struct s { int a; int b; struct s *nx; };
struct s x, y, z;
int one(register struct s *p) { return p->a * 10 + (*p).b; }
int two(int k, register struct s *p, register struct s *q) {
  int t;
  t = p->a + q->a * k;
  p = p->nx;                                   /* sets the register too */
  return t * 100 + p->a + one(q) - q->b;
}
int walk(register struct s *p, int n) {        /* recursion: each depth its own */
  if (n == 0) return p->a;
  return p->a + walk(p->nx, n - 1) * 10;
}
int keep(register struct s *p) {               /* a nested function's pins */
  int in(register struct s *q) { return q->a + q->b; }
  return in(p->nx) * 100 + in(p) + p->a * 10000;
}
int main() {
  x.a = 1; x.b = 2; y.a = 3; y.b = 4; z.a = 5; z.b = 6;
  x.nx = &y; y.nx = &z; z.nx = &x;
  _( register struct s *r = &z;
     printi(one(&x)); putchar(' ');
     printi(two(2, &x, &y)); putchar(' ');
     printi(walk(&x, 3)); putchar(' ');
     printi(keep(&y)); putchar(' ');
     printi(r->a); _)
  putchar('\n');
  return 0;
}
