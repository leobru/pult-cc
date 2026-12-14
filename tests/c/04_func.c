int fact(int n);
int fib(int n) { if (n < 2) return n; return fib(n - 1) + fib(n - 2); }
int add3(int a, int b, int c) { return a * 100 + b * 10 + c; }
void line(int n, char c)
{
    while (n > 0) { putchar(c); n--; }
    putchar('\n');
}
int main()
{
    printi(fact(10)); putchar('\n');
    printi(fib(15)); putchar('\n');
    printi(add3(1, 2, 3)); putchar('\n');
    line(5, '*');
    return 0;
}
int fact(int n) { if (n <= 1) return 1; return n * fact(n - 1); }
