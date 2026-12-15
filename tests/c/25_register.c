struct rec { int a, b, c; };
struct outer { struct rec in; int tag; };
struct rec r1, r2; struct outer nest; int probe;
void clobber() { _( register struct rec *c = &r2; c->a = c->a + 1; c->b = c->b + 1; _) }
int sum3(struct rec *q) { return q->a + q->b + q->c; }
/* a pin in a callee must not disturb a deeper caller's display */
int deep(int x) {
  int outer(int y) {
    int inner(int z) { clobber(); return x + y + z; }
    int t; t = y * 10; clobber(); return inner(t) + t;
  }
  return outer(x + 1);
}
int main() { int register;
  r1.a = 1; r1.b = 2; r1.c = 3; r2.a = 10; r2.b = 20; r2.c = 30;
  nest.in.a = 100; nest.tag = 7;
  _( register struct rec *p = &r1;
    p->a = p->b + p->c; printi(p->a); putchar(' '); _)
  _( register struct rec *p = &r1;
    _( register struct rec *q = &nest.in;
      q->a = q->a + p->b; printi(q->a); putchar(' '); _)
    printi(p->b); putchar(' '); _)
  _( register struct rec *p = &r1;
    probe = p->b; clobber(); clobber();
    printi(p->b + probe); putchar(' '); printi(r2.a); putchar(' '); _)
  _( register struct rec *p = &r1; printi(sum3(p)); putchar(' ');
    p->a += 5; ++p->b; p->c--; printi(p->a * 100 + p->b * 10 + p->c); putchar(' ');
    clobber(); p->a += 100; printi(p->a); putchar(' '); _)
  _( register struct rec *p = &r1; register struct rec *q = &r2;
    r1.a = 3; r2.a = 4; printi(p->a); printi(q->a); printi(p->a * q->a);
    _( register struct rec *s = &nest.in; register struct rec *t = &r1;
      s->b = p->a + q->a; t->c = s->b; _)
    putchar(' '); printi(p->a + q->a + nest.in.b + r1.c); putchar(' '); _)
  _( register int k = 4; printi(k); putchar(' '); _)
  printi(deep(1)); putchar(' ');
  register = 42; printi(register); putchar('\n');
}
