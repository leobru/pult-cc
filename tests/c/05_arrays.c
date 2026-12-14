int a[10];
int m[3][4];
int sum(int *p, int n)
{
    int s, i;
    s = 0;
    for (i = 0; i < n; i++) s += p[i];
    return s;
}
void sp() { putchar(' '); }
int main()
{
    int i, j, x, b[5];
    int *p, *q;
    for (i = 0; i < 10; i++) a[i] = i * i;
    printi(a[3]); sp(); printi(a[9]); sp(); printi(sum(a, 10)); putchar('\n');
    for (i = 0; i < 3; i++)
        for (j = 0; j < 4; j++)
            m[i][j] = i * 10 + j;
    printi(m[2][3]); sp(); printi(m[1][0]); sp(); printi(sizeof(m)); sp(); printi(sizeof m[0]); putchar('\n');
    x = 5;
    p = &x;
    *p = 6;
    printi(x); sp();
    *p += 2;
    printi(*p); sp();
    p = a;
    p++;
    printi(*p); sp();
    q = &a[7];
    printi(q - p); sp(); printi(*(q - 1)); sp(); printi(q[1]); putchar('\n');
    for (i = 0; i < 5; i++) b[i] = 2 * i;
    b[2] += 10;
    b[i - 1]++;
    printi(b[2]); sp(); printi(b[4]); sp(); printi(sum(b, 5)); putchar('\n');
    return 0;
}
