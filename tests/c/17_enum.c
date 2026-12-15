/* enum constants, forward struct tags */
enum kind { kSc, kRng, kPtr = 5, kArr, kNeg = -2, kW = 'СЧ' };
enum { N = 3 };
struct a { struct b *p; int x; };
struct b { int y; struct a *back; };
int t[N];
int f(int k) {
  switch (k) {
  case kSc: return 10;
  case kPtr: return 50;
  case kNeg: return -20;
  default: return 0;
  }
}
int main() {
  enum kind k;
  struct a s; struct b u;
  int i;
  k = kArr;
  printi(kSc); printi(kRng); printi(kPtr); printi(k); putchar(' ');
  printi(kNeg); putchar(' '); printi(kW == 'СЧ'); putchar(' ');
  for (i = 0; i < N; i++) t[i] = f(i * 5 - (i == 2) * 12);
  printi(t[0]); putchar(' '); printi(t[1]); putchar(' '); printi(t[2]); putchar(' ');
  printi(sizeof(t)); putchar(' ');
  u.y = 7; s.p = &u; u.back = &s; s.x = 9;
  printi(s.p->y); printi(s.p->back->x); putchar('\n');
}
