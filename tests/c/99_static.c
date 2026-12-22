int g;
int f(int a)
{
    static int x = a;           /* not a constant */
    static int y[2] = 1;        /* an array */
    static int z = 2 * 3 + 1;
    return x + y[0] + z;
}
int main() { return f(1); }
