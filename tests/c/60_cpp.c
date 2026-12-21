/*=L*/
#include <stdio.h>
#include "defs.h"
#define SIX 6
#define NEG -1
#define ADD(a, b) ((a) + (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define OBJ (3)
#define TWICE(x) x x
#define NOARG() 77
#define PING PONG
#define PONG PING
#define LONG(x) \
    x + \
    x                       /* a comment
                               over two lines */
#define LOOP(i, n) for (i = 0; i < n; i++) {
#define END }
#define SP putchar(' ')
#define STR "SIX, ADD(1, 2) \" SIX"
#define CALL ADD
int SELF, PING, PONG;
int f(int x) { return x * 2; }
#define f(x) (f(x) + 1)
int ADD;
#define SELF (SELF + 1)
int main()
{
    int i, x = 5;
    printf("%d %d %d ", SIX, ADD(SIX, 2), ADD(ADD(1, 2), ADD(3, 4)));
    printf("%d %d ", MAX(MAX(1, 9), 4), MAX(3, MAX(MAX(2, 8), 1)));
    printf("%d %d %d ", - NEG, x-NEG, OBJ * 2);
    printf("%s SIX %c\n", STR, 'SIX' == 'six' ? 'Y' : 'N');
    ADD = 3;  PING = 10; PONG = 11;
    printf("%d %d %d %d ", ADD, SELF, PING, PONG);
    printf("%d %d %d ", f(3), f(f(1)), NOARG());
    printf("%d %d\n", CALL(20, 3), ADD
           (4,
            5));
    LOOP(i, 3) TWICE(printf("%d", i);) END SP;
    printf("%d %d %d\n", LONG(7), D3(1), SIXTEE);
#ifdef SIX
#ifndef SIX
    bad " /* " /* here
#   ifdef x */ bad
#if anything goes
#else
#endif
    bad;
#else
    printf("A");
#endif
#else
    bad;
#ifdef SIX
    bad;
#endif
#endif
#undef SIX
#undef NOSUCH
#ifdef SIX
    bad;
#else
    printf("B");
#endif
#ifndef D2DEF
    bad;
#endif
#define SIX 7
    printf("%d %d", SIX, ADD((SIX, 1), ')' == ')'));   /* a, b in parentheses */
    /* one */ printf(" %d", /* two
    lines */ SIX);
    putchar('\n');
    return 0;
}
