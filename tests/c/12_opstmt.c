/* op= with stack-using operators on computed lvalues; ?: && || as statements */
int a[4];
char s[6] = "ABCDE";
char t[] = "HELLO";
int hits;

int hit(int x) { hits = hits + x; return x; }
void say(int c) { putchar(c); }

int main()
{
    int i, n;
    char c;
    char *p;

    for (i = 0; i < 4; i++) a[i] = 100 + i;
    i = 1; n = 3;
    printi(a[i] /= 7); putchar(' ');
    printi(a[i + 1] %= 9); putchar(' ');
    printi(a[i] <<= n); putchar(' ');
    printi(a[3] >>= n); putchar(' ');
    a[0] = -17;
    printi(a[i - 1] /= 5); putchar(' ');
    printi(a[i - 1] %= 2); putchar(' ');
    printi(a[0]); putchar(' '); printi(a[1]); putchar(' ');
    printi(a[2]); putchar(' '); printi(a[3]); putchar('\n');
    i = 2;
    printi(s[i]); putchar(' ');
    printi(s[i] -= 1); putchar(' ');
    printi(s[i] <<= 1); putchar(' ');
    printi(s[i] >>= n); putchar(' ');
    printi(s[i]); putchar(' '); printi(s[i + 1]); putchar('\n');
    p = t;
    while ((c = *p++) != '\0')
        putchar(c);
    putchar('\n');
    /* operator expressions as statements */
    hits = 0;
    n = 1;
    n > 0 ? hit(1) : hit(10);
    n < 0 ? hit(100) : hit(1000);
    n && hit(5);
    n || hit(50);
    (n && hit(7));
    !n || hit(9);
    printi(hits); putchar('\n');
    n ? say('Y') : say('N');
    !n ? say('Y') : say('N');
    putchar('\n');
    return 0;
}
