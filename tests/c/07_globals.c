typedef int num;
num counter = 40;
char letter = 'Q';
int big = 1 + 2 * 3;
void bump() { counter++; }
int main()
{
    num i = 2;
    bump(); bump();
    printi(counter + i); putchar(' ');
    putchar(letter); putchar(' ');
    printi(big); putchar('\n');
    puts("HELLO, WORLD");
    return 0;
}
