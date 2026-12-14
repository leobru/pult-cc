char s[] = "AB";
char t[7] = "ABCDEF";
char u[13];
int g;
int a[5];
int main()
{
    int i;
    s[1] = 'Y';
    puts(s);
    t[0] = '\0';
    t[0] = 'A';
    printi(t[0]); putchar(' ');
    t[2] = 'Z';
    t[5] = 'Q';
    puts(t);
    for (i = 0; i < 12; i++) u[i] = '0' + i % 10;
    u[12] = '\0';
    u[6] = 255;
    u[6] = 'X';
    puts(u);
    printi(g); putchar(' '); printi(a[4]); putchar('\n');
    return 0;
}
