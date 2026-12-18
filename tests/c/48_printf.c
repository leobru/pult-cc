/* printf of the СИ runtime, after pas2c's printf.madlen: %d %o %c %s %e
   %f %%, a width or *, a precision for %e, a leading 0 for %o, l and h
   ignored, an unknown conversion printed with its %; register pointers
   (М5..М7) live across the calls */
struct pt { int x, y; };
int show(register struct pt *p, register struct pt *q)
{
    printf("%d %d ", p->x, q->y);
    printf("%e ", 2.5);
    printf("%d %d\n", p->y, q->x);
}
int main()
{
    int i, big;
    struct pt a, b;
    big = 1099511627775;                        /* 2^40 - 1 */
    printf("hello %d|%5d|%d|%2d|%ld|%*d|%hd\n", 42, 42, -7, 12345, 6, 4, 3, 9);
    printf("%o %c%c %s|%6s|%%|%3c|%s|%2s|\n", 8, 'O', 'K', "str", "ab", 'x', "", "long");
    printf("%d %d %d %d %d\n", 0, 10, 999999999999, big, -big);
    printf("%o %o %08o %5o|%3o|%o\n", -1, 0, 511, 8, 4095, big);
    for (i = 0; i < 3; i++)
        printf("%d%c", i * 100, i < 2 ? ' ' : '\n');
    printf("%q%d %e|%12.2e\n", 5, -1.0, 2.5);
    printf("%f|%.0e|%3e\n", 100.0, 7.0, 0.5);
    a.x = 1; a.y = 2; b.x = 3; b.y = 4;
    show(&a, &b);
}
