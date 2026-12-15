int f(int x) {
  switch (x) {
  case 3: return 30; case 4: return 40; case 5: return 50; case 6: return 60;
  case 7: return 70; case 9: return 90; case 10: return 100; case 11: return 110;
  case 12: return 120; case 13: return 130;
  }
  return -1;
}
int g(int x) { int r; r = 0;
  switch (x) { case 100: r = 1; break; case 7: r = 2; break; case -5: r = 3; break;
   case 0: switch (r) { case 0: r = 4; break; case 1: case 2: case 3: case 4:
     case 5: case 6: case 7: case 8: case 9: r = 9; } break;
   default: r = 5; }
  return r; }
int main() { int i;
  for (i = 1; i <= 15; i++) { printi(f(i)); putchar(' '); }
  printi(g(7)); printi(g(100)); printi(g(-5)); printi(g(0)); printi(g(1)); putchar('\n'); }
