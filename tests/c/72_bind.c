/* bind: lines from the terminal (tests/c/72_bind.input) into INPUT */
int num() {
  int c, v;
  v = 0;
  c = getchar();
  while (c == ' ')
    c = getchar();
  while (c >= '0' && c <= '9') {
    v = v * 10 + c - '0';
    c = getchar();
  }
  return v;
}

int main() {
  int c, n, a, b;
  printf("ИМЯ?\n");
  bind("ИМЯ: \172");
  n = 0;
  c = getchar();
  while (c != 0377) {
    n++;
    c = getchar();
  }
  printf("ДЛИНА %d\n", n);
  bind("ДВА ЧИСЛА: \172");
  a = num();
  b = num();
  printf("СУММА %d\n", a + b);
  return 0;
}
