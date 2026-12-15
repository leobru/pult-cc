/* Bit fields, as pas2c's: from the high end of a word down, a field that
   does not fit starts the next word, an ordinary member its own word */
struct msb { unsigned a : 6, b : 18, c : 16; char tail; };
union view { struct msb r; int w[2]; };
struct mix { char before; int bits : 6; int more : 40; char after; };
struct gap { int x : 3; int : 5; int y : 4; int : 0; int z : 2; };
union small { int bits : 6; int w; };
struct node { int tag : 4, len : 12; struct node *nxt; };
union view v;
struct node ns[3];
int main() {
  struct mix m; struct gap g; union small u; struct node *p; int i, k;
  printi(sizeof(struct msb)); printi(sizeof(struct mix)); printi(sizeof(struct gap));
  printi(sizeof(union small)); putchar(' ');
  v.w[0] = 0; v.r.a = 1; printi(v.w[0] >> 42 == 1); putchar(' ');
  v.w[0] = 0; v.r.c = 1; printi(v.w[0] == 1 << 8); putchar(' ');
  v.r.a = 63; v.r.b = 9; v.r.c = 7; v.r.tail = 'Z';
  printi(v.r.a); putchar(' '); printi(v.r.b); putchar(' '); printi(v.r.c); putchar(v.r.tail);
  putchar('\n');
  m.before = 'A'; m.bits = 63; m.more = 12345; m.after = 'B';
  putchar(m.before); printi(m.bits); printi(m.more); putchar(m.after); putchar(' ');
  m.bits = 70; printi(m.bits); printi(k = (m.bits = 71)); printi(m.more); putchar(' ');
  g.x = 5; g.y = 9; g.z = 3; printi(g.x * 100 + g.y * 10 + g.z); putchar(' ');
  u.w = 0; u.bits = 1; printi(u.w >> 42 == 1); putchar('\n');
  for (i = 0; i < 3; i++) { ns[i].tag = i + 1; ns[i].len = 100 * i; ns[i].nxt = &ns[i]; }
  p = &ns[2]; p->len += 5; p->tag++;
  k = (ns[1].len = 4095) + 1;
  for (i = 0; i < 3; i++) { printi(ns[i].tag); printi(ns[i].len); putchar(' '); }
  printi(k); putchar(' ');
  printi(ns[2].nxt->len); putchar('\n');
}
