/* register pointers are kept from M(level+1) up, three at most; a callee
   that pins k of them saves the caller's in frame words 3..2+k, one ВМ each
   (ZiSk), and gives them back by ИК/ПА (ВЫХiSk). Every level pins three:
   level 2 М3..М5, level 3 М4..М6, level 4 М5..М7. A nested function's
   display register is its parent's first pin, and a file-level function
   called from level 4 pins registers its callers hold */
struct s { int a; struct s *nx; };
struct s x, y, z, w;
int all3(register struct s *p, register struct s *q, register struct s *r)
{                                       /* level 2: М3, М4, М5; ZiU3 */
  return p->a * 100 + q->a * 10 + r->a;
}
int top(register struct s *p, int k)    /* level 2: p in М3 */
{
  int t;
  int mid(register struct s *q)         /* level 3: frame М3, q in М4 */
  {
    int t;
    int low(register struct s *r)       /* level 4: frame М4, r in М5 */
    {
      int t;
      _( register struct s *u = &x; register struct s *v = &y;  /* М6, М7 */
         t = all3(&w, &z, &y);
         printi(t); putchar(' ');
         printi(r->a); printi(u->a); printi(v->a); putchar(' ');
         return r->a; _)
    }
    _( register struct s *m = &z; register struct s *n = &w;    /* М5, М6 */
       t = low(q->nx);
       printi(t); printi(q->a); printi(m->a); printi(n->a); putchar(' ');
       t = all3(n, m, q);
       printi(t); printi(q->a); printi(m->a); printi(n->a); putchar(' ');
       return q->a; _)
  }
  _( register struct s *b = &y; register struct s *c = &z;      /* М4, М5 */
     t = mid(p);
     printi(t); printi(p->a); printi(b->a); printi(c->a); putchar(' ');
     t = all3(c, b, p);
     printi(t); printi(p->a); printi(b->a); printi(c->a);
     return k + p->a; _)
}
int main()
{
  x.a = 1; y.a = 2; z.a = 3; w.a = 4;
  x.nx = &y; y.nx = &z; z.nx = &w; w.nx = &x;
  printi(top(&x, 10)); putchar('\n');
  return 0;
}
