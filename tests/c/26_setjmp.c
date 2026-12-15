/* setjmp/longjmp, as pas2c's: across frames, from a nested function
   (whose display registers must come back), with value 0 (gives 1), and
   with a register pointer pinned in the setjmp function */
struct rec { int a, b; };
int jb[9], n;
struct rec r;
void inner(int v) { putchar('I'); longjmp(jb, v); putchar('X'); }
void middle(int v) { putchar('M'); inner(v); putchar('X'); }
int outer(int k) {
  int depth;
  int nest(int j) {
    int deep(int i) { if (i == 0) longjmp(jb, k * 10 + depth); return deep(i - 1); }
    return deep(j);
  }
  depth = 0;
  if (setjmp(jb) == 0) { depth = 7; nest(3); putchar('X'); }
  return depth * 100 + k;
}
int main() {
  int local;
  local = 1;
  n = setjmp(jb);
  printi(n); putchar(' ');
  if (n == 0) { local = 2; middle(5); }
  printi(local); putchar(' ');
  n = setjmp(jb);
  if (n == 0) middle(0);
  printi(n); putchar(' ');
  printi(outer(4)); putchar(' ');
  _( register struct rec *p = &r;
    p->a = 1;
    n = setjmp(jb);
    p->b = n;
    if (n == 0) inner(9);
    printi(p->a + p->b); _)
  putchar('\n');
}
