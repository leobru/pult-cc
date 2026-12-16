/* the comma operator: statements, for heads, (a, b) as a value, in
   conditions, return, [ ], ?: and with a condition or a call on the left */
int n, a[5];
int tick(int v) { n++; return v; }
int last(int x) { return tick(x), x * 2; }
void sp() { putchar(' '); }
int main() {
  int i, j, k, s;
  s = 0;
  for (i = 0, j = 4; i < j; i++, j--) s = s * 10 + i * 4 + j;
  printi(s); sp();
  i = 1, j = 2, k = 3;
  printi(i * 100 + j * 10 + k); sp();
  k = (i++, j++, i + j);
  printi(k); sp(); printi(i); sp(); printi(j); sp();
  n = 0;
  k = (tick(5), 7);
  printi(k); sp(); printi(n); sp();
  k = (tick(1), n);
  printi(k); sp();
  k = (i < j, 9);
  printi(k); sp();
  k = 3 + (tick(0), k);
  printi(k); sp();
  printi(last(21)); sp(); printi(n); putchar('\n');
  for (i = 0; i < 5; i++) a[i] = i * i;
  printi(a[tick(0), 3]); sp();
  i = 0;
  while (tick(0), i < 3) i++;
  printi(i); sp(); printi(n); sp();
  if (i = 0, i) putchar('T'); else putchar('F');
  sp();
  k = i ? 1 : (i = 8, i + 1);
  printi(k); sp();
  k = 1 ? (n = 0, tick(4)) : 0;
  printi(k); sp(); printi(n); putchar('\n');
  return 0;
}
