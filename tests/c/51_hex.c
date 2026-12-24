/* hex literals; octal and hex ones over an int's 41 bits are unsigned */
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
enum { E1 = 0x1F, E2 = 0xabc, E3 };
int g = 0xFF;
int a[0x0A];
int sw(int c) {
  switch (c) { case 0x10: return 1; case 0xBEEF: return 2; default: return 3; }
}
int main() {
  int i;
  unsigned u;
  printi(0x0); putchar(' '); printi(0x7F); putchar(' '); printi(0XdeadBEEF);
  putchar(' '); printi(0x1E+1); putchar(' '); printi(0x1E-0xE); putchar('\n');
  printi(E1); putchar(' '); printi(E2); putchar(' '); printi(E3); putchar(' ');
  printi(g); putchar(' '); a[9] = 0xC; printi(a[0x9]); putchar('\n');
  printi(sw(16)); printi(sw(48879)); printi(sw(0x11)); putchar('\n');
  /* a whole word, across the 24-bit halves */
  printi(0xFFFFFFFFFFFF == 07777777777777777); printi(0x123456789ABC == 0443212636115274);
  printi(0x000000000000000000001 == 1); printi(0xFFFFFF == 16777215);
  printi(0x1000000 == 16777216); putchar('\n');
  /* 41 bits are an int: all ones is -1; one more is unsigned */
  printi(0x1FFFFFFFFFF); putchar(' '); printi(0x1FFFFFFFFFF == -1); putchar(' ');
  printf("%o %o\n", 0x1FFFFFFFFFF << 1, 0x3FFFFFFFFFF << 1);
  /* << keeps the bits an int drops */
  i = 1; u = 0x800000000001;
  printf("%o %o %o\n", 0x400000000001 << i, 02000000000000001 << i, u >> i);
  printf("%o %o\n", 0x400000000001 << 1, 0x10000000001 << i);
  printf("%o\n", u & 0xF00000000000 | 0xF);
  printf("%e %d %d\n", 0.5, 0, 010);
  /* U makes an int constant unsigned, L changes nothing, in any order */
  printf("%d %d %d %d %d\n", 0x10U, 017UL, 10L, 5LU, 10U > 0);
  printf("%o %o %o\n", 1U << 45, 1L << 45, 3ul << 46);
  return 0;
}
