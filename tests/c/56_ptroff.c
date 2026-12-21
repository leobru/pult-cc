/* p[c], *(p + c), (p - c)->f with a constant c: c goes into the address */
struct s { int a, b; struct s *n; };
int ga[10];
struct s gs[4];
int *gp;
int big[4500];
int sp(void) { putchar(' '); return 0; }
int sum(int *q) { return q[0] + q[1] * 10 + *(q + 2) * 100 + *(3 + q) * 1000; }
int back(int *q) { return q[-1] * 100 + *(q - 2) * 10 + *q; }
void set(int *q) { q[2] = 7; *(q + 3) = q[2] + 1; q[4] += 5; q[5]++; --q[6]; }
int rec(struct s *q) { return q[1].b * 100 + (q + 2)->a * 10 + (q - 1)->b; }
int far(int *q) { q[4400] = 3; return q[4400] * 10 + *(q + 4399) + (q + 4400)[-4400]; }
int main() {
  int i, *p, **pp, l[6];
  struct s t, *q;
  for (i = 0; i < 10; i++) ga[i] = i + 1;
  for (i = 0; i < 4; i++) { gs[i].a = i + 1; gs[i].b = i + 5; gs[i].n = &gs[3 - i]; }
  printi(sum(ga)); sp(); printi(sum(&ga[2])); sp(); printi(back(&ga[5])); sp();
  set(ga); for (i = 0; i < 10; i++) printi(ga[i]);
  sp(); printi(rec(&gs[1])); sp();
  big[0] = 4; big[4399] = 6; printi(far(big)); sp();
  gp = ga; printi(gp[7]); printi(*(gp + 8)); sp();
  p = l; pp = &p; p[3] = 11; (*pp)[4] = 12; printi(l[3]); printi(l[4]); printi((*pp)[3]); sp();
  q = gs; t = q[2]; printi(t.a); printi(t.b); q[0] = q[3]; printi(gs[0].a); sp();
  printi(q[1].n->b); printi(q[2].n[1].a); printi(&q[2] - q); printi(&p[2] == l + 2); sp();
  p = &ga[4]; printi(*(p++ + 1)); printi(p[-1]); printi(p - ga); sp();
  printi(p[1] > p[2] ? p[1] : p[2]); printi(!p[1] || p[-5] == 1); putchar('\n');
  return 0;
}
