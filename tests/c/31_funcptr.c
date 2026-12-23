/* function pointers, as pas2c's: f and &f are the entry address, a call
   through a pointer word is ИК + ПВ; others are computed after the arguments */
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
typedef int (*binop)(int, int);
struct op { int sym; binop fn; };
int add(int a, int b) { return a + b; }
int sub(int a, int b) { return a - b; }
int mul(int a, int b) { return a * b; }
int seven() { return 7; }
int twice(int (*f)(int), int x) { return f(f(x)); }
int inc(int x) { return x + 1; }
double half(double x) { return x / 2; }
binop pick(int c) { if (c == '-') return sub; return &add; }
struct op ops[3];
int (*tab[3])(int, int);
void sp() { putchar(' '); }
int main() {
  int (*g)();
  binop f;
  double (*h)(double);
  struct op *p;
  int i;
  f = add;
  printi(f(2, 3)); sp();
  f = &mul;
  printi((*f)(4, 5)); sp();
  g = seven;
  printi(g()); sp();
  printi(twice(inc, 5)); sp();
  printi(pick('-')(9, 4)); sp();
  printi(pick('+')(9, 4)); sp();
  tab[0] = add; tab[1] = sub; tab[2] = mul;
  for (i = 0; i < 3; i++) { printi(tab[i](6, 3)); sp(); }
  putchar('\n');
  ops[0].sym = '+'; ops[0].fn = add;
  ops[1].sym = '*'; ops[1].fn = mul;
  p = &ops[1];
  printi(p->fn(p->fn(2, 3), ops[0].fn(1, 1))); sp();
  printi(tab[2](tab[1](10, 4), tab[0](1, 2))); sp();
  h = half;
  printf("%1.2e", h(3)); sp();
  if (f == mul) putchar('Y'); else putchar('N');
  if (f != add) putchar('Y'); else putchar('N');
  f = 0;
  if (f) putchar('N'); else putchar('Y');
  putchar('\n');
  return 0;
}
