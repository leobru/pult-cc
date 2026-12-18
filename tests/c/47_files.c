/* files through the СИ runtime: the archive file ДАН (2 zones, made for
   the test) is written, more than a zone, and read back; the source itself
   is the archive file НОВ; a missing name gives NULL */
int main()
{
    FILE *f, *g;
    int c, n, lines, sum;
    f = fopen("дан", "w");
    fprintf(f, "first %d %s%4d\n", 12, "line", 7);
    for (n = 0; n < 7000; n++) {
        putc('0' + n % 10, f);
        if (n % 70 == 69) putc('\n', f);
    }
    fprintf(f, "last\n");
    fclose(f);
    f = fopen("дан", "r");
    while ((c = getc(f)) != '\n') putchar(c);
    putchar(' ');
    n = lines = sum = 0;
    while ((c = getc(f)) != EOF) {
        n++;
        if (c == '\n') lines++; else sum = sum + c;
    }
    printf("%d %d %d %d\n", n, lines, sum, getc(f));
    fclose(f);
    g = fopen("нов", "r");
    n = 0;
    while ((c = fgetc(g)) != EOF) if (c == '\n') n++;
    fclose(g);
    printf("%d %d\n", n > 20, fopen("нет", "r") == 0);
}
