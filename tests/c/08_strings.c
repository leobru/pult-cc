char greet[] = "HELLO";
char buf[20];
int len(char *s)
{
    int n;
    n = 0;
    while (*s++) n++;
    return n;
}
void copy(char *d, char *s)
{
    while (*s) *d++ = *s++;
    *d = '\0';
}
void sp() { putchar(' '); }
int main()
{
    char *p, c;
    char loc[8] = "ABCDEFG";
    int i;
    puts(greet);
    printi(len(greet)); sp(); printi(len("")); sp(); printi(sizeof(buf)); putchar('\n');
    copy(buf, "WORLD, 12");
    puts(buf);
    buf[0] = 'Z';
    buf[5] += 1;
    putchar(buf[0]); putchar(buf[5]); putchar('\n');
    for (i = 0; i < 7; i++) putchar(loc[6 - i]);
    putchar('\n');
    p = loc + 2;
    putchar(*p); putchar(p[1]); putchar(*(p - 2)); putchar('\n');
    c = 'Q';
    p = &c;
    *p = 'R';
    putchar(c); sp();
    printi(p[0] == 'R'); putchar('\n');
    puts("LINE\nTWO");
    p = "0123456789";
    for (i = 0; i < 10; i += 3) putchar(p[i]);
    putchar('\n');
    return 0;
}
