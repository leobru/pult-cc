/* the runtime built-ins */
struct n { int v; struct n *nxt; };
void f(int k) { if (k == 3) exit(); printi(k); }
int main() {
  struct n *p, *q, *r;
  int m, w;
  putstr("АБ"); putstr("В"); putchar(' ');
  ГГ('XY'); ГГ(mapia(0123)); putchar(' ');
  printi(mapai(mapia(012345))); putchar(' ');
  printi(МАРГА('A')); putchar(' ');
  w = tnl(); printi(w != tnl()); putchar(' ');
  m = mark();
  p = (struct n *)malloc(sizeof(struct n));
  q = (struct n *)malloc(2);
  printi(q - p); putchar(' ');
  p->v = 5; p->nxt = q; q->v = 6;
  printi(p->nxt->v + p->v); putchar(' ');
  release(m);
  r = (struct n *)malloc(1);
  printi(r == p); putchar(' ');
  printi(sizeof(int)); putchar(' ');           /* lookup after sizeof(type) */
  f(1); f(2); f(3); f(4);
}
