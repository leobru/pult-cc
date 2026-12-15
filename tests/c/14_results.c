/* function results come back in A */
int a[4];
char s[] = "XYZ";
int sq(int x) { return x * x; }
char at(char *p, int i) { return p[i]; }
int *elt(int i) { return &a[i]; }
int add3(int x, int y, int z) { return x + y + z; }
void nothing(int x) { a[0] = x; }
int fact(int n) { if (n < 2) return 1; return n * fact(n - 1); }

int main()
{
    int i, j;
    i = 3; j = 4;
    printi(i * j + sq(5)); putchar(' ');
    printi(sq(i) - sq(j)); putchar(' ');
    printi(add3(sq(1), sq(2), add3(1, 2, sq(3)))); putchar(' ');
    printi((i + j) * (sq(2) + fact(5))); putchar('\n');
    putchar(at(s, 1)); putchar(at("ABC", 2)); putchar(' ');
    *elt(2) = 77; printi(a[2]); putchar(' ');
    printi(*elt(2) + 1); putchar(' ');
    nothing(5); printi(a[0]); putchar(' ');
    printi(fact(10) / fact(8)); putchar('\n');
    return 0;
}
