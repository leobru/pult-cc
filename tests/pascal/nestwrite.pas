_program nestwrite;
% Integer output from nested procedures: АДСИС's ПЕЧАТЬ_INTEGER works in
% М3 and must give it back, since М3 and М4 are the display of the levels
% that called it
_var g:integer;
_proced a(x:integer);
_var ax:integer;
  _proced b(y:integer);
  _var by:integer;
    _proced c(z:integer);
    _var cz:integer;
    _(
      cz := z*10;
      write(cz:0, ' ');
      write(ax:0, ' ', by:0, ' ', cz:0, ' ');
      g := g+ax+by+cz
    _);
  _(
    by := y*100;
    write(by:0, ' ');
    c(y+1);
    write(ax:0, ' ', by:0, ' ');
    g := g+by
  _);
_(
  ax := x*1000;
  write(ax:0, ' ');
  b(x+1);
  write(ax:0, ' ');
  g := g+ax
_);
_(
  g := 0;
  a(1);
  writeln(g:0);
_).
