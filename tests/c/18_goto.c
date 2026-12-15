/* 48-bit octal words, goto and labels, asm */
int g;
int find(int *a, int n, int x) {
  int i;
  i = 0;
again:
  if (i >= n) goto none;
  if (a[i] == x) goto found;
  i++;
  goto again;
found:
  return i;
none:
  return -1;
}
int main() {
  int w, i, a[4];
  w = 07760000000000377;
  printi(w >> 40); putchar(' '); printi(w & 0377); putchar(' ');
  printi((w >> 36) & 017); putchar(' ');
  w = 0377;
  printi(w); putchar(' ');
  for (i = 0; i < 4; i++) a[i] = i * i;
  printi(find(a, 4, 9)); printi(find(a, 4, 5)); putchar(' ');
  i = 0;
  loop: i++; if (i < 5) goto loop;
  printi(i); putchar(' ');
  g = 0;
  asm("СЧ 13=, 1ЗЧ 12=,");
  printi(g); putchar('\n');
}
