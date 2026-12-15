int g;
int sq(int x) { return x * x; }
void sp() { putchar(' '); }
int main()
{
    int a, b;
    a = 7; b = 2;
    printi(a + b); sp(); printi(a - b); sp(); printi(a * b); sp();
    printi(a / b); sp(); printi(a % b); sp();
    printi(-a / b); sp(); printi(-a % b); sp();
    printi(a / -b); sp(); printi(a % -b); putchar('\n');
    g = sq(5) + 1;
    printi(g); putchar('\n');
    printi(a & 3); sp(); printi(a | 8); sp(); printi(a ^ 5); sp();
    printi(~a & 0777); sp(); printi(a << 3); sp(); printi(a >> 1); sp();
    printi(-1 << 1); sp(); printi(b << a); putchar('\n');
    printi(-3 * 4); sp(); printi(3 * -4); sp(); printi(1000000 * 1000); putchar('\n');
    return 0;
}
