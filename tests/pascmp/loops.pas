(*=p-,t-*)_program a;
_var i: integer;
_begin
  i := 3;
  _if i _in [1, 3, 5] _then write(1:3);
  _while i > 0 _do i := i - 1;
  _repeat i := i + 1 _until i = 5
_end.
