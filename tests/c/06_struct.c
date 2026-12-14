struct point { int x, y; };
typedef struct node { int val; struct node *next; } node;
typedef struct node Node2;
struct point org;
node n1, n2, n3;
int len(Node2 *p)
{
    int k;
    k = 0;
    while (p) { k++; p = p->next; }
    return k;
}
void sp() { putchar(' '); }
int main()
{
    struct point a, b, pts[3];
    node *p;
    int s;
    a.x = 3; a.y = 4;
    b = a;
    b.y += 10;
    printi(b.x); sp(); printi(b.y); sp(); printi(sizeof(Node2)); putchar('\n');
    pts[2].y = 7; pts[1] = b;
    printi(pts[2].y + pts[1].x); putchar('\n');
    n1.val = 1; n2.val = 2; n3.val = 3;
    n1.next = &n2; n2.next = &n3; n3.next = 0;
    s = 0;
    for (p = &n1; p != 0; p = p->next) s = s * 10 + p->val;
    printi(s); sp(); printi(len(&n1)); sp(); printi(n1.next->next->val); putchar('\n');
    org.x = -1;
    printi(org.x); putchar('\n');
    return 0;
}
