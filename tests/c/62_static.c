/* static locals: one word for all calls, cleared or set once at the start,
   seen by nested functions; static at file level changes nothing */
static int g = 3;
int count(void) { static int n; n++; return n; }
int next(void) { static int v = 10; v = v + g; return v; }
int nest(int k)
{
    static int calls = 100, last;
    static char name[] = "АБВГДЕЖЗИЙКЛМН";
    int in(int x) { calls++; return x + calls; }
    last = in(k);
    return last + name[1] + name[12];
}
int blk(void)
{
    int s;
    s = 0;
    { static int t = 5; t--; s = t; }
    { static int t[3]; t[1] += 2; s = s * 10 + t[1]; }
    return s;
}
static int arr[2];
int main()
{
    count(); count(); printi(count()); putchar(' ');
    next(); printi(next()); putchar(' ');
    nest(1); printi(nest(1)); putchar(' ');
    blk(); printi(blk()); putchar(' ');
    arr[1] = 4; printi(arr[1] + g); putchar('\n');
    return 0;
}
