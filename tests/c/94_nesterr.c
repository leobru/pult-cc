/* functions nest at most two deep: level 5 is refused */
int f(int a) {
  int g(int b) {
    int h(int c) {
      int k(int d) { return d; }
      return k(c);
    }
    return h(b);
  }
  return g(a);
}
int main() { printi(f(1)); }
