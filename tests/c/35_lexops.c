/* every two-character operator, as ccom lexes them (one key per pair), and
   single characters next to each other */
int main() {
  int a, b, x, y;
  a = 12; b = 10;
  a &= b; printi(a); putchar(' ');
  a |= 5; printi(a); putchar(' ');
  a ^= 3; printi(a); putchar(' ');
  a <<= 2; printi(a); putchar(' ');
  a >>= 3; printi(a); putchar(' ');
  a %= 4; printi(a); putchar(' ');
  a /= 1; a *= 7; a -= 1; a += 2; printi(a); putchar(' ');
  x = a - -b; printi(x); putchar(' ');
  y = 0; printi(!y); printi(x < -1); printi(x<=a); printi(x>=a); printi(x==a); printi(x!=a);
  putchar(' ');
  printi((a > 1) && (b < 1) || !(a == b)); printi(a << 1 >> 1 == a);
  putchar('\n');
  return 0;
}
