/* tmpfile past the pool's 64 zones: ОШ.АДСИС=07, as a Pascal internal
   file there */
int main() {
  int *f, n;
  f = tmpfile();
  printf("START\n");
  for (n = 0; n < 400000; n++)
    putc('Х', f);
  printf("NOT HERE\n");
  return 0;
}
