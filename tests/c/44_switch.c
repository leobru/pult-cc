/* switch: the value stays in A up to the dispatch; a dense switch indexes
   a table of one jump a word after checking the range, a sparse one
   compares with each case; values outside go to default or past the end */
int calls;
int f(int x) { calls++; return x * 2; }
int dense(int v)
{
    switch (v) {
    case -2: return 10;
    case -1: return 11;
    case 0: return 12;
    case 1:
    case 2: return 13;
    case 4: return 14;
    case 5: return 15;
    default: return 99;
    }
}
int nodef(int v)
{
    int r = 0;
    switch (v) { case 3: r = 1; break; case 4: r = 2; break; case 5: r = 3; case 6: r = r + 10; }
    return r;
}
int sparse(int v)
{
    switch (v) { case 1: return 1; case 1000: return 2; case -500: return 3; default: return 4; }
}
int main()
{
    int i, n;
    char c;
    for (i = -4; i <= 7; i++) printi(dense(i) % 10);
    putchar(' ');
    for (i = 2; i <= 7; i++) printi(nodef(i));
    putchar(' ');
    printi(sparse(1)); printi(sparse(1000)); printi(sparse(-500)); printi(sparse(7));
    putchar(' ');
    n = 0;
    for (i = 0; i < 4; i++)
        switch (f(i)) { case 0: n = n + 1; break; case 2: n = n + 10; break; case 6: n = n + 100; }
    printi(n); printi(calls); putchar(' ');
    c = 'b';
    switch (c) { case 'a': n = 1; break; case 'b': n = 2; break; case 'c': n = 3; break; }
    printi(n); putchar(' ');
    n = 0;
    for (i = 0; i < 3; i++)
        switch (i) {
        case 0: n = n + 1; break;
        case 1:
            switch (n) { case 1: n = n + 20; break; case 2: n = n + 30; break; }
            break;
        case 2: n = n + 300;
        }
    printi(n); putchar(' ');
    switch (n) { }
    switch (n) { default: n = 5; }
    printi(n); putchar('\n');
    return 0;
}
