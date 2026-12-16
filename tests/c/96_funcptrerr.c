/* function pointer errors: the address of a nested function, a call
   through a pointer with the wrong number of arguments */
int add(int a, int b) { return a + b; }
int (*f)(int, int);
int main() {
  int inner(int x) { return x; }
  int (*h)(int);
  h = inner;
  f = add;
  return f(1);
}
