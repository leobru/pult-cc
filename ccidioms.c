/* ccidioms.c: functions of cc.c written in C idioms (chained assignments,
   ?:, ...), which tools/ccfix.py puts in place of tools/p2c.py's
   translation of the same function, at its indentation. Each starts with
   a marker line, a comment that opens with = and gives NAME and CRC (not
   part of the text): CRC is the CRC-32 of p2c's text of NAME (tools/
   ccfix.py --crc NAME), so that a change of NAME in cc.pas stops ccfix
   until this version follows it. cc.pas stays the master for the rest. */

/*= putSep 63b46c63 */
/* the text a (none if O: ГГ prints at least one character), then the
   separator after an instruction: = after a left half, , after a right
   one; a constant in each branch, so that putchar needs no '\n' test at
   run time */
void putSep(unsigned a)
{
  if (a != O)
    ГГ(a);
  prevOp = curLab = O;
  if (leftInsn) {
    leftInsn = 0;
    putchar('=');
  } else {
    leftInsn = 1;
    putchar(icomma);
  }
}

/*= dumpConst 15f3101b */
/* the constant pool from *an to *ak: octal words, no leading zeros, each
   with a comma; the digits are taken from the right into d until the word
   is 0 (>> on a word fills with zeros), then put from the left */
void dumpConst(int *an, int *ak)
{
  int *p, k, d[16];
  unsigned w;
  for (p = an; ; p++) {
    w = *p;
    k = 0;
    do {                                /* from the right */
      d[k] = w & 7;
      k++;
      w >>= 3;
    } while (w);
    do {                                /* put from the left */
      k--;
      putchar(d[k]);
    } while (k);
    putchar(icomma);
    if (p == ak)
      break;
  }
}

/*= getId 01197bfb */
/* a name: letters, digits and _, the first 6 kept; a _ before ( or ) is
   not the name's but the start of _( or _), whose code it leaves as the
   next character. _ (0132) is above the letters (040-0114), and what
   usually ends a name (space, ( ) = ;) below them, so only an end above
   0114 costs the test for _; a letter takes the two tests of the Pascal
   loop, and the goto spares it a jump. Unlike cc.pas's, it leaves the
   name's bucket to getT, which needs it only for a name (tools/ccfix.py) */
void getId(void)
{
  unsigned t = O;
  int i = 1;
  for (;;) {
    if (ich >= 040) {
      if (ich <= 0114)
        goto add;
      if (ich != undsc)
        break;
      ich = getchar();
      if (ich == oparen) {
        ich = obrace;
        break;
      }
      if (ich == cparen) {
        ich = cbrace;
        break;
      }
      if (i < 7) {
        i++;
        t = (t << 8) | undsc;
      }
      continue;
    }
    if (ich >= 10)
      break;
  add:
    if (i < 7) {
      i++;
      t = (t << 8) | ich;
    }
    ich = getchar();
  }
  tok = t;
}

/*= trim 411e34e3 */
/* the names made since mark leave the chains of table, which is in a
   register: table[pg.v2D] is ИК pg.v2D; r СЧ */
void trim(register struct ident **table, struct ident *mark)
{
  for (pg.v2D = 0; pg.v2D <= 127; pg.v2D++) {
    pg.obj2 = table[pg.v2D];
    if (pg.obj2 != 0 && pg.obj2 >= mark) {
      do                                /* few chains have a new head */
        pg.obj2 = pg.obj2->nxt;
      while (pg.obj2 != 0 && pg.obj2 >= mark);
      table[pg.v2D] = pg.obj2;
    }
  }
}
