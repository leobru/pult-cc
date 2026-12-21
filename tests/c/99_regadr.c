/* & of a register pointer is refused, also of an outer function's; & of what
   it points to, and of an ordinary pointer, is not */
struct s { int a, b; };
int f(register int *p, int *q) {
  int g(void) { int **r = &p; return **r; }
  int **r = &p;
  r = &q;
  q = &*p; q = &p[1]; q = &p[*q];
  return g() + **r;
}
int h(struct s *q) {
  {
    register struct s *p = q;
    struct s **r = &p;
    int *k = &p->b;
    q = &p[1];
    return *k + (*r)->a;
  }
}
int main() { return 0; }
