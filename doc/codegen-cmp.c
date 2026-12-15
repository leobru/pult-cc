struct pt { int x; int y; };
int a[10];
char s[12];
int g;
struct pt gp;

int sum(int n)
{
    int i, t;
    t = 0;
    for (i = 0; i < n; i++)
        t += a[i];
    return t;
}

int ops(int x, int y)
{
    int q;
    q = x / y + x % y;
    q = q * 3 + (x >> 2);
    a[x] /= 7;
    return q;
}

int field(struct pt *p, int k)
{
    p->x = p->y + k;
    return p->x;
}

int count(char *t)
{
    int n;
    n = 0;
    while (*t++ != 'A')
        n++;
    return n;
}

int cmp3(int x, int y, int z)
{
    if (x < y && y < z)
        return 1;
    return 0;
}

int call2(int x)
{
    return cmp3(x, x + 1, g) + sum(x);
}

int main()
{
    s[3] = 'B';
    g = count(s) + field(&gp, 1);
    return 0;
}
