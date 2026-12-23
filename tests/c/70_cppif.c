/* #if and #elif: expressions, defined, macros with parameters */
#define BIT(x) (1 << (x))
#define N 3
#define M (N * 2 + 1)
#define EMPTY
#define NAME foo
int main()
{
#if BIT(10) == 1024
    printf("a ");
#endif
#if M - 7
    printf("no ");
#elif defined(N) && !defined UNDEF
    printf("b ");
#else
    printf("no ");
#endif
#if UNDEF
    printf("no ");
#elif 0x1F == 31 && 017 == 15 && 'A' != 'B'
    printf("c ");
#elif 1
    printf("no ");
#endif
#ifdef N
#if N > 5
    printf("no ");
#elif N > 2 ? N < 4 : 0
    printf("d ");
#endif
#else
#if 1 / 0
#endif
    printf("no ");
#endif
#if -7 / 2 == -3 && -7 % 2 == -1 && (~0 & 0377) == 255 && (6 ^ 3) == 5 && (1 | 2 ^ 3 & 1) == 3
    printf("e ");
#endif
#ifndef N
#elif defined NAME
    printf("f ");
#else
    printf("no ");
#endif
#if 0
#elif 0
#else
    printf("g");
#endif
    putchar('\n');
    return 0;
}
