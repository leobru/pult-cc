/* constant expressions, evaluated at compile time */
enum { HI = 'ABCDEF' >> 40, LO = 'ABCDEF' & 0377, W = 07760000000000377 >> 44 };
int h[HI];
enum { N = 3, M = N * 2 + 1, B = 1 << 4, C = B | 3, D = ~0, E = 'A' + 1 };
int t[N + 1];
char s[M * 6 - 1];
int a[sizeof(t) * 2];
int same(int x, int y) { if (x == y) return 1; printi(x); putchar('#'); printi(y); putchar(' '); return 0; }
int main() {
  int x, y, k, ok;
  x = -7; y = 2; ok = 1;
  ok = ok & same(-7 / 2, x / y) & same(-7 % 2, x % y);
  ok = ok & same(7 / -2, -x / -y) & same(7 % -2, -x % -y);
  x = 6; y = 3;
  ok = ok & same(6 & 3, x & y) & same(6 | 1, x | 1) & same(6 ^ 3, x ^ y);
  ok = ok & same(1 << 10, 1 << (x + 4)) & same(1024 >> 3, (x * 170 + 4) >> y);
  ok = ok & same(~5, ~(x - 1)) & same(-(2 + 3) * 4, -(y + 2) * 4);
  ok = ok & same(3 < 4, y < 4) & same(3 >= 4, y >= 4) & same(!0, !(x - 6));
  ok = ok & same((1 < 2) + (2 == 2) * 2, (y < x) + (y == y) * 2);
  x = 'ABCDEF'; y = -1;
  ok = ok & same(HI, x >> 40) & same(LO, x & 0377) & same(sizeof(h), 32) & same(W, 15);
  ok = ok & same((1 << 40) >> 38, 4) & same(-1 << 3, y << 3) & same(('AB' << 8) | 'C', x >> 24);
  printi(ok); putchar(' ');
  printi(N); printi(M); printi(B); printi(C); printi(D >> 42); printi(E); putchar(' ');
  printi(sizeof(t)); printi(sizeof(s)); printi(sizeof(a)); putchar(' ');
  for (k = 0; k < 4; k++)
    switch (k) {
    case N - 3: printi(10); break;
    case N * 2 - 5: printi(11); break;
    case (M > 5) + 1: printi(12); break;
    default: printi(13);
    }
  putchar('\n');
}
