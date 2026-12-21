/* struct, union and enum tags have a name space of their own */
struct x { int a; struct x *nxt; };
int x = 5;
enum col { RED = 3, BLUE };
enum col col = BLUE;
union u { int i; struct x s; } u;
typedef struct s { int v, w; } s;
typedef struct fwd fwd;
typedef struct fwd *fwd2;
struct fwd { fwd *p; int n; };
struct q { int col; enum col c; struct x x; };
int s2(struct s *s) { return s->v * 10 + s->w; }
int size(void) { return sizeof(struct x); }
int block(void) {
  struct x { int p, q, r; } x;
  int n;
  n = sizeof(struct x);
  {
    struct x { char c[36]; };
    union col { int z[5]; } col;
    struct late *p;
    struct late { int l; } late;
    late.l = 7; p = &late;
    n = n * 100 + sizeof(struct x) * 10 + sizeof col + p->l;
  }
  x.r = 9;
  return n * 10 + (sizeof(struct x) == 3) + x.r - 9;
}
int main() {
  struct x x1, x2;
  struct q q;
  s s1;
  fwd f, g;
  fwd2 h;
  int fwd;
  enum col c;
  x1.a = x; x1.nxt = &x2; x2.a = x + 1; x2.nxt = &x1;
  printi(x1.nxt->a); printi(x1.nxt->nxt->a); putchar(' ');
  printi(col); c = RED; printi(c); putchar(' ');
  u.s.a = 8; printi(u.i); putchar(' ');
  s1.v = 4; s1.w = 2; printi(s2(&s1)); putchar(' ');
  fwd = 6; g.n = fwd; f.p = &g; h = &f; printi(h->p->n); putchar(' ');
  q.col = 1; q.c = BLUE; q.x.a = 2; q.x.nxt = &q.x;
  printi(q.col); printi(q.c); printi(q.x.nxt->a); printi(sizeof(struct q)); putchar(' ');
  printi(size()); putchar(' '); printi(block()); putchar(' ');
  printi(((struct x *)q.x.nxt)->a); printi(sizeof(enum col));
  { typedef struct x x; x y; y.a = 1; printi(y.a); }
  putchar('\n');
  return 0;
}
