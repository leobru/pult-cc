/* the integer writer (АДСИС's INTEGER, rewritten in СИАДС): powers of 10
   and of 2 and their neighbours up to 2^40-1, both signs, widths 0, 5 and
   16, through printf and through printi (OWI); a call to the runtime
   makes the program load СИАДС */
int main()
{
    int p, k, d, v;
    p = 1;
    for (k = 0; k < 13; k++) {
        for (d = -1; d <= 1; d++) {
            v = p + d;
            printf("%d %5d %16d|", v, -v, v);
            printi(-v);
            putchar('\n');
        }
        p = p * 10;
    }
    p = 1;
    for (k = 0; k < 40; k++) {
        printf("%d %16d %d %d\n", p, -p, p - 1 + p, 1 - p - p);
        p = p * 2;
    }
}
