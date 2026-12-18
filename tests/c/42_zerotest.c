/* an int or pointer in memory as a condition is its load alone, which
   leaves the logical omega (as ccom's zeroTest): no СР 0 before the jump,
   nor before ! as a value; negative values, array elements, fields,
   globals, locals and parameters */
struct s { int f; int *p; };
int g, arr[3];
struct s st;
int t(int x, int *q)
{
    int k = 0;
    if (x) k = k + 1;
    if (!x) k = k + 2;
    if (q) k = k + 4;
    if (!q) k = k + 8;
    if (x && q) k = k + 16;
    if (x || q) k = k + 32;
    k = k + 64 * !x + 128 * !!x;
    return k;
}
int main()
{
    int i, n;
    g = -5; arr[1] = -1; arr[2] = 0; st.f = 7; st.p = &g;
    printi(t(0, 0)); putchar(' ');
    printi(t(-3, &g)); putchar(' ');
    printi(t(5, 0)); putchar(' ');
    n = 0;
    for (i = 0; i < 3; i++) { if (arr[i]) n = n + 1; if (!arr[i]) n = n + 10; }
    printi(n); putchar(' ');
    printi(!g); printi(!st.f); printi(!st.p); printi(!arr[2]); putchar(' ');
    i = 3; n = 0;
    while (i) { n = n + i; i = i - 1; }
    do n = n + 100; while (i);
    printi(n); putchar(' ');
    printi(st.f && g ? 1 : 2); printi(!st.f || !g ? 1 : 2); putchar('\n');
    return 0;
}
