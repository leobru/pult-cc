/* printf without the program's ftoa: %e and %f print as an unknown
   conversion, and the next argument is the next one */
int main() {
  printf("%e|%f|%d\n", 2.5, 1.0, 7);
  return 0;
}
