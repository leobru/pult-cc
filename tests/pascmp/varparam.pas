(*=p-,t-*)_program a;
_type r = _record x, y: integer _end; p = @r;
_var g: p; k: integer;
_procedure q(_var v: p; _var n: integer);
_(
  _if v # _nil _then n := v@.y;
  _while v@.x # 0 _do v@.x := v@.x - 1
_);
_(
  new(g); g@.x := 3; g@.y := 5;
  q(g, k);
  write(k:3)
_).
