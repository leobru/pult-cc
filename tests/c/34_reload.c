/* the load of a cell just stored is dropped (as ccom), but not after an
   ИК/ИА before the store, nor before a branch when the store's omega came
   from arithmetic, nor across a label or asm */
int ga[4], g, h;
int f(int v) { return v; }
void sp() { putchar(' '); }
int main() {
  int x, y, a, b, i, *p;
  a = 2; b = 3;
  x = a; if (x) putchar('T'); else putchar('F');
  x = a + b; if (x) putchar('T'); else putchar('F');
  x = a - b; if (x) putchar('T'); else putchar('F');
  x = b - a - 1; if (x) putchar('T'); else putchar('F');
  sp();
  i = 1; ga[0] = 5; ga[i] = 7; y = ga[0]; printi(y); sp();
  ga[i] = 9; g = ga[i]; printi(g); sp();
  p = &h; *p = 4; h = 6; y = *p; printi(y); sp();
  x = 3; y = x * 2; printi(y); sp();
  x = f(0); if (x) putchar('T'); else putchar('F');
  x = f(8); if (x) putchar('T'); else putchar('F');
  sp();
  x = 1; i = 0;
  goto in;
again: x = 4;
in: y = x; i++;
  if (i < 2) goto again;
  printi(y); sp();
  g = 11; asm("1СЧ20=,"); y = g; printi(y);         /* 1:20 is h */
  putchar('\n');
  return 0;
}
