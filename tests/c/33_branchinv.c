/* branch inversion: the last term of || and && jumps on the opposite
   condition instead of over a ПБ, and if (c) break/continue/goto jumps
   straight to the target; every combination */
int a, b, c;
int r;
void early(int v) { r = 0; if (v) return; r = 2; }
int nest(int v) { int in(int w) { r = 0; if (w) return 1; if (!w) return; return 3; } in(v); return r; }
int main() {
  int i, j, n;
  for (i = 0; i < 8; i++) {
    a = i / 4; b = i / 2 % 2; c = i % 2;
    if (a || b) putchar('1'); else putchar('0');
    printi((a || b) ? 7 : 3);
    n = 0; for (;;) { if (a || b) break; else n = 4; n++; break; } printi(n);
    n = 0; for (j = 0; j < 1; j++) { if (a || b) continue; n = 6; } printi(n);
    n = 0; if (a || b) goto L0; n = 9; L0: printi(n);
    if (a && b) putchar('1'); else putchar('0');
    printi((a && b) ? 7 : 3);
    n = 0; for (;;) { if (a && b) break; else n = 4; n++; break; } printi(n);
    n = 0; for (j = 0; j < 1; j++) { if (a && b) continue; n = 6; } printi(n);
    n = 0; if (a && b) goto L1; n = 9; L1: printi(n);
    if (a || b || c) putchar('1'); else putchar('0');
    printi((a || b || c) ? 7 : 3);
    n = 0; for (;;) { if (a || b || c) break; else n = 4; n++; break; } printi(n);
    n = 0; for (j = 0; j < 1; j++) { if (a || b || c) continue; n = 6; } printi(n);
    n = 0; if (a || b || c) goto L2; n = 9; L2: printi(n);
    if (a && b && c) putchar('1'); else putchar('0');
    printi((a && b && c) ? 7 : 3);
    n = 0; for (;;) { if (a && b && c) break; else n = 4; n++; break; } printi(n);
    n = 0; for (j = 0; j < 1; j++) { if (a && b && c) continue; n = 6; } printi(n);
    n = 0; if (a && b && c) goto L3; n = 9; L3: printi(n);
    if ((a || b) && c) putchar('1'); else putchar('0');
    printi(((a || b) && c) ? 7 : 3);
    n = 0; for (;;) { if ((a || b) && c) break; else n = 4; n++; break; } printi(n);
    n = 0; for (j = 0; j < 1; j++) { if ((a || b) && c) continue; n = 6; } printi(n);
    n = 0; if ((a || b) && c) goto L4; n = 9; L4: printi(n);
    if (a || (b && c)) putchar('1'); else putchar('0');
    printi((a || (b && c)) ? 7 : 3);
    n = 0; for (;;) { if (a || (b && c)) break; else n = 4; n++; break; } printi(n);
    n = 0; for (j = 0; j < 1; j++) { if (a || (b && c)) continue; n = 6; } printi(n);
    n = 0; if (a || (b && c)) goto L5; n = 9; L5: printi(n);
    if (!(a || b)) putchar('1'); else putchar('0');
    printi((!(a || b)) ? 7 : 3);
    n = 0; for (;;) { if (!(a || b)) break; else n = 4; n++; break; } printi(n);
    n = 0; for (j = 0; j < 1; j++) { if (!(a || b)) continue; n = 6; } printi(n);
    n = 0; if (!(a || b)) goto L6; n = 9; L6: printi(n);
    if (!(a && b) || c) putchar('1'); else putchar('0');
    printi((!(a && b) || c) ? 7 : 3);
    n = 0; for (;;) { if (!(a && b) || c) break; else n = 4; n++; break; } printi(n);
    n = 0; for (j = 0; j < 1; j++) { if (!(a && b) || c) continue; n = 6; } printi(n);
    n = 0; if (!(a && b) || c) goto L7; n = 9; L7: printi(n);
    if (!a && !b) putchar('1'); else putchar('0');
    printi((!a && !b) ? 7 : 3);
    n = 0; for (;;) { if (!a && !b) break; else n = 4; n++; break; } printi(n);
    n = 0; for (j = 0; j < 1; j++) { if (!a && !b) continue; n = 6; } printi(n);
    n = 0; if (!a && !b) goto L8; n = 9; L8: printi(n);
    if (a < b || b < c) putchar('1'); else putchar('0');
    printi((a < b || b < c) ? 7 : 3);
    n = 0; for (;;) { if (a < b || b < c) break; else n = 4; n++; break; } printi(n);
    n = 0; for (j = 0; j < 1; j++) { if (a < b || b < c) continue; n = 6; } printi(n);
    n = 0; if (a < b || b < c) goto L9; n = 9; L9: printi(n);
    if (!(a == b) && c) putchar('1'); else putchar('0');
    printi((!(a == b) && c) ? 7 : 3);
    n = 0; for (;;) { if (!(a == b) && c) break; else n = 4; n++; break; } printi(n);
    n = 0; for (j = 0; j < 1; j++) { if (!(a == b) && c) continue; n = 6; } printi(n);
    n = 0; if (!(a == b) && c) goto L10; n = 9; L10: printi(n);
    early(a || b); printi(r); printi(nest(b && c));
    putchar('\n');
  }
  return 0;
}
