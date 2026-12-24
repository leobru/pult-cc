(*=p-,t-*)_program a;
_var i: integer;
_begin
  i := 3;
  _select
  i = 1: write(1:3);
  i = 3: write(3:3);
  i # 2: write(0:3)
  _end
_end.
