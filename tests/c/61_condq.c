/* ?: as a condition (no compare after the join when both arms leave the
   logical omega), and jumps to a label that only jumps on */
int a, b, z, v[4];
int *p, *q;
int t(int c) { if (c ? a : b) return 1; return 0; }
int u(int c) { return (c ? p : q) ? 1 : 0; }
int w(int c) { int r; r = 0; while (c ? a-- : b--) r++; return r; }
int x(int c) { return !(c ? a : z) + (c > 1 ? a & 1 : b | 0) * 10; }
int y(int n)
{
    int i, s;
    s = 0;
    for (i = 0; i < n; i++) {
        if (i & 1) { if (i > 4) s += 100; else s += 10; }
        else if (i == 2) continue;
        else s++;
    }
    return s;
}
int main()
{
    a = 0; b = 5; printi(t(1)); printi(t(0)); putchar(' ');
    p = &v[1]; q = 0; printi(u(1)); printi(u(0)); putchar(' ');
    a = 3; b = 2; printi(w(1)); printi(w(0)); putchar(' ');
    a = 3; b = 0; z = 0; printi(x(1)); printi(x(2)); printi(x(0)); putchar(' ');
    printi(y(9)); putchar('\n');
    return 0;
}
