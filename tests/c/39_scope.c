/* block scope (frame words reused after a block) and declarator lists with
   prototypes, as ccom's blockStatement and declRun */
int v, twice(int), sq(int), w;
void show(int), nl();
int half(int);
int x = 1;
int twice(int a) { return a + a; }
int sq(int a) { return a * a; }
void show(int a) { printi(a); putchar(' '); }
void nl() { putchar('\n'); }
int deep(int n)
{
    int s = 0;
    {
        int a[10], i;
        for (i = 0; i < 10; i++) a[i] = i;
        s = a[9];
    }
    {
        int b[10], i;                   /* the same frame words as a */
        for (i = 0; i < 10; i++) s = s + b[i];
    }
    return s + n;
}
int clobber() { int z[12], i; for (i = 0; i < 12; i++) z[i] = 100; return 0; }
int big()                               /* the frame covers the block */
{
    int s = 0;
    {
        int a[10], i;
        for (i = 0; i < 10; i++) a[i] = i;
        clobber();
        for (i = 0; i < 10; i++) s = s + a[i];
    }
    return s;
}
int main()
{
    int x = 2;
    show(x);
    {
        int x = 3;
        show(x);
        {
            int x = 4, y = 5;
            show(x + y);
            {
                struct t { int x; } x;
                x.x = 6;
                show(x.x);
            }
            show(x);
        }
        show(x);
    }
    show(x);
    {
        int x = twice(7), y;
        show(half(sq(x)));
    }
    v = 8; w = 9;
    show(v + w);
    show(deep(1));
    show(big());
    nl();
    return 0;
}
int half(int a) { return a / 2; }
