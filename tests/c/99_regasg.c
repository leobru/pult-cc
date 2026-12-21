/* a nested function may read an outer register pointer, not assign it */
int a[4];
int ok(register int *p) {
  int *q;
  int g(void) { q = p; return *p + p[1] + *q; }
  p++;
  return g();
}
int f(register int *p, int *q) {
  int g1(void) { p = q; return 0; }
  int g2(void) { p++; return *--p; }
  int g3(void) { int k; return k = (p = a) != q; }
  int g4(void) { p += 2; q = p; *p = 1; return 0; }
  return g1() + g2() + g3() + g4();
}
int h(int *q) {
  {
    register int *r = q;
    int g(void) { int d(void) { r = 0; return 1; } return d(); }
    return g();
  }
}
int main() { return ok(a); }
