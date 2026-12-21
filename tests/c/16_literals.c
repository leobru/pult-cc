/* multi-character constants and the literal encodings */
int v[18];
int main() {
  int i;
  char s[] = "ЛБZ";
  v[0] = 'AB'; v[1] = 'ABCDEF' >> 40; v[2] = 'ABCDEF' & 0377;
  /*=A0*/
  v[3] = 'A'; v[4] = 'Б'; v[5] = '0'; v[6] = '\101'; v[7] = '\n';
  s[1] = 'Я';
  v[12] = '\0'; v[13] = "AB"[2]; v[14] = '\\'; v[15] = '\''; v[16] = '×'; v[17] = '÷';
  /*=A0*/
  v[8] = 'A'; v[9] = '+';
  /*=A1*/
  v[10] = 'A'; v[11] = s[0];
  for (i = 0; i < 18; i++) _( printi(v[i]); putchar(' '); _)
  printi(s[1]); printi(s[2]); putchar('\n');
}
