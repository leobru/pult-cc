/* parenthesized declarators that are not pointers to functions */
int (twice)(int x);
int (*p);
int a[3];
int main() {
  int v;
  v = 4;
  p = &v;
  a[2] = twice(*p);
  printi(a[2]);
  putchar('\n');
  return 0;
}
int twice(int x) { return x * 2; }
