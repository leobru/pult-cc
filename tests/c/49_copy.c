/* two open files share page 33: copying НОВ (this source) into ДАН with
   getc and putc alternating, 20 times over (some 9000 characters), so
   that ДАН passes its first zone, and page 33 changes hands at every
   character, a written zone going out and coming back; then
   ДАН and НОВ are read side by side and compared */
int main()
{
    FILE *src, *dst;
    int c, d, pass, n, lines, diff;
    dst = fopen("дан", "w");
    n = 0;
    for (pass = 0; pass < 20; pass++) {
        src = fopen("нов", "r");
        while ((c = getc(src)) != EOF) {
            putc(c, dst);
            n++;
        }
        fclose(src);
    }
    fclose(dst);
    dst = fopen("дан", "r");
    lines = diff = 0;
    for (pass = 0; pass < 20; pass++) {
        src = fopen("нов", "r");
        while ((c = getc(src)) != EOF) {
            d = getc(dst);
            if (c != d) diff++;
            if (c == '\n') lines++;
        }
        fclose(src);
    }
    printf("%d %d %d %d\n", n > 6144 && n < 12288, lines * 6 > n / 10, diff, getc(dst));
    fclose(dst);
}
