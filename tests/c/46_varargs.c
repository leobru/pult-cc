/* varargs: the extras are pushed last first below the callee's frame and
   popped by the caller; va_arg walks them; one and two named parameters,
   a call through a pointer, extras that are calls, and a nested function
   that reads its parent's extras; a name with _ */
int sum(int n, ...)
{
    va_list ap;
    int sum_of;
    va_start(ap, n);
    sum_of = 0;
    while (n-- > 0)
        sum_of = sum_of + va_arg(ap, int);
    va_end(ap);
    return (sum_of);
}
int pick(int k, char *tag, ...)         /* two named: the frame is reserved */
{
    va_list ap;
    int v;
    va_start(ap, tag);
    v = 0;
    while (k-- >= 0)
        v = va_arg(ap, int);
    putchar(*tag);
    return v;
}
void show(char *s, ...)
{
    va_list ap;
    int c;
    va_start(ap, s);
    while (*s) {
        if (*s == 'd') printi(va_arg(ap, int));
        else if (*s == 'c') { c = va_arg(ap, int); putchar(c); }
        else if (*s == 's') { char *p; p = va_arg(ap, char *); while (*p) putchar(*p++); }
        s++;
    }
}
int outer(int n, ...)
{
    va_list ap;
    int second() { va_list q; va_start(q, n); va_arg(q, int); return va_arg(q, int); }
    va_start(ap, n);
    return second() * 10 + va_arg(ap, int);
}
int main()
{
    int (*fp)(int, ...);
    int x, x_;
    x_ = 3;
    x = x_ + 4;
    printi(sum(0)); putchar(' ');
    printi(sum(3, 1, 2, 3)); putchar(' ');
    printi(sum(4, x, sum(2, 10, 20), x * 2, 100)); putchar(' ');
    printi(pick(2, "P", 11, 22, 33, 44)); putchar(' ');
    fp = sum;
    printi(fp(2, 5, 6) + 1000); putchar(' ');
    show("dcs", 42, 'Z', "ok");
    putchar(' ');
    printi(outer(2, 3, 4)); putchar(' ');
    sum(2, x, x);
    printi(x + sum(1, 1));
    putchar(' ');
    {   /* an array is its address, an element its byte */
        char w[8] = "WORD";
        struct { char f[8]; } r;
        r.f[0] = 'F'; r.f[1] = '\0';
        show("sccs", w, w[1], *(w + 2), r.f);
        show("d", w[0] == 'W');
    }
    putchar('\n');
}
