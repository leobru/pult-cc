int f(int x) {
  switch (x) {
  case 1: return 10; case 2: return 20; case 3: return 30; case 4: return 40;
  case 6: return 60; default: return -1;
  }
}
int g(int x) { switch (x) { case 100: return 1; case 7: return 2; } return 0; }
int main() { int i;
  for (i = -1; i <= 8; i++) { printi(f(i)); putchar(' '); }
  printi(g(7)); printi(g(100)); printi(g(5)); putchar('\n'); }
