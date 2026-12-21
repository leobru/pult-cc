/* times a power of two is a shift; unsigned / and % by one too */
struct two { int a, b; };
struct four { int a, b, c, d; };
struct two t2[4];
struct four t4[4];
char g[8];
struct m { int n; char s[7]; };
int sp(void) { putchar(' '); return 0; }
int main() {
  int x, y, i;
  char c, l[9], *p;
  unsigned u;
  struct two *q;
  struct four *f;
  struct m m;
  x = -3; y = 12345678901;
  printi(x * 2); sp(); printi(8 * x); sp(); printi(x * 1024); sp(); printi(0 * 4 + x * 1); sp();
  printi(y * 64); sp(); printi(-y * 64); sp(); printi(4 * (x + 3)); sp(); printi((x - y) * 4); putchar('\n');
  c = 'Z'; printi(c * 256 + c == ('Z' << 8 | 'Z')); sp(); printi(c * 2); sp(); printi(c << 3); sp();
  printf("%o %o %o\n", 0377 & c << 1, c << 32, c << 36);
  x *= 4; printi(x); sp(); x *= -2; printi(x); sp(); x = x * 6 * 10; printi(x); sp();
  i = 5; printi(i * 536870912); sp(); printi((i << 1) * (1 << 3)); putchar('\n');
  u = 0xF23456789ABC;
  printf("%o %o %o %o\n", u / 16, u % 4096, u * 16, u / 0x100000000000);
  printf("%o %o\n", u % 0x100000000000, 0xF23456789ABC % (u / u * 1 + 7) * 0);
  u /= 2; printf("%o ", u); u %= 8; printf("%o\n", u);
  x = -17; printi(x / 4); sp(); printi(x % 4); sp(); printi(17 / 4); sp(); printi(17 % 8); sp();
  i = 17; printi(i / 8); sp(); printi(i % 8); putchar('\n');
  for (i = 0; i < 4; i++) { t2[i].a = i; t2[i].b = 10 + i; t4[i].d = 20 + i; }
  q = t2; f = t4; i = 2;
  printi((q + i)->b); sp(); printi((f + i)->d); sp(); q = q + 3; f += i + 1;
  i = -2; printi((q + i)->a); sp(); printi((f + i)->d); sp(); printi(q - t2); printi(f - t4); putchar('\n');
  for (i = 0; i < 7; i++) { g[i] = 'A' + i; l[i] = 'B' + i; m.s[i] = 'C' + i; }
  g[7] = l[8] = m.s[6] = '\0'; l[7] = 'Z';
  putstr(g); sp(); putstr(l); sp(); putstr(m.s); sp();
  p = &g[2]; putchar(*p); p = l; putchar(p[4]); p = &c; putchar(*p); *p = 'W'; putchar(c); putchar('\n');
  return 0;
}
