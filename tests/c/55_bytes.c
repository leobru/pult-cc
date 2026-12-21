/* bytes loaded and stored at every place in a word (ЛБ, ЗБ) */
struct r { int n; char s[13]; int m; };
struct p { int v; struct p *nx; };
char g[20];
int sp(void) { putchar(' '); return 0; }
int sum(char *s, int n) { int k, t = 0; for (k = 0; k < n; k++) t = t * 3 + s[k]; return t; }
int main() {
  int i, j, bad, x;
  char l[14], c, *p, *q;
  struct r r;
  struct p a, b;
  /* each byte alone, its neighbours untouched */
  bad = 0;
  q = g;
  for (i = 0; i < 20; i++) g[i] = 0;
  for (i = 0; i < 20; i++) {
    g[i] = 0377;
    for (j = 0; j < 20; j++) if (q[j] != (j <= i ? 255 : 0)) bad++;
  }
  for (i = 19; i >= 0; i--) {
    *(q + i) = i * 13;
    for (j = 0; j < 20; j++) if (g[j] != (j >= i ? j * 13 & 255 : 255)) bad++;
  }
  printi(bad); sp();
  for (i = 0; i < 6; i++) g[i] = i + 1;
  /* the value of a store, cut to a byte, and op= */
  p = &g[6]; x = *p = 0777; printi(x); printi(*p); sp();
  x = g[1] += 254; printi(x); printi(g[0]); printi(g[2]); sp();
  x = g[4]++; printi(x); printi(g[4]); x = --g[4]; printi(x); sp();
  /* a member array between words, a local, a scalar's address */
  r.n = 11; r.m = 22;
  for (i = 0; i < 13; i++) { r.s[i] = 'A' + i; l[i] = r.s[i]; }
  r.s[12] = l[12] = '\0';
  printi(r.n); printi(r.m); sp(); putstr(r.s); sp(); putstr(l); sp();
  c = 'Q'; p = &c; *p = *p + 1; putchar(c); printi(c == *p); sp();
  /* copy and compare through pointers; a register pointer lives through it */
  a.v = 5; a.nx = &b; b.v = 6; b.nx = &a;
  {
    register struct p *t = &a;
    for (p = g, q = l; (*p++ = *q++) != '\0'; t = t->nx) ;
    printi(t->v); printi(p - g); printi(t->nx->v); sp();
  }
  printf("%s %c %d ", g, g[3], g[5] == l[5]);
  printi(sum(g, 12)); sp();
  /* the heap: high addresses */
  p = (char *)((int)(malloc(500)) * 6);
  for (i = 0; i < 3000; i += 7) p[i] = i;
  bad = 0;
  for (i = 0; i < 3000; i += 7) if (p[i] != (i & 255)) bad++;
  printi(bad); putchar('\n');
  return 0;
}
