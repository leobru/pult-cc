/* for: the step comes before the test in the code, the test after it */
struct n { int v; struct n *nx; };
struct n a, b, c;
char g[8];
int calls;
int lim(int n) { calls++; return n; }
int walk(struct n *q) {
  int s = 0;
  {
    register struct n *p;
    for (p = q; p; p = p->nx) s = s * 10 + p->v;
  }
  return s;
}
int main() {
  int i, j, s, v[5];
  char ch, *p;
  float f;
  for (i = 5; i < 5; i++) putchar('N');                 /* none */
  for (i = 0; i < 3; i++) printi(i);
  printi(i); putchar(' ');
  s = 0;
  for (i = 0; i < 10; i++) { if (i == 3) continue; if (i == 7) break; s = s * 10 + i; }
  printi(s); printi(i); putchar(' ');
  for (i = 1; i <= 3; i++) for (j = i; j; j--) { if (j == 2) continue; printi(i * j); }
  putchar(' ');
  for (i = 0; ; i++) if (i * i > 50) break;
  printi(i); putchar(' ');
  for (;;) { if (--i < 4) break; }
  printi(i); putchar(' ');
  for (i = 0, j = 9; s = i + j, i < j; i++, j -= 2) printi(j);
  printi(s); putchar(' ');
  for (i = 0; i < 6 && i != 4 || i == 5; i += i == 2 ? 3 : 1) printi(i);
  putchar(' ');
  for (i = 0; i < lim(4); i++) ;
  printi(calls); putchar(' ');
  for (ch = 'A'; ch != 'Е'; putchar(ch)) ch++;          /* a built-in step */
  putchar(' ');
  for (i = 0; i < 7; g[i++] = 'X') ;                    /* a byte store */
  g[7] = '\0'; putstr(g); putchar(' ');
  for (p = g; *p != '\0'; p++) *p = 'Y';
  putstr(g); putchar(' ');
  for (i = 4; i >= 0; v[i] = i * i, i--) ;
  for (i = 0; !(i == 5); ++i) printi(v[i]);
  putchar('\n');
  a.v = 1; a.nx = &b; b.v = 2; b.nx = &c; c.v = 3; c.nx = 0;
  printi(walk(&a)); printi(walk(0)); putchar(' ');
  for (f = 0.5; f < 3; f = f * 2) printi(f * 2);        /* a real test and step */
  putchar(' ');
  for (i = 0; i < 4; i++) {
    int k = i * 2;
    switch (k) { case 2: continue; case 6: break; default: printi(k); }
    printi(i);
  }
  putchar(' ');
  for (i = 9; i; lim(i--)) if (i < 5) goto out;         /* a call as the step */
out:
  printi(i); printi(calls); putchar(' ');
  for (i = 0; 0; i++) putchar('N');
  for (i = 0; 1; i++) { if (i > 5) return 0; printi(i); }
}
