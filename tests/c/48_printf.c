/* printf of the СИ runtime: %d %o %c %s %%, a width, - and 0 */
int main()
{
    int i, big;
    big = 1099511627775;                        /* 2^40 - 1 */
    printf("hello %d|%5d|%-5d|%05d|%d|%2d\n", 42, 42, 42, -42, -7, 12345);
    printf("%o %c%c %s|%6s|%-6s|%%|%3c|%s|\n", 8, 'O', 'K', "str", "ab", "cd", 'x', "");
    printf("%d %d %d %d %d\n", 0, 10, 999999999999, big, -big);
    printf("%o %o %08o\n", -1, 0, 511);
    for (i = 0; i < 3; i++)
        printf("%d%c", i * 100, i < 2 ? ' ' : '\n');
    printf("%q%d\n", 5);
}
