/* ccidioms.c: functions of cc.c written in C idioms (chained assignments,
   ?:, ...), which tools/ccfix.py puts in place of tools/p2c.py's
   translation of the same function, at its indentation. Each starts with
   a marker line, a comment that opens with = and gives NAME and CRC (not
   part of the text): CRC is the CRC-32 of p2c's text of NAME (tools/
   ccfix.py --crc NAME), so that a change of NAME in cc.pas stops ccfix
   until this version follows it. cc.pas stays the master for the rest. */

/*= putSep 39e3774b */
/* the separator after an instruction: = after a left half, , after a
   right one; a constant in each branch, so that putchar needs no '\n' test
   at run time */
void putSep(void)
{
  prevOp = curLab = O;
  if (leftInsn) {
    leftInsn = 0;
    putchar(ieq);
  } else {
    leftInsn = 1;
    putchar(icomma);
  }
}

/*= dumpConst 15f3101b */
/* the constant pool from *an to *ak: octal words, no leading zeros, each
   with a comma; the leading zero digits are skipped first, then each
   digit is the word's top three bits (>> on a word fills with zeros) */
void dumpConst(int *an, int *ak)
{
  int *p, k;
  unsigned w;                           /* << on a word must keep all bits */
  for (p = an; ; p++) {
    w = *p;
    for (k = 15; k && !(w >> 45); k--)
      w <<= 3;
    for (;;) {
      putchar(w >> 45);
      if (!k)
        break;
      w <<= 3;
      k--;
    }
    putchar(icomma);
    if (p == ak)
      break;
  }
}
