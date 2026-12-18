/* conditions on register pointers test the register itself: r И0, r И1
   (ПИО/ПИНО, as ccom), with ! and inside && || ?: */
struct n { int v; struct n *nx; };
struct n c, b, a;
int sum(register struct n *p)
{
    int s = 0;
    while (p) { s = s + p->v; p = p->nx; }
    return s;
}
int test(register struct n *p, int k)
{
    if (!p) return 1;
    if (p == 0) return 2;
    if (0 != p && k) return 3;
    if (p != 0 || k) return 4;
    return k ? 5 : p ? 6 : 7;
}
int count(struct n *h)
{
    int k = 0;
    {
        register struct n *q = h;
        for (; q != 0; q = q->nx) k++;
        if (!q && h) k = k + 10;
        if (q || !h) k = k + 100;
    }
    return k;
}
int main()
{
    a.v = 1; a.nx = &b; b.v = 20; b.nx = &c; c.v = 300; c.nx = 0;
    printi(sum(&a)); putchar(' ');
    printi(test(0, 0)); putchar(' ');
    printi(test(&a, 1)); putchar(' ');
    printi(test(&a, 0)); putchar(' ');
    printi(count(&a)); putchar(' ');
    printi(count(0)); putchar('\n');
    return 0;
}
