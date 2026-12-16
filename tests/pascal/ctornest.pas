(*=p-,t-,m-,c-*)_program ctornest;
% A record constructor whose element is a call nested in a call's argument:
% correct while the called functions run no constructor of their own, which
% would reload М11, the target's address (AGENTS.md)
_type
  node = _record a, b: integer; p: pnode _end;
  pnode = @node;
  expr = _record k, o, r: integer; ty: pnode; nx: pnode; iv: integer _end;
_var g: expr;
_proced run;
_var e: expr;
_function inner(v: integer): pnode;
_var q: pnode;
_( new(q); q@.a := v; q@.b := 1; q@.p := _nil; inner := q _);
_function outer(t: pnode): pnode;
_var q: pnode;
_( new(q); q@.a := t@.a + 100; q@.b := 2; q@.p := t; outer := q _);
_proced fill(v: integer; _var e: expr);
_( e := [3, 0, 0, outer(inner(v)), _nil, 0] _);
_(
  fill(7, e);
  writeln(e.k:0, ' ', e.ty@.a:0, ' ', e.ty@.p@.a:0, ' ', e.iv:0);
  g := [3, 0, 0, outer(inner(8)), _nil, 0];
  writeln(g.k:0, ' ', g.ty@.a:0, ' ', g.ty@.p@.a:0, ' ', g.iv:0)
_);
_( run _).
