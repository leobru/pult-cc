/* register pointers to any word type, and p[i] through the register */
struct s { int a, b, c; };
int ga[8];
struct s gs[4];
int i;
int sp(void) { putchar(' '); return 0; }
int idx(int k) { return k; }
int sum(register int *q, int n) { int k, t = 0; for (k = 0; k < n; k++) t = t * 10 + q[k]; return t; }
int neg(register struct s *q) { i = -1; return q[i].b * 100 + q[i + 2].c * 10 + q[idx(1)].a; }
void put(register int *q) { i = 3; q[i] = 9; q[i + 1] = q[i] - 1; q[idx(5)] += 4; q[i]--; q[i - 3] = q[q[1]]; }
int walk(register int **pp) { int t = 0; while (*pp) { t = t * 10 + **pp; pp++; } return t; }
char last(register char *s) { while (s[1] != '\0') s++; return *s; }
int call(register int (*f)(int), int x) { return f(x) + 1; }
int main() {
  int k, l[6], *v[4], n;
  for (k = 0; k < 8; k++) ga[k] = k + 1;
  for (k = 0; k < 4; k++) { gs[k].a = k; gs[k].b = k + 3; gs[k].c = k + 5; }
  printi(sum(ga, 8)); sp(); printi(neg(&gs[1])); sp();
  put(ga); printi(sum(ga, 7)); sp();
  v[0] = ga; v[1] = &ga[4]; v[2] = l; v[3] = 0; l[0] = 6;
  printi(walk(v)); sp(); putchar(last("ABCD")); printi(call(idx, 4)); sp();
  {
    register int *p = ga;
    register int **q = v;
    register struct s *r = gs;
    n = 2;
    printi(p[n]); printi(*(p + n)); printi(*q[n - 1]); printi(q[n][0]); printi(r[n].c); printi((r + n)->a); sp();
    p = q[1]; printi(*p); p -= 2; printi(p[n]); p++; printi(p[-n]); printi(sum(p, 2)); printi(*p++); printi(*p); sp();
    r[n].b = 7; gs[3] = r[n]; printi(gs[3].b); r++; printi(r[n].b); printi(&r[n] - gs); sp();
    p = l; for (n = 0; n < 6; n++) p[n] = n * n; printi(l[5]); printi(p[n - 2]); printi(p[p[2]]); sp();
    if (p && !(p == ga) && q[3] == 0) printi(p - l);
  }
  putchar('\n');
  return 0;
}
