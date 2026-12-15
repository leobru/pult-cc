/* float and double: one real type; the ALU mode follows the operations */
double a[3];
float half(float x) { return x / 2; }
int iround(double x) { return x < 0 ? x - 0.5 : x + 0.5; }
double sum(int n) {
  double s; int i;
  s = 0;
  for (i = 1; i <= n; i++) s += 1.0 / i;
  return s;
}
int main() {
  float x, y; double z; int i, k;
  x = 2.5; y = 4;
  printr(x * y, 3); putchar(' ');
  printr(x + 1, 2); putchar(' ');
  z = 1e3; printr(z / 8, 4); putchar(' ');
  z = 2.5e-2; printr(z * 40, 1); putchar('\n');
  i = 7 / 2; k = -7.9; printi(i); putchar(' '); printi(k); putchar(' ');
  printi((int)(x * 3)); putchar(' '); printi(iround(-2.6)); putchar(' ');
  printi(iround(2.6)); putchar('\n');
  printi(x < y); printi(x > y); printi(x == 2.5); printi(x != 2.5);
  printi(y >= 4); printi(-x < 0); putchar(' ');
  z = 0.5 - 0.5; if (z) putchar('T'); else putchar('F');
  z = 0.25; if (z) putchar('T'); else putchar('F');
  putchar(' ');
  printr(half(5), 2); putchar(' '); printr(half(x), 3); putchar(' ');
  for (i = 0; i < 3; i++) a[i] = i * 1.5;
  printr(a[0] + a[1] + a[2], 2); putchar('\n');
  x = 0; while (x < 1) x += 0.25; printr(x, 2); putchar(' ');
  x = 1.5; x++; ++x; printr(x, 2); putchar(' ');
  z = i > 1 ? 1.5 : 2; printr(z, 2); putchar(' ');
  printr(sum(4), 5); putchar(' ');
  printr(3.0 * 2 + 1, 1); putchar('\n');
  z = x - x; if (z) putchar('T'); else putchar('F');
  z = y * 0; if (!z) putchar('F'); else putchar('T');
  z = -x + x; printi(z == 0); putchar(' ');
  z = 1;
  for (i = 0; i < 10; i++) { z = z * 1.5; if (z > 2) break; k = i * 3 + 1; }
  printi(i); printi(k); putchar(' ');
  k = 0; for (i = 0; i < 6; i++) { z = i * 0.5; if (z < 1.5) continue; k = k * 10 + i; }
  printi(k); putchar(' ');
  z = 2; again: z = z * z; i = 5; if (z < 100) goto again; printi(i * 7 + (int)z); putchar('\n');
}
