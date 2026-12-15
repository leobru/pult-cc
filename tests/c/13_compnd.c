/* op= statements on computed lvalues whose right side has code of its own */
struct s { int n; };
int a[3];
int f(int v) { return v + 1; }
int main()
{
    int x;
    struct s t;
    struct s *p;

    x = 1;
    a[1] = 100;
    a[x] /= 7; printi(a[1]); putchar(' ');
    a[x] %= 5; printi(a[1]); putchar(' ');
    a[x] = 10;
    a[x] += f(4); printi(a[1]); putchar(' ');
    a[x] <<= x; printi(a[1]); putchar('\n');
    p = &t;
    t.n = 3;
    p->n *= f(1); printi(t.n); putchar(' ');
    p->n -= a[x]; printi(t.n); putchar(' ');
    p->n /= -f(2); printi(t.n); putchar('\n');
    return 0;
}
