/* multi-character constants and the literal encodings */
int v[12];
int main() {
  int i;
  char s[] = "ЛБZ";
  v[0] = 'AB'; v[1] = 'ABCDEF' >> 40; v[2] = 'ABCDEF' & 0377;
  /*=A2*/
  v[3] = 'A'; v[4] = 'Б'; v[5] = '0'; v[6] = '\101'; v[7] = '\n';
  s[1] = 'Я';
  /*=A0*/
  v[8] = 'A'; v[9] = '+';
  /*=A1*/
  v[10] = 'A'; v[11] = s[0];
  for (i = 0; i < 12; i++) _( printi(v[i]); putchar(' '); _)
  printi(s[1]); printi(s[2]); putchar('\n');
}
