/* the compiler's errors after the preprocessor: lines and files */
#define TWO(a, \
            b) a + \
               b
#ifdef NOSUCH
  one
  two
#endif
int a = nosuc1;
#include "bad.h"
int b = nosuc2;
int main()
{
    a = TWO(1,
            2);
    a = nosuc3;       /* line 16 */ /* and
    more */ a = nosuc4;
    return 0;
}
