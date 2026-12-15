/* comparisons and logical operators used as values (0 or 1) */
int v[8];
int lt(int a, int b) { return a < b; }
int both(int a, int b) { return a && b; }
int main() {
  int a, b, i, n;
  char c;
  a = 3; b = 5; c = 'X';
  v[0] = a < b; v[1] = a <= b; v[2] = a > b; v[3] = a >= b;
  v[4] = a == b; v[5] = a != b; v[6] = !a; v[7] = !(a - 3);
  for (i = 0; i < 8; i++) printi(v[i]);
  putchar(' ');
  printi(a && b); printi(a && !b); printi(a || b); printi(!a || !b);
  printi(!(a && b)); printi(!(a < 2 || b > 9));
  putchar(' ');
  printi(lt(a, b)); printi(lt(b, a)); printi(both(a, 0)); printi(both(2, b));
  putchar(' ');
  printi(c == 'X'); printi(c != 'X'); printi(!c);
  n = (a < b) + (b < a) * 2 + (a == 3) * 4;
  putchar(' '); printi(n); putchar('\n');
}
