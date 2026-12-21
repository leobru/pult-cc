int v;
enum { A = v, B };
int c = 'ABCDEFG';
/*=A2*/
int main() { switch (c) { case B: break; } }
