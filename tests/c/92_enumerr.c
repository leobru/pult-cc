int v;
enum { A = v, B };
int c = 'ABCDEFG';
/*=A5*/
int main() { switch (c) { case B: break; } }
