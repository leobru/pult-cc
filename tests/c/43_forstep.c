/* for with no step is compiled as while (continue goes to the condition),
   and x++ as a statement drops the old value's correction: ints, pointers,
   a register pointer, a real, an array element */
struct s { int v; struct s *nx; };
struct s a, b, c;
int sum(register struct s *p)
{
    int n = 0;
    for (; p; ) { n = n + p->v; p = p->nx; }
    return n;
}
int main()
{
    int i, n, k[3], *q;
    float f;
    n = 0;
    for (i = 0; i < 10; ) {
        i++;
        if (i == 3) continue;
        if (i == 8) break;
        n = n + i;
    }
    printi(n); putchar(' ');
    i = 0;
    for (;;) { i++; if (i > 4) break; }
    printi(i); putchar(' ');
    k[0] = 5; k[1] = 7; k[2] = 9;
    q = k; q++; q++; q--;
    printi(*q); putchar(' ');
    k[1]++; k[2]--; ++k[0];
    printi(k[0]); printi(k[1]); printi(k[2]); putchar(' ');
    f = 1.5; f++; f++; f--;
    printi(f * 2); putchar(' ');
    a.v = 1; a.nx = &b; b.v = 20; b.nx = &c; c.v = 300; c.nx = 0;
    {
        register struct s *r = &a;
        r++; r--;
        printi(r->v);
    }
    printi(sum(&a)); putchar(' ');
    n = 3; i = n++; printi(i); printi(n); i = n--; printi(i); printi(n);
    putchar('\n');
    return 0;
}
