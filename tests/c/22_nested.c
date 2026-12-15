/* nested functions, as in Pascal-autocode */
int g;
int top(int x) { return x * 10; }
int form1(int n) {
  int acc;
  void add(int k) { acc = acc + k; }      /* same name as in form2 */
  acc = 0;
  add(n); add(1);
  return acc;
}
int form2(int n) {
  int acc, i;
  void add(int k) { acc = acc + 2 * k; }
  int fact(int k) { if (k <= 1) return 1; return k * fact(k - 1); }
  int deep(int k) {
    int d;
    int inner(int m) { return m + d + n + top(1); }   /* level 4 */
    d = 100;
    add(k);                                /* sibling at level 3 */
    return inner(k) + top(2) + d;          /* displays survive the calls */
  }
  acc = 0;
  for (i = 0; i < 3; i++) add(i);
  i = deep(n);                           /* changes acc */
  return acc * 1000 + fact(5) + i;
}
int main() {
  printi(form1(5)); putchar(' ');
  printi(form2(7)); putchar(' ');
  g = 1;
  printi(form1(g) + form2(1)); putchar('\n');
}
