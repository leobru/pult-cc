/* float and double: one real type; the ALU mode follows the operations */
/* ftoa(x, p): x as АДСИС's REAL printed it, which printf's %e and %f
   call: a sign place, a digit, the point, p digits (one at least), Е and
   a signed two-digit exponent */
char fbuf[24];
char *ftoa(float x, int p)
{
    int e, i, k;
    float m, r;
    char *s;
    s = fbuf;
    if (p < 2) *s++ = ' ';                     /* АДСИС's field for one digit */
    if (x < 0.0) { *s++ = '-'; x = -x; } else *s++ = ' ';
    if (p < 1) p = 1;
    e = 0;
    if (x != 0.0) {
        while (x >= 10.0) { x = x / 10.0; e++; }
        while (x < 1.0) { x = x * 10.0; e--; }
    }
    r = 0.5;
    for (i = 0; i < p; i++) r = r / 10.0;
    x = x + r;
    if (x >= 10.0) { x = x / 10.0; e++; }
    k = x;
    *s++ = '0' + k;
    *s++ = '.';
    for (i = 0; i < p; i++) {
        x = (x - k) * 10.0;
        k = x;
        *s++ = '0' + k;
    }
    *s++ = 'Е';
    if (e < 0) { *s++ = '-'; e = -e; } else *s++ = '+';
    *s++ = '0' + e / 10;
    *s++ = '0' + e % 10;
    *s = '\0';
    return fbuf;
}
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
  printf("%1.3e", x * y); putchar(' ');
  printf("%1.2e", x + 1); putchar(' ');
  z = 1e3; printf("%1.4e", z / 8); putchar(' ');
  z = 2.5e-2; printf("%1.1e", z * 40); putchar('\n');
  i = 7 / 2; k = -7.9; printi(i); putchar(' '); printi(k); putchar(' ');
  printi((int)(x * 3)); putchar(' '); printi(iround(-2.6)); putchar(' ');
  printi(iround(2.6)); putchar('\n');
  printi(x < y); printi(x > y); printi(x == 2.5); printi(x != 2.5);
  printi(y >= 4); printi(-x < 0); putchar(' ');
  z = 0.5 - 0.5; if (z) putchar('T'); else putchar('F');
  z = 0.25; if (z) putchar('T'); else putchar('F');
  putchar(' ');
  printf("%1.2e", half(5)); putchar(' '); printf("%1.3e", half(x)); putchar(' ');
  for (i = 0; i < 3; i++) a[i] = i * 1.5;
  printf("%1.2e", a[0] + a[1] + a[2]); putchar('\n');
  x = 0; while (x < 1) x += 0.25; printf("%1.2e", x); putchar(' ');
  x = 1.5; x++; ++x; printf("%1.2e", x); putchar(' ');
  z = i > 1 ? 1.5 : 2; printf("%1.2e", z); putchar(' ');
  printf("%1.5e", sum(4)); putchar(' ');
  printf("%1.1e", 3.0 * 2 + 1); putchar('\n');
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
