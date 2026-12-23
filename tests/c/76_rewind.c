/* rewind of an archive file: written (more than a zone, of ДАН's 2), it
   is read from its start, read again after rewind, and after rewind of a
   read file; then a written tmpfile after a read one */
int count(FILE *f) {
  int c, n, s;
  n = s = 0;
  while ((c = getc(f)) != EOF) {
    if (c != '0' + n % 10) s++;
    n++;
  }
  printf("%d %d  ", n, s);
  return n;
}
int main() {
  FILE *f;
  int n;
  f = fopen("дан", "w");
  for (n = 0; n < 9000; n++)
    putc('0' + n % 10, f);
  rewind(f);                          /* written: read from the start */
  count(f);
  rewind(f);                          /* read to the end: again */
  count(f);
  rewind(f);                          /* read in part: again */
  for (n = 0; n < 7000; n++)
    getc(f);
  rewind(f);
  count(f);
  fclose(f);
  f = fopen("дан", "r");
  count(f);
  rewind(f);
  count(f);
  fclose(f);
  putchar('\n');
  rewind(f);                          /* closed: ОШ.АДСИС=00 */
  printf("NOT HERE\n");
  return 0;
}
