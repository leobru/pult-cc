(*=p-,t-*)_program packtest;
_var
  b: _packed _array [0..47] _of boolean;
  c: _packed _array [0..5] _of char;
_begin
  b[0] := true; b[1] := false; b[46] := true; b[47] := false;
  _if b[0] _then write(1) _else write(0);
  _if b[1] _then write(1) _else write(0);
  _if b[46] _then write(1) _else write(0);
  _if b[47] _then write(1) _else write(0);
  writeln;
  c[0] := 'A'; c[1] := 'B'; c[5] := 'Z';
  write(c[0], c[1], c[5]);
  writeln
_end.
