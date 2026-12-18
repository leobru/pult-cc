/* ccidioms.c: functions of cc.c written in C idioms (chained assignments,
   ?:, ...), which tools/ccfix.py puts in place of tools/p2c.py's
   translation of the same function, at its indentation. Each starts with
   a marker line, a comment that opens with = and gives NAME and CRC (not
   part of the text): CRC is the CRC-32 of p2c's text of NAME (tools/
   ccfix.py --crc NAME), so that a change of NAME in cc.pas stops ccfix
   until this version follows it. cc.pas stays the master for the rest. */

/*= putSep 65cc7ed6 */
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
