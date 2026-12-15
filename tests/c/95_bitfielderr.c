/* bit field errors */
struct a { int x : ; };
struct b { int *p : 3; };
struct c { int w : 41; };
struct d { int z : 0; };
struct e { int f : 4; } v;
int main() { int *q; q = &v.f; }
