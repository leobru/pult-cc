int main()
{
    int i, s;
    s = 0;
    for (i = 1; i <= 10; i++)
        s += i;
    printi(s); putchar('\n');
    i = 0;
    while (1) {
        i++;
        if (i == 3) continue;
        if (i > 5) break;
        printi(i);
    }
    putchar('\n');
    i = 10;
    do { printi(i); i -= 3; } while (i > 0);
    putchar('\n');
    for (i = 0; i < 6; i++) {
        if (i < 2 || i > 4) putchar('x');
        else if (!(i == 3) && i != 0) putchar('y');
        else putchar('z');
    }
    putchar('\n');
    for (i = 0; i < 5; i++) {
        switch (i) {
        case 0: putchar('a');
        case 1: putchar('b'); break;
        case 3: putchar('c'); break;
        default: putchar('d');
        }
    }
    putchar('\n');
    printi(3 < 4); printi(4 < 3); printi(i != 5); printi(!i); putchar('\n');
    return 0;
}
