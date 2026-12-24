(*=p-,t-*)_program a;
_var c: char; i: integer;
_begin
  c := 'A';
  _case c _of
  'A': i := 1;
  'B', 'C': i := 2
  _end;
  write(i:3)
_end.
