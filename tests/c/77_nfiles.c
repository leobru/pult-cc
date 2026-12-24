/* the number of FILEs, from the driver's option ФАЙЛЫ N (77_nfiles.options:
   octal 12, 10 FILEs), archive files and tmpfiles together */
int main() {
  int *f[20], i, n;
  n = 0;
  f[0] = fopen("дан", "r");
  if (f[0]) n++;
  for (i = 1; i < 20; i++) {
    f[i] = tmpfile();
    if (f[i]) n++;
  }
  printf("%d\n", n);
  fclose(f[3]);
  f[3] = tmpfile();
  printf("%d ", f[3] != 0);
  f[19] = tmpfile();
  printf("%d\n", f[19] != 0);
  return 0;
}
