int x;
#define A 1
#ifdef B
#if B > 1
#elif x
#endif
#else
#if A > 0
#elif 1 / 0
#else
#elif A
#endif
#endif
int main() { return 0; }
