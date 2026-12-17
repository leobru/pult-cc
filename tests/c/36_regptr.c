/* a register pointer assigned or stepped: its register follows (as ccom's
   p = e, p++), in statements and expressions, before and after calls */
struct s { int a, b; };
struct s x, y, arr[4];
int id(int v) { return v; }
int main() {
  struct s *q;
  int n;
  arr[0].a = 10; arr[1].a = 11; arr[2].a = 12; arr[3].a = 13; x.a = 1; y.a = 2;
  _(
    register struct s *p = &x;
    printi(p->a); putchar(' ');
    p = &y; printi(p->a); putchar(' ');
    p = arr; p++; printi(p->a); putchar(' ');
    p += 1; printi(p->a); putchar(' ');
    --p; printi(p->a); putchar(' ');
    q = p++; printi(q->a); printi(p->a); putchar(' ');
    q = ++p; printi(q->a); printi(p->a); putchar(' ');
    q = (p = &x); printi(p->a); putchar(' ');
    p = arr; n = id(3); p += n - 1; printi(p->a); putchar(' ');
    p -= 2; printi(id(p->a)); printi((*p).a); printi(p[1].a);
  _)
  putchar('\n');
  return 0;
}
