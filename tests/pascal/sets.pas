(*=p-,t-*)_program sets;
_var s: _set _of 0..47; i: integer;
_begin
  s := [1, 3, 5, 10..12, 47];
  _for i := 0 _to 47 _do _if i _in s _then write(i:3);
  writeln
_end.
