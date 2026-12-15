/* assignments inside expressions, op= values, ++ and -- on any lvalue */
struct pt { int x; char c; };
int g;
int a[5];
char s[8];

int next(int *p) { return *p += 2; }

int main()
{
    int i, j, k, n;
    int *p;
    char *q;
    struct pt t;
    struct pt *tp;

    i = j = k = 7;
    printi(i); putchar(' '); printi(j); putchar(' '); printi(k); putchar('\n');
    n = (i = 3) + (j = 4);
    printi(n); putchar(' '); printi(i * j); putchar('\n');
    g = 0;
    if ((g = 5) > 4) printi(g);
    putchar('\n');
    /* side effects only where evaluated */
    i = 0; j = 0;
    if (i && (j = 1)) putchar('X');
    printi(j);
    if (i || (j = 2)) printi(j);
    putchar('\n');
    /* op= as a value */
    i = 10;
    printi(i += 5); putchar(' ');
    printi(i -= 3); putchar(' ');
    printi(i *= 2); putchar(' ');
    printi(i); putchar('\n');
    /* array elements and pointers */
    for (i = 0; i < 5; i++) a[i] = i * 10;
    printi(a[2] = a[3] + 1); putchar(' ');
    printi(a[1] += 100); putchar(' ');
    printi(a[4]++); putchar(' '); printi(a[4]); putchar(' ');
    printi(--a[0]); putchar(' ');
    printi(a[0]); putchar('\n');
    p = a;
    printi(*p++ = 77); putchar(' '); printi(a[0]); putchar(' ');
    printi(*++p); putchar(' ');
    printi((*p)++); putchar(' '); printi(a[2]); putchar('\n');
    n = 1;
    printi(next(&n)); putchar(' '); printi(next(&n)); putchar(' ');
    printi(n); putchar('\n');
    /* struct fields */
    tp = &t;
    tp->x = 0;
    printi(tp->x += 9); putchar(' ');
    printi(t.x++); putchar(' '); printi(t.x); putchar(' ');
    t.c = 'A';
    putchar(tp->c = 'B'); putchar(t.c); putchar('\n');
    /* bytes */
    q = s;
    while ((*q++ = 'Z') != 'Z' || q - s < 4)
        ;
    *q = '\0';
    puts(s);
    q = s;
    putchar(*q = 'Q'); putchar(s[1] = 'R'); putchar(s[2] -= 1);
    s[3]--;
    puts(s);
    /* the value of a loop condition */
    i = 0;
    while ((k = a[i]) != 30 && i < 5) i++;
    printi(i); putchar(' '); printi(k); putchar('\n');
    return 0;
}
