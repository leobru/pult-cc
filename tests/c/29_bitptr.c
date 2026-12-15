/* A pointer bit field (:15). At shift 0 (the low bits of its word, placed
   there by the fields above it) -> and * are a bare ИК on the word, as
   pas2c; elsewhere the field is extracted first */
struct n { unsigned tag : 33; struct n *nxt : 15; };
struct m { struct m *up : 15; int val : 20; };
struct n ns[4];
struct m ms[3];
int main() {
  struct n *p; struct m *q; int i, s;
  for (i = 0; i < 4; i++) { ns[i].tag = 100 + i; ns[i].nxt = i < 3 ? &ns[i + 1] : 0; }
  s = 0;
  for (p = &ns[0]; p; p = p->nxt) s = s * 10 + p->tag % 10;
  printi(s); putchar(' ');
  printi(ns[0].nxt->nxt->tag); putchar(' ');
  printi((*ns[1].nxt).tag); putchar(' ');
  ns[2].nxt->tag = 7; printi(ns[3].tag); putchar(' ');
  for (i = 0; i < 3; i++) { ms[i].val = i * 11; ms[i].up = i ? &ms[i - 1] : 0; }
  q = &ms[2]; s = 0;
  while (q) { s = s * 100 + q->val; q = q->up; }
  printi(s); putchar(' ');
  printi(ms[2].up->up->val + ms[1].up->val); putchar('\n');
}
