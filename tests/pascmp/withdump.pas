(*=p-,t-*)_program a;
_type inst = _record nxt:pInst; au:integer; m, op, a:alfa _end;
 pInst = @inst;
_var g: pInst; cnt: integer;
_procedure dump(K:pInst);
_var W:alfa; N:pInst; _(
 _if K = _nil _then exit;
 _with K@ _do _if nxt # _nil _then _(
   _if (op = 'СЧ') & (nxt@.m = '17') _then _(
     op := 'ЗЧ';
     N := nxt;
     nxt := nxt@.nxt;
   _);
   dump(nxt);
 _);
 cnt := cnt+1
_);
_(
  new(g); g@.nxt := _nil; g@.op := 'СЧ';
  cnt := 0;
  dump(g);
  write(cnt:3)
_).
