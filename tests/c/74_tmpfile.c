/* tmpfile: drum zones from the pool, as Pascal's internal files; rewind
   reads back what was written; fclose gives the zones back */
int main() {
  int *f, *g, i, c, n, s;
  f = tmpfile();
  g = tmpfile();
  for (i = 0; i < 20000; i++)            /* over three zones of 6144 bytes */
    putc('0' + i % 10, f);
  for (i = 0; i < 5; i++)
    putc('А' + i, g);
  rewind(f);
  rewind(g);
  n = 0; s = 0;
  while ((c = getc(f)) != EOF) {
    if (c != '0' + n % 10) s++;
    n++;
  }
  printf("%d %d\n", n, s);
  while ((c = getc(g)) != EOF)
    putchar(c);
  putchar('\n');
  fclose(f);
  fclose(g);
  for (i = 0; i < 3; i++) {              /* the zones are back in the pool */
    f = tmpfile();
    for (n = 0; n < 7000; n++)
      putc('Х', f);
    rewind(f);
    n = 0;
    while (getc(f) != EOF)
      n++;
    printf("%d ", n);
    fclose(f);
  }
  putchar('\n');
  return 0;
}
