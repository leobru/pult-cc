/* the conditional operator */
int calls;

int f(int x) { calls++; return x; }
int max(int a, int b) { return a > b ? a : b; }
int sign(int x) { return x < 0 ? -1 : x > 0 ? 1 : 0; }

int main()
{
    int i, n, a[3];
    char *s;
    int *p;

    printi(max(3, 9)); putchar(' '); printi(max(-2, -5)); putchar('\n');
    printi(sign(-7)); putchar(' '); printi(sign(0)); putchar(' ');
    printi(sign(12)); putchar('\n');
    /* only the chosen operand is evaluated */
    calls = 0;
    n = 1 ? f(10) : f(20);
    printi(n); putchar(' '); printi(calls); putchar('\n');
    i = 0;
    n = i ? (i = 5) : (i = 6);
    printi(n); putchar(' '); printi(i); putchar('\n');
    /* conditions of all kinds */
    for (i = 0; i < 6; i++)
        putchar(i % 2 == 0 && i != 4 ? 'E' : i == 4 ? 'F' : 'O');
    putchar('\n');
    n = 0;
    for (i = 0; i < 5; i++) n += (i & 1) ? i : 10 * i;
    printi(n); putchar('\n');
    /* in conditions and as operands */
    i = 3;
    if (i > 2 ? i < 5 : 0) putchar('Y'); else putchar('N');
    printi((i ? 100 : 200) + 1); putchar(' ');
    printi(2 * (i > 5 ? 1 : 7)); putchar('\n');
    /* pointers and chars */
    a[0] = 11; a[1] = 22; a[2] = 33;
    p = i > 2 ? &a[2] : a;
    printi(*p); putchar(' ');
    s = i < 2 ? "LOW" : "HIGH";
    puts(s);
    putchar(i ? 'T' : 'F'); putchar('\n');
    /* with assignments */
    n = (i = 0) ? 1 : 2;
    printi(n); putchar(' ');
    n = i ? 1 : (i = 9) + 1;
    printi(n); putchar(' '); printi(i); putchar('\n');
    return 0;
}
