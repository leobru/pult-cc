(*=p-,t-,m-,c-,k8*)_program compil;
_label 27721;
_const sp=' ';                  % ≡ escapes a character, a la CDC 6600
T=true;F=false;O='0';
all1=7777777777777777T;            % every bit of the word, as pas2c's all1 = ~0
label='label';for='for';while='while';do='do';if='if';else='else';goto='goto';
in='in';case='case';end='end';
% C keywords, truncated to 6 characters like every identifier
kregis='regist';kstati='static';kint='int';kchar='char';kvoid='void';kstruc='struct';ktyped='typede';kret='return';
kbreak='break';kcont='contin';kswit='switch';kdefau='defaul';ksizeo='sizeof';
kenum='enum';kasm='asm';kunion='union';kunsig='unsign';kfloat='float';kdoubl='double';
% token codes kept in prev for the multi-character operators and the braces
% (the braces below ≡200, which skipB passes: getId leaves them as input@)
obrace='≡160';cbrace='≡161';oEQ='≡243';oNE='≡244';oANDL='≡245';oORL='≡246';
oINC='≡247';oDEC='≡250';oSHL='≡251';oSHR='≡252';oARROW='≡253';oASG='≡254';
eofc='≡172';dquote='≡134';amp='≡121';bar='≡120';
caret='≡115';percnt='≡126';undsc='_';hatch='#';chn='n';chL='L';chA='A';chK='K';chP='P';
(*=a0*)
icomma=',';icolon=':';
rtMk='*R';                                      % lbl of the runtime's functions
(*=a1*)auANY=0;auINT=1;auSETINT=2;auFL=3;
vaF=64;                                         % args of a function with ...: the named ones + vaF
_type
bitset=_set _of 0..47;
letter = 'a'..'z';
int=integer;bool=boolean;
word=_record _case int _of
0:(a:alfa);
1:(b:bitset);
3:(i:int);
6:(id:idptr);
8:(r:real)
_end;
 typchain = _record
    nxt:@typchain;
    t1,t2:idptr
 _end;
 class = (cType, cConst, cVar, cFun, cField);
 kind = (kSc, kRng, kPtr, kSet, kArr, kRec, kFile, kAlias, kFun);   % kFun: bas is a signature
%
% For variable size record allocation, a hack "new(ptr; up_to_field)" is used.
%
 ident = _record
    nm, lev:alfa;
    nxt:idptr;                                                  % next in hash
    bas:idptr;                                                  % std proc/func: index
                                                                % scalar: list of enums
    _case cl:class _of
    cType:(sz:int;                                              % type: size in words
      _case k:kind _of                                          % type kind
      kRng: (lo, hi: int);                                      % range: bounds
      kSc: (max: int;                                           % scalar: maxval
            lstoff: alfa);                                      % offset of enum names
      kArr: (rng:idptr;                                         % array: range(s) list
             eszoff:alfa);                                      % offset of elt size constant
      kFile:(pck:int)                                           % file: packed flag
    );
    cVar:(vty:idptr;                                            % variable: type
    off:alfa);                                                   % offset within frame
    cConst:(eoff:alfa;                                          % offset in constants
    ety:idptr;                                                  % enum: type (unused)
    nxtelt:idptr);                                              % next contained object
    cField:(fld5, fld6, fld7, fld8:idptr);
    cFun:(fty:idptr;                                            % proc/func: return type
    alist:idptr;                                                % arg list
    lbl, orignm:alfa;                                           % autocode label, orig name
    args:int;                                                   % arg count
    chain:idptr;                                                % siblings
    desc:alfa;                                                  % unused: records end at chain
    setup:idptr)
 _end;
 idptr = @ident;
 ekind = (ekCONST, ek1, ek2, ek3);
 expr = _record ek:ekind; off, reg:alfa; ty:idptr; in:pInst; inv: int _end;
 aumode = int;
 inst = _record nxt:pInst; au:aumode; m, op, a:alfa _end;
 pInst = @inst;
 tkind = (tk0, tkIdent, tkWord, tkInt, tkStr, tkReal, tkChar, tkField);
_var
   errcnt, maxerr, nLex, lineNum, hash, ival, poolIdx,
   strLen, poolStart, poolAddr, modeK, reqAU, curAU:int;
   modeP:int;                                   % /*=Pn*/: switch tables of more than n entries packed; -1 none
   XTA, tok, level, curOff, curLab, basReg, brkLab, contLab:alfa;
   contU:bool;                                  % a continue has jumped to contLab
   endl, seqGOST, seqITM, prev, asgOp: char;
   tokKind:tkind;
   lookup:int; cv:word;
   % #12 NAME in the preprocessor's text: the next line is line 12 of the
   % included file NAME (O: of the source itself)
   ppDone:bool; fileNm:alfa;
   sjUse, ljUse:bool;                           % setjmp, longjmp: SJ, LJ wanted
   rtUse:bool;                                  % the СИ runtime is called: Z1 loads it
   tmpUse:bool;                                 % tmpfile is called: the start-up calls СПТ
   fileUse:bool;                                % fopen or tmpfile: the start-up makes the FILEs
   rval:real;                                   % the value of a tkReal
   % the register variables of the blocks open in the current function, as
   % ccom: a pointer to words (isWPtr) is pinned in the register ord(bas),
   % M(level+1) and up (else bas is NIL), and its frame word is the spill
   % slot; pinR counts pinned. The current function's are pinV[pinB+1..
   % pinN]; those below are the enclosing functions'
   % pointer types made once, as ccom's getPtrType: ptrT[i] points to ptrB[i];
   % only types made at level 1, so that no function's rollup frees them
   ptrN:int; ptrB, ptrT:_array [1..48] _of idptr;
   pinN, pinR, pinB:int; pinV:_array [1..12] _of idptr; lastVar:idptr; lastInit:bool;
   % as ccom's lookDef: a definition looks at the names made since this mark
   scopeM:idptr;
   % ccom's peepholes: a call R ПВ f held back (holdA # O) until the next
   % write, so that a jump to T after it becomes R ПА T; ПБ f. prevOp: the
   % last instruction written, if dump or cmd(cGOTO) wrote it (else O): after
   % ПБ a jump is unreachable; after ЗЧ stM:stA (stA # O: not moved by an
   % ИА/ИК) a load of that cell is not needed, and stLog says whether the
   % instruction before the store left a logical omega. folOp: the next
   % instruction, passed down dump's recursion
   holdM, holdA, stM, stA, prevOp, folOp:alfa; stLog:bool;
   % C functions in order (L4225(0)): fnL the label, fnF level*8 + 4 (two
   % or more parameters) + k, the registers above its own it saves in frame
   % words 3..2+k (pinMx: the most pinned at once; 3 with asm), as ccom's
   % entry saves its pin registers. A function enters through Z<label> and
   % returns to X<label>, both defined after the helpers at the end (Э;),
   % which may be later than their use but not before what they name
   fnN, curFn:int; fnL:_array [1..300] _of alfa; fnF:_array [1..300] _of int;
   pinMx:int;
   % svU[i, k]: a function of level i saves k registers, so Zik is written
   svU:_array [2..7, 0..3] _of bool;
   % the formals declared register by the last params, as ccom's
   regP:_array [1..3] _of idptr; regPN:int;
   known, leftInsn, errSeen, modeC, modeL, modeM, silent, modeX: bool;
   curId, fwdProcList, curRec, ptrType, setType,
   boolType, intType, realType, charType, alfaType, mainId, ftoaId:idptr;
   gInit:pInst;
   bytes:bool;                                  % the byte helpers are needed
   % the globals' frame words, which static locals take too (gTop), and the
   % values the start-up stores in them: a string into gsZ chars, or a
   % constant (gsZ = 0); not types, which a static's function's heap held
   gTop:alfa;
   gsN:int; gsD, gsS: _array [1..32] _of alfa; gsZ: _array [1..32] _of int;
   % the cases of the switches being compiled, the innermost last (from
   % swBase+1), a nested function's above its parent's: not in programme's
   % frame, 400 words a level of the stack
   caseN:int;
   caseL: _array [1..200] _of alfa;             % static in stmt
   caseK: _array [1..200] _of int;              % static in stmt
   ivUns:bool;                                  % a tkInt with a bit above an int's 41: unsigned
   litEnc:int;                                  % literals: 0 ITM, 1 GOST
   labN, labB:int;                              % goto labels of the functions, those
                                                % of the innermost above labB:
   labNm: _array [1..32] _of alfa;              % name,
   labA: _array [1..32] _of alfa;               % static in labRef: autocode label,
   labD: _array [1..32] _of bool;               % defined
   exitLab:alfa;                                % the end of main, for exit()
   heapUse:bool;                                % malloc is called: a heap at start
   inv6, c48, cM48, c377, cHi:alfa;             % their constants in the pool
   rets: _array [3..8,1..6] _of alfa;
   extras: _array [1..17] _of alfa;
   idTable, idTabA: _array[0..127] _of idptr;
   pool: _array[1..4096] _of int;
   tchain:@typchain;
   elapsed:int;
(*=c+*)
_proced wrInt(i:int);
_(
  write(i:0)
_);
(*=c-*)_proced fatal(i:int);(*=c+*)
_(
 rewrite(output);
 _if i = 0 _then write('ВСТРЕТИЛСЯ КОНЕЦ ФАЙЛА')
 _else write('ОБНАРУЖЕНО ', errcnt:0, ' ОШИБ.');
 writeLN;
 code(ПБ76002=,);
_);
(*=A0,c- code generation *)
% the name of the exit helper of level i: ВЫХ for 2, else ВЫХi
_proced wVyx(i:int);
 _( write('ВЫХ'); _if i # 2 _then write(i:0) _);
% Zik (level i, one digit each), with its second word ZikU, saving k
% registers: the links pushed by ВМ go on into M(i+1)..M(i+k), one ВМ
% each, into frame words 3..2+k (the last stored), as ccom's entry pushes
% its registers
_proced wZ(i, k:int);
_var j:int; _(
 write('Z', i*10+k:0, ':РА3=ВИ13,Z', i*10+k:0, 'U:17ПИ13=ВМ16,ВМ', i:0);
 _for j := 1 _to k+3 _do _(
   _if odd(j) _then write('=') _else write(',');
   _if j <= k _then write('ВМ', i+j:0)
   _else _if j = k+1 _then write('13ЗЧ', k+2:0)
   _else _if j = k+2 _then write('13ПИ', i:0)
   _else write('14ПБ')
 _);
 _if odd(k) _then write('=,') _else write(',')
_);
_proced P3330;
_var i, j, k, ii, m:int; a: alfa;(*=c+*)
_( (* P3330 *)
 write('У;А1,К;');
 _for i := 3 _to 8 _do _for j := 1 _to i-2 _do _(
   a := rets[i,j];
   _if a # O _then _(
     ГГ(a);
     write(icolon);
     ii := i;
     ГГ('13ПИ');
     mapia(i, a);
     ГГ(a);
     _while ii >= j+2 _do _(
       ГГ('=', a, 'СЧ2,УИ');
       m := ii-1;
       mapia(m, a);
       ГГ(a);
       ii := ii-1;
     _);
     ГГ('=16ПБ,')
   _)
 _);
% Routine entry helpers Z20..Z73, for the levels and k in use: the
% frame gets the caller's M13, the return address and the old Mi (restored
% by ВЫХi, so that callers keep their display registers), then Mi := the
% frame
 _for i := 2 _to 7 _do _for k := 0 _to 3 _do _if svU[i, k] _then wZ(i, k);
 % the СИ runtime (doc/runtime.md): the archive file СИАДС, runs of words
 % (tools/mkrt.py), read into page 34 by СБОЙ's loader 76006 (77770 the
 % archive's name from НАБЛ, 77771 the file's, 77772 the address, 77774 0:
 % load), then copied into page 36 (through М11, М12, М15: М14 is Z1's
 % link) by Э75, which stores a word as an instruction (a word stored by ЗЧ
 % is a number, and dispak stops at its execution, АВОСТ 024, as the
 % machine did); RI reads page 34 again. Not found: 76006's message, and
 % back to ПУЛЬТ. ZRN and ZRA are read through ИА: in a large program
 % they lie past 07777, which a short address cannot reach
 _if rtUse _then _(
   write('Z1:РА3=СЧ5,УИ1=1ПИ17,1ПИ13=3ПВZR,15ПВRI=,СЧ=1ЗЧLI,14ПИ16=ПБRО,',
     'ZR:ИА57770=СЧ,ЗЧ77770=ИАZRN,СЧ=ЗЧ77771,ИАZRA=СЧ,ЗЧ77772=СЧ,',
     'ЗЧ77773=ЗЧ77774,11ПВ76006=,ПБZRF=,15ПА70000=,ZR1:15СЧ=У0ZR3,',
     'УИ11=СД130,УИ12=15СА1,ZR2:15СЧ=11Э075,11СА1=15СА1,12КЦZR2=ПБZR1,',
     'ZR3:3ПБ=,ZRF:1ПИ15=16ПВ76005,ПБ76002=,С;ZRN:1422404011030417,',
     'ZRA:70000,К;');
 _) _else write('Z1:РА3=СЧ5,УИ1=1ПИ17,1ПИ13=15ПВRI,СЧ=1ЗЧLI,14ПИ16=ПБRО,');
_);
_function getDate:alfa;
_var k:int;l:alfa;
_(
  k:=00003777776Т;l:='3 1   ';
  СОDЕ(Э050114=,2СБ4=2РБ5,СД120=2ЗЧ4,МР=СД70,2ЗЧ5=МР,2СМ5=СД140,17ЛС=2СМ4,СД60=17ЛС,);
  getDate:=;
_);
% w shifted as by СД k, the instruction << and >> compile to: k = 64-s
% shifts left s bits, 64+s right, all 48 bits of the word
_function shw(w, k:int):int;
_( code(=2СЧ4,2ИК5=СД,); shw := ; _);
% a name's idTable bucket: (w ^ w >> 5 ^ w >> 13) & 127, every character of
% the word in it (tools/hashstat.py); the last two shifts keep 7 bits
_function hashNm(w:alfa):int;
_var t:int;
_( code(=2СЧ4,СД105=2СР4,2ЗЧ5=2СЧ4,СД115=2СР5,СД27=СД151,); hashNm := ; _);
_procedure printOct(v:alfa);
_(
  code(=11ПА-17,qqq1:2СЧ3=СД/-3/,2ЗЧ3=МР,); output@:=;put(output);code(11КЦqqq1=)
_);

(*=c- L 2*)_procedure programme(_var a21:alfa; _var a22:idptr);
_const (*=a1*)block='БЛОК';
dot='.';oparen='(';colon=':';semi=';';lt='<';gt='>';
star='*';slash='/';minus='-'; plus='+';eq='=';qu='''';chE='E';
chX='X';chU='U';chB='B';chC='C';chD='D';chF='F';
comma=',';cparen=')'; obrack='[';cbrack=']';
% error sections
sLEX='ЛЕКС';sSIN='СИНТ';sOPIS='ОПИС';sVYR='ВЫР';sOPER='ОПЕР';sVYZ='ВЫЗОВ';(*=a0*)
one='13';zero='12';e48=4T;imod='MOD';
% for form1
fLD=3;fTRUNC=4;fNEG=6;fAU23=15;fORZ64=16;fIMUL=17;fTOREAL=18;fPSH=19;
% for form2
fLAB=0;fGOTO=1;fU1A=2;fUZA=3;fCMD=4;fBCALL=5;fVTM15=7;fBVTM15=8;fSTKOP=9;
fPUSH=10;fCALL=11;fFIXRT=12;fST11=14;fVJM14=15;fSETREG=16;fEQ=17;fMATH=19;
fMVSTK=20;fOVFL=22;fCALL1=23;
c2iM='ЛЧ';                                      % the m of a c2int instruction
% for cmd
cLAB=0;cGOTO=1;call16=12;cCOPY=14;
_var obj1, obj2: idptr; e1, e2:expr;
v26, v27, v28, v2B, v2V, v2T:alfa;
v2D:int;
lb0, lb1:int;                                   % the enclosing function's labels
v2J:bool;
v2L, v25:idptr;
% blocks, as ccom's blockStatement: the highest frame offset a closed block
% reached, which the frame needs; a declaration since the block opened;
% after funDef, whether it read a prototype
hiB:int; dSeen, protoD:bool;
% switch statements: case labels, constants and values of the open switches
swBase:int; swDef:alfa;
% initializers of global char arrays: destination, source, type
(*=c+*)
_function inverse(i:int):int;                   % for division by a constant
_var v31:int;v32,v33:real;
_(
v31 := e48; v33 := i; v32 := 1.0;
code(PA3=3АД7,3АC5=ЦС13,); inverse:=;
_);
_procedure alfAdd(_var ret:alfa; val:int);
_var i:int;
_(
  mapai(ret, i);
  mapia(val+i, ret);
_);
(* L 3 *) _proced flush;+
% the text a (none if O: ГГ prints at least one character), then the
% separator after an instruction
(* L 3 *) _proced putSep(a:alfa); _(
 _if a # O _then ГГ(a);
 prevOp := O;
 curLab := O;
 _if leftInsn _then _( leftInsn := false; output@ := '=' _)
 _else _( leftInsn := true; output@ := icomma _);
 put(output);
 _);
 _proced putInsn(a31:alfa); _(
 flush;
 putSep(a31);
 _);
(* L 3 *) _proced modBase; _(
 _if modeX _then putInsn('10ИА');
 _);
(* L 3 *) _proced idxBase; _(
 _if modeX _then ГГ('10');
 _);
_proced basInsn(a31:alfa); _(
 idxBase;
 putInsn(a31);
 _);
 _proced putIarg(a31, a32:alfa); _(
 flush;
 ГГ(a31);
 putSep(a32);
 _);
(* L 3 *) _proced align;
 _(
 _if ~leftInsn _then _( write(icomma); leftInsn := ~leftInsn _)
 _);
(* L 3 *) _proced putAlign(a31:alfa);
 _(
 flush;
 putSep(a31);
 align;
 _);
% the held call, written where it was due
(* L 3 *) _proced flush(* *)+
_var a:alfa; _(
 _if holdA # O _then _(
   a := holdA;
   holdA := O;
   ГГ(holdM, 'ПВ');
   putAlign(a)
 _)
_);
% a call R ПВ f that the caller would write now: hold it (flush, cmd, L4225)
(* L 3 *) _proced hold(m, a:alfa);
 _(
 flush;
 holdM := m;
 holdA := a;
 curAU := 1;                                    % as after the call: auSETINT
 _);
(* L 3 *) _proced setAUInt;
 _(
 _if curAU # 1 _then _( putInsn('РА7'); curAU := 1 _)
 _);
(* L 3 *) _proced metka(a31:alfa);
 _(
 flush;
 prevOp := O;
 align;
 ГГ(a31);
 write(icolon);
 setAUInt;
 curLab := a31;
 _);
(* L 3 *) _proced dump(K:pInst);
_const mask='070000';
_var T, fol, pv:alfa; N, P:pInst; pl:bool; _(
 (q)_if K = _nil _then exit;
 fol := folOp;                                  % what follows K (O: not known)
 flush;
 % a push, then ВИ after ИА/ИК/ПА that leave A and the stack alone (not
% through М17, in stack mode with address 0): ВМ
 % (ITS) pushes and loads at once, as ccom's ita -> its
 _if K@.op = 'ВИ' _then _(
   P := K;
   N := K@.nxt;
   (skip) _while N # _nil _do
     _if ((N@.op = 'ИА') | (N@.op = 'ИК') | (N@.op = 'ПА')) & (N@.m # '17') _then _(
       P := N; N := N@.nxt                      % 17 ИК would pop the push
     _)
     _else _exit skip;
   _if N # _nil _then
   _if (N@.op = 'ЗЧ') & (N@.m = '17') & (N@.a = O) _then _(
     K@.op := 'ВМ';
     P@.nxt := N@.nxt
   _)
 _);

 _with K@ _do _if nxt # _nil _then _(
   _if (op = XTA) & (nxt@.op = 'ЗЧ') &
       (nxt@.m = '17') & (nxt@.a = O) _then _(
     op := 'СМ';
     _if m = O _then m := basReg;
     N := nxt;
     nxt := nxt@.nxt;
   _) _else _if ((nxt@.op = 'ИК') | (nxt@.op = 'ИА')) & (au # auANY) _then _(
     N := nxt;
     (loop) _while N@.nxt # _nil _do _(
       T := N@.nxt@.op;
       _if (T = 'ИА') | (T = 'ИК') _then N := N@.nxt
       _else _exit loop;
     _);
     N@.au := au;
   _);
   folOp := op;
   dump(nxt);
 _);(* 4017 *)
 folOp := O;
 _case K@.au _of
  auANY:;
  auINT: _if curAU # 1 _then _( putInsn('РА3'); curAU := 1 _);
  auSETINT: curAU := 1;
  auFL: _if curAU # 2 _then _(  putInsn('РА'); curAU := 2 _);
  4: curAU := 2                                % auSETFL
 _end; (* 4050 *)
 _if K@.m = c2iM _then _(
   % The jump lands on a left-half load of the false value; on the
   % fall-through ИА (in the right half before it) moves the load to the
   % other constant: no ПБ, one label.
   T := K@.a;
   _if T = O _then _(
     TNL(T);
     _if basReg # O _then ГГ(basReg);
     putIarg(K@.op, T);
   _);
   setAUInt;
   _if leftInsn _then putInsn('ИА');
   _if K@.op = '1' _then putIarg('ИА', '-1') _else putIarg('ИА', '1');
   metka(T);
   _if basReg # O _then ГГ(basReg);
   _if K@.op = '1' _then putIarg(XTA, one) _else putIarg(XTA, zero);
 _) _else
 _if K@.m = label _then
   _if K@.a # O _then metka(K@.a) _else _(
     TNL(T);
     align;
     write('10ПВУРЕГ=,');
     ГГ(T, ':10СА-');
     putInsn(T);
 _) _else _(
 % a load of the cell just stored (as ccom): A holds it. Before a branch
 % (or an unknown next instruction) only if the omega the store kept is the
 % logical one the load would set
 pv := prevOp;
 _if (K@.op = XTA) & (prevOp = 'ЗЧ') & (stA # O) & (K@.m = stM) & (K@.a = stA) _then
   _if stLog | ((fol # O) & (fol # 'У0') & (fol # 'У1')) _then exit;
 _if (K@.op = 'ПБ') & (K@.a # O) _then setAUInt;  % a jump (?:) in integer mode
 _if (K@.m # O) _then  ГГ(K@.m);
 % There is a way to write the condition below without resorting to
 % disabling type checking, by using unions and bit sets;
 % it results in differences using const 0 in location 0 vs the constant pool.
 _if (*=c-*)(K@.a & mask # 0) &
     (K@.a & 77774T = 0) &
     (K@.a & mask # mask) & (*=c+*)
     (K@.op # 'СА') &
     (K@.op # 'ИА') &
     (K@.op # 'ИК') _then _(
   ГГ('ИА');
   _if K@.a # O _then putInsn(K@.a);
   pl := false;
   putSep(K@.op)
 _) _else _(
   ГГ(K@.op);
   pl := true;
   putSep(K@.a)
 _);
 _if pl _then _(
   prevOp := K@.op;
   _if K@.op = 'ЗЧ' _then _(
     stA := O;                                  % not after an ИА/ИК, nor to the stack
     _if (K@.m # '17') & (pv # O) & (pv # 'ИА') & (pv # 'ИК') _then _(
       stM := K@.m; stA := K@.a;
       stLog := (pv = XTA) | (pv = 'СМ') | (pv = 'ЛУ') | (pv = 'СР') | (pv = 'ЛС')
         | (pv = 'СД') | (pv = 'ВИ')
     _)
   _)
 _);
 _if (K@.op = 'ПВ') | (K@.op = 'Э050') _then align;
 _); (* 4141 *)
_);
(* L 3 *) _proced prErr(a31:alfa; a32:int);
 _(
 _if silent _then exit;
 rewrite(output);                               % drop the autocode, keep the messages
 (*=a1 error messages *)
 ГГ('***ОШ.', a31, '='); wrInt(a32);
 ГГ(' СТР.='); wrInt(lineNum);
 _if fileNm # O _then ГГ('.ФАЙЛ=', fileNm);
 ГГ('.NLЕХ='); wrInt(nLex);
 ГГ('.ИД=', tok, '.СИМ=', prev);
 writeln('.КОНТЕКСТ');
 code(16ПВСТХТ=,);
 errSeen := T;
 errcnt := errcnt+1;
 _if errcnt > maxerr _then _GOTO 27721;
 _);
(* L 3 *) _proced error(a31:alfa; a32:int);
 _(
 silent := F;
 prErr(a31, a32);
 _GOTO 27721;
_);

(* L 3 *) _proced sysErr(n:int);
 _(
 error('SУS', n);
 _);
(*=a0,c- L 3 *) _proced cmd(a31:int; a32:alfa);+
% where a return goes: ВЫХ (ВЫХ3.. for nested functions, as ВЫХ keeps A),
% or Е for the level-1 body
% the name a (a right-justified alfa) with the letter c in front
(*=c- L 3 *) _function pfx(c, a:alfa):alfa;
_var x, y, z:word; k:int; (*=c+*) _(
 x.a := a; y.a := a; z.a := c; k := 0;
 _while y.i # 0 _do _( y.i := shw(y.i, 72); k := k+8 _);
 z.i := shw(z.i, 64-k);
 x.b := x.b + z.b;
 pfx := x.a
_);
(* L 3 *) _function exitL:alfa;
 _(
 _if level = '1' _then _( _if v2V # O _then exitL := 'ЕF' _else exitL := 'Е' _)
 _else exitL := pfx('X', fnL[curFn])            % ВЫХi or ВЫХiSk, chosen at the end
 _);
(* L 3 *) _proced L4225(a31:int);
_var v31:alfa; v32:idptr; na:int; (*=c+*) _(
 _if a31 = 1 _then _(                           % the exit sets РА3 itself
   curAU := 1;
   _if ~modeX _then _( cmd(cGOTO, exitL); exit _);
   _if prevOp = 'ПБ' _then exit;
   flush;                                       % modeX: an absolute ПБ, as before
   ГГ('ПБ'); putSep(exitL);
   prevOp := 'ПБ';
   exit
 _);
 flush;
 prevOp := O;
 curLab := O;
 _case a31 _of
 0: _(
 v32 := a22;
 align;
 _if level # '1' _then _(
   mapai(level, a31);
   extras[a31] := 'ИА';
 _);
 _if ~v2J  _then write('*');
 ГГ(v32@.orignm);
 write(icolon);
 MAPЯГА(v32@.nm, v31);
 _if (v31 = v32@.orignm) _then _(
 write('10ПВУРЕГ=,10СА-');
 ГГ(v32@.orignm);
 write('(1)=14ПВСН,');
 _);
 a31 := 6;                                    % [0..2] links, [3..5] saved registers, then the parameters
 v31 := ;
 na := v32@.args;                             % the named ones, if it has ...
 _if na >= vaF _then na := na-vaF;
 _if na > 1 _then mapia(-(a31+na), v31);

 % the level-1 body takes no parameters and enters through Z1; a C function
 % through Z<label>, which the end makes Zik or, once its arguments have
 % set the frame, ZikU, the second word of Zik
 _if level = '1' _then v31 := 'Z1'
 _else _(
   fnN := fnN+1;
   curFn := fnN;
   fnL[fnN] := v32@.orignm;
   mapai(level, a31);
   fnF[fnN] := a31*8;
   _if na = 1 _then _( ГГ('17ЗЧ'); putSep(v31) _)
   _else _if na > 1 _then _(
     fnF[fnN] := fnF[fnN]+4;
     putSep('ВМ13'); ГГ('17СА'); putSep(v31); putSep('РА3')
   _);
   v31 := pfx('Z', v32@.orignm)
 _);
 ГГ('14ПВ'); putAlign(v31);
 MAPЯГА( v32@.nm, v31);
 ГГ('`', v31, '`17СА', v32@.lbl);
 curAU := 1;
 a31 := pinB+1;                               % the register formals (funDef)
 _while a31 <= pinN _do _(
   putSep(O); ГГ(level, XTA, pinV[a31]@.off);
   mapia(ord(pinV[a31]@.bas), v31); putSep(O); ГГ('УИ', v31);
   a31 := a31+1
 _);
 _)
 end;
 putSep(O);
 _);
(*=c- L 3 *) _proced cmd(* a31:int; a32:alfa *)+
_label 4412, 4424, 4431;
_var v31:alfa; i:int; (*=c+*) _(
 % R ПВ f; ПБ T: R ПА T; ПБ f, but not under modeX (base-relative code
 % for separate compilation), where T needs the base in M10 and f may not
 _if (a31 = cGOTO) & (holdA # O) & ~modeX _then _(
   ГГ(holdM, 'ПА'); putSep(a32);
   a32 := holdA; holdA := O                     % curAU is 1 after hold
 _) _else _(
   _if (a31 = cGOTO) & (prevOp = 'ПБ') _then exit; % after a jump: unreachable
   flush
 _);
 _if a31 = cLAB _then prevOp := O;
 _if modeX _then _select
   (a31 < 4): _if (a31 # 0) _then ГГ('10');
   (a31 = 11) | (a31 = 10) | (a31 = 8): putInsn('10ИА')
 _end;
 _case a31 _of
cLAB: _(
 setAUInt;                                      % falling in, as jumping in: integer mode
 align;
 ГГ(a32);
 write(icolon);
 curLab := a32;
 exit;
_);
cGOTO: _(
 setAUInt;                                      % every jump leaves in integer mode
 ГГ('ПБ');
 4412:
 ГГ(a32);
_);
2: _(
  ГГ('У1');
 _goto 4412;
 _);
3: _(
 ГГ('У0');
 _goto 4412;
_);
4,5,6,7,9: error(in, a31);
8: _(
 ГГ('14ПВ');
 4424:
 putAlign(a32);
exit;
_);
10: _(
 ГГ('12ПА');
 _goto 4412;
_);
11: 4431: _(
 ГГ('15ПА');
 _goto 4412;
_);
12: _(
 ГГ('16ПВ');
 _goto 4424;
_);
13: _goto 4431;
cCOPY: _(
 % a32+1 words from М12 to М14: through the stack, М17 for the while
 % (kept in М16), so that a word is 3 instructions (ИА, СМ, КЦ), not 5;
 % СМ puts A at М17 and loads the next word; the last loads the word
 % after the source, which nothing uses
 ГГ('15ПА-'); putSep(a32); putSep('17ПИ16'); putSep('14ПИ17');
 putSep('12ИА'); ГГ('15СЧ'); putSep(a32);
 TNL(v31); metka(v31);
 mapai(a32, i); mapia(i+1, a32);
 write('12ИА=15СМ'); ГГ(a32);
 write(icomma);
 _if modeX _then _( write('10ИА=15КЦ'); ГГ(v31); write(',16ПИ17=,'); exit _)
 _else _( ГГ('15КЦ'); putSep(v31); ГГ('16ПИ17'); _)
_)
_end;
 putSep(O);
 _if a31 = cGOTO _then prevOp := 'ПБ';
_);
(* L 3 *) _proced P4511(a31:int; a32, a33:alfa);
 _(
 flush;
 _select
 a31 = 5: _(
 align; modBase;
 ГГ('15ПА', a32); write('=ВИ15,СД'); ГГ(a33);
 write('=13ЛС1,13ЗЧ1'); putSep(O);
 _);
 a31 = 6: _(
 ГГ('12ПА-'); putSep(a33); modBase;
 ГГ('15ПА'); putSep(a32); hold('14', 'ГТ');      % puts' only caller
 _);
 T: ГГ('Э;', a32, icolon, a33, ',К;')
 _end
 _);
(*=c- L 3 *)_proced init;
_var i, j:int; p:idptr;
(*=c+*)
(* L 4 *) _proced preDecl(a41:alfa; _var a42:idptr);
_var v41:int; v42:idptr; _(
 new(v42; lstoff);                              % predeclared objects are made of same size 9
 v41 := hashNm(a41);
 v42@ := [a41, 0, idTable[v41], _NIL, 0, 1, 0];
 idTable[v41] := v42; a42 := v42;
 _);
(* L 4 *) _proced rtFun(name, lab:alfa; n:int; t:idptr);
_var p:idptr; _(
 new(p; chain);
 i := hashNm(name);
 p@ := [name, '1', idTable[i], _NIL, cFun, t, _NIL, rtMk, lab, n, _NIL];
 idTable[i] := p;
 _);
(* L 4 *) _proced declStFun(name:alfa);
_var p:idptr; _(
 new(p; fty);
 i := hashNm(name);
 p@ := [name, 0, idTable[i], , cFun, curId];
 p@.bas := ptr(ival);
 ival := ival+1;
 idTable[i] := p;
 _);

_( (* init *)
 i := 0;
 _while i <= 127 _do _(
   idTable[i] := _NIL;
   idTabA[i] := _NIL;
   i := i+1;
 _);
 lineNum := 1; level := ;
 leftInsn := T; modeM := T; curAU := 1;
 reqAU := 0; lookup := 0; nLex := 0; ppDone := F; fileNm := O;
 errSeen := F; silent := F; modeX := F; modeC := F; modeL := F; litEnc := 1;
 labN := 0; labB := 0;
 ptrN := 0; holdA := O; prevOp := O; fnN := 0; curFn := 0; pinMx := 0; folOp := O; exitLab := O; heapUse := F; sjUse := F; ljUse := F; rtUse := F; tmpUse := F; fileUse := F; pinN := 0; pinR := 0; pinB := 0;
 basReg := O; brkLab := O; contLab := O; contU := false;
 XTA := 'СЧ';
 endl := chr(175B);
 modeK := 100; modeP := -1;
 poolStart := ord(ref(pool[9]));
 poolAddr := poolStart-9;
 tchain := _NIL;
 curRec := _NIL;
 gInit := _NIL;
 mainId := _NIL; ftoaId := _NIL;
 bytes := F; caseN := 0;
 alfaType := _NIL;
 realType := _NIL;
 setType := _NIL;
 errcnt := 0;
 maxerr := 10;
 pool[9] := ord(_NIL);
 pool[9+1] := 0;
 pool[9+2] := 1;
 poolIdx := 11;
 (*=a1*) seqGOST := 'А';
 MAPГA(seqGOST, seqITM);
 TNL(seqITM);
 i := 1;
 _while i <= 17 _do _(
   extras[i] := O;
    i := i+1;
 _);
 _for i := 2 _to 7 _do _for j := 0 _to 3 _do svU[i, j] := false;
 i := 3;
 _while i <= 8 _do _(
   j := 1;
   _while j <= i-2 _do _(
     rets[i,j] := O;
     j := j+1;
   _);
   i := i+1;
 _);
 preDecl(O, boolType);
 preDecl(O, intType);
 preDecl(O, alfaType);                          % unsigned: a whole word
 preDecl(O, realType);                          % float and double
 preDecl(O, charType);
 preDecl(O, ptrType);
 ptrType@.k := kPtr;
 fwdProcList := intType;                        % sentinel: no prototype pending
 curId := _NIL;
 ival := 0;
 declStFun('putcha');  % 0
 declStFun('printi');  % 1
 declStFun('puts');    % 2
 declStFun('putstr');  % 3, statements
 declStFun('ГГ');      % 4
 declStFun('rewrit');  % 5
 declStFun('releas');  % 6
 declStFun('exit');    % 7
 declStFun('getcha');  % 8, values
 declStFun('malloc');  % 9
 declStFun('mark');    % 10
 declStFun('tnl');     % 11
 declStFun('МАРГА');   % 12
 declStFun('МАРЯГА');  % 13
 declStFun('mapia');   % 14
 declStFun('mapai');   % 15
 declStFun('tnlset');  % 16, a statement: SL, the label prefix
 declStFun('setjmp');  % 17, a value: SJ
 declStFun('longjm');  % 18, a statement: LJ
 declStFun('va_sta');  % 19, va_start(ap, last), a statement
 declStFun('va_arg');  % 20, va_arg(ap, T), a value
 declStFun('va_end');  % 21, a statement that does nothing
 declStFun('bind');    % 22, a statement: Ф
 new(p; k);                                     % va_list: a pointer
 i := hashNm('va_lis');
 p@ := ['va_lis', 0, idTable[i], ptrType, cType, 1, kAlias];
 idTable[i] := p;
 % the СИ runtime's functions (siads.itm): file-level functions whose labels
 % are their entries, called directly (tools/mkrt.py checks the addresses
 % that the header gives them), with rtMk for lbl; FILE is an int, EOF -1
 rtFun('printf', (*=a0*)'РRNТF'(*=a1*), 1+vaF, intType);
 rtFun('fprint', (*=a0*)'FРRNТ'(*=a1*), 2+vaF, intType);
 rtFun('fopen', (*=a0*)'FОРЕN'(*=a1*), 2, ptrType);
 rtFun('fclose', (*=a0*)'FСLОS'(*=a1*), 1, intType);
 rtFun('getc', (*=a0*)'GЕТС'(*=a1*), 1, intType);
 rtFun('fgetc', (*=a0*)'GЕТС'(*=a1*), 1, intType);
 rtFun('putc', (*=a0*)'РUТС'(*=a1*), 2, intType);
 rtFun('tmpfil', (*=a0*)'ТМРFL'(*=a1*), 0, ptrType);
 rtFun('rewind', (*=a0*)'RЕWND'(*=a1*), 1, intType);
 rtFun('fputc', (*=a0*)'РUТС'(*=a1*), 2, intType);
 new(p; k);
 i := hashNm('FILE');
 p@ := ['FILE', 0, idTable[i], intType, cType, 1, kAlias];
 idTable[i] := p;
 poolIdx := poolIdx+1;                          % EOF: an enum constant
 pool[poolIdx] := -1;
 new(p; eoff);
 i := hashNm('EOF');
 p@ := ['EOF', 0, idTable[i], _NIL, cConst];
 mapia(poolIdx, p@.eoff);
 idTable[i] := p;
 (*=a0*)
_);
(*=c- L 3 *) _function withSp(a31:alfa):alfa;
_var a:_array [0..12] _of char; i:int; (*=c+*)
_(
 unpck(a[1], a31);
 a31 := '      ';
 unpck(a[7], a31);
 i := 1;
 _while i <= 6 _do _(
 _if a[i] # chr(0) _then _(
    pck(a[i], a31);
    withSp := a31;
  exit;
 _);
 i := i+1;
 _)
 _);
(* L 3 *) _proced orExp64(_var a31:int; _var a32:int);
 _( code(=15ПА15,ВИ15=СД/4/,MP=3ИК3,ЛС=); a32 := ;
 _);
(* L 3 *) _proced putConst(_var offset:alfa; force:bool);
_var i:int; _(
 _if ~force _then _(
 poolStart := poolStart;
 code(=УИ5,);
 i := 9-poolIdx;
 code(=УИ4,);
 cv := cv;
 code(ЗЧ1=,find:СЧ1=5CP,У0done=5CA1,4КЦfind=);
 _);
 poolIdx := poolIdx+1;
 _if poolIdx >= 4096 _then sysErr(23);

 pool[poolIdx] := cv.i;
 mapia(poolIdx, offset);
 exit; code(done:ВИ5=);
 i := ;
 i := i-poolAddr;
 mapia(i, offset);
 _);
% c in the literal encoding chosen by /*=A0*/ (ITM) or /*=A1*/ (GOST, the
% default)
(* L 3 *) _function encCh(c:char):char;
 _(
 _if litEnc = 0 _then MAPГA(c, c);
 encCh := c
_);
% A character of a literal, with C escapes after ≡ (typed as a backslash):
% \n and \ooo (one to three octal digits) as written; \0 alone is the
% terminator, 0377; any other \c is c, converted as typed.
% Leaves input@ after it.
(* L 3 *) _function litCh:char;
_var n, k:int; _(
 _if input@ # '≡125' _then _( litCh := encCh(input@); get(input); exit _);
 get(input);
 _if input@ = chn _then _( litCh := endl; get(input); exit _);
 _if input@ > '7' _then _( litCh := encCh(input@); get(input); exit _);
 n := 0;
 k := 0;
 _while (input@ <= '7') & (k < 3) _do _(
   (*=m-*)n := n*8+ord(input@);
   k := k+1;
   get(input);
 _);
 _if (k = 1) & (n = 0) _then n := 255;   % \0: the terminator
 _if n > 255 _then prErr(sLEX, 3);
 litCh := chr(n);
_);
% After the digits of a number: a fraction or an exponent makes it real,
% scaled as Pascal-autocode does (10 to |e| by squaring)
(* L 3 *) _proced realLit;
_var ex, n:int; neg:bool; p, f:real; _(
 _if (input@ # dot) & (input@ # chE) _then exit;
 tokKind := tkReal;
 rval := ival;
 ex := 0;
 _if input@ = dot _then _(
   get(input);
   _while input@ <= '9' _do _( rval := 10.0*rval+ord(input@); ex := ex-1; get(input) _)
 _);
 _if input@ = chE _then _(
   get(input);
   neg := false;
   _if input@ = minus _then _( neg := true; get(input) _)
   _else _if input@ = plus _then get(input);
   _if input@ > '9' _then prErr(sLEX, 9);
   n := 0;
   _while input@ <= '9' _do _( n := 10*n+ord(input@); get(input) _);
   _if neg _then ex := ex-n _else ex := ex+n
 _);
 _if ex # 0 _then _(
   p := 1.0; f := 10.0;
   neg := ex < 0;
   ex := abs(ex);
   _if ex > 19 _then _( prErr(sLEX, 7); ex := 1 _);
   _repeat
     _if odd(ex) _then p := p*f;
     ex := ex _div 2;
     _if ex # 0 _then f := f*f
   _until ex = 0;
   _if neg _then rval := rval/p _else rval := rval*p
 _)
_);
(* L 3 *) _proced intSfx;                     % C's U and L after an integer: U unsigned, L nothing
 _( _while (input@ = chU) | (input@ = chL) _do _(
      _if input@ = chU _then ivUns := T; get(input) _) _);
(* L 3 *) _proced skipB;                       % input past blanks
 _( _while (input@ = sp) | (input@ > '≡200') _do get(input) _);
% A directive in the source: the driver СИ (page 33, back from drum 17:37)
% runs the preprocessor and then this compiler again, on its output. Its
% entry is 01706; stock ПАСК has zeros there
(* L 3 *) _proced second;
_(
 _if errSeen | ppDone _then _( prErr(sLEX, 10); fatal(1) _);
 rewrite(output);
 code(6ПА66000=10ПА56000,Э07074152=,6СЧ1706=6У11706,);
 prErr(sLEX, 10);
 fatal(1)
_);
(*=c- L 3 *) _proced getT;
_label 1, 2, 3, 4, 5;
_const max = 1000000000000;
_var v31:_array [0..12] _of char;
i, k, lk, d, b, m:int; c:char; w:alfa; first:bool;
(*=c+*)
(* L 4 *) _proced scanErr(n:int);
 _(
 prErr(sLEX, n);
 _);
 % the hex digit input@, or -1
 (* L 4 *) _function hexDig:int;
 _(
 _if input@ <= '9' _then hexDig := ord(input@)
 _else _if input@ = chA _then hexDig := 10
 _else _if input@ = chB _then hexDig := 11
 _else _if input@ = chC _then hexDig := 12
 _else _if input@ = chD _then hexDig := 13
 _else _if input@ = chE _then hexDig := 14
 _else _if input@ = chF _then hexDig := 15
 _else hexDig := -1;
 _);
 % a name: letters, digits and _; a _ before ( or ) is not the name's but
 % the start of _( or _), whose code it leaves as the next character
 (* L 4 *) _proced getId;
_label 1;
_var t:alfa; i:int; _(
 t := O;
 i := 1;
1:
  _while (input@ _in letter) | (ord(input@) < 10) _do _(
 _if i < 7 _then _(
    i := i+1;
    code(4СЧ3=СД/-10/,1ЛС7=4ЗЧ3,) (* t := (t << 8) | input@ *)
 _);
 get(input);
 _);
 _if input@ = undsc _then _(
   get(input);
   _if input@ = oparen _then input@ := obrace
   _else _if input@ = cparen _then input@ := cbrace
   _else _(
     _if i < 7 _then _(
       i := i+1;
       c := input@;
       input@ := undsc;
       code(4СЧ3=СД/-10/,1ЛС7=4ЗЧ3,);
       input@ := c
     _);
     _goto 1
   _)
 _);
 tok := t;                                      % hash := hashNm(t), in place
 code(4СЧ3=СД/5/,4СР3=4ЗЧ4,4СЧ3=СД/15/,4СР4=СД/-51/,СД/51/=,); hash := ;
_);
(* L 4 *) _proced skipCm;                       % after /*; /*=L requests a listing
_label 1;
_var c:char; _(
 _if input@ = eq _then _(
   get(input);
   _if input@ = chL _then modeL := T
   _else _if input@ = chA _then _(
     get(input);
     _if input@ > '1' _then scanErr(8) _else litEnc := ord(input@);
   _) _else _if input@ = chK _then _(            % /*=Kn*/: a heap of n K words
     get(input);
     modeK := 0;
     _while input@ <= '9' _do _( modeK := modeK*10+ord(input@); get(input) _);
     _if (modeK = 0) | (modeK > 25) _then _( scanErr(8); modeK := 100 _)
   _) _else _if input@ = chP _then _(            % /*=Pn*/: tables over n entries packed
     get(input);
     modeP := 0;
     _while input@ <= '9' _do _( modeP := modeP*10+ord(input@); get(input) _)
   _)
 _);
1: c := input@;
 _if c = eofc _then fatal(0);
 get(input);
 _if c = endl _then _( lineNum := lineNum+1; nLex := 0 _)
 _else _if (c = star) & (input@ = slash) _then _( get(input); exit _);
 _goto 1
_);
(* L 4 *) _proced lineMk;                       % #12 NAME
_( get(input);
 _if input@ > '9' _then second;
 ppDone := T;
 m := 0;
 fileNm := O;
 _while input@ <= '9' _do _( m := m*10+ord(input@); get(input) _);
 lineNum := m-1;                                % its line end adds one
 skipB;
 _if input@ _in letter _then _( getId; fileNm := tok _)
_);
_( (* getT *)
 lk := lookup;                                  % lookup applies to this token only
 lookup := 1;
1:
 skipB;
4:
 _if input@ = endl _then _(
   lineNum := lineNum+1;
   nLex := 0;
   get(input);
5: skipB;                                       % a directive or a marker
   _if input@ = hatch _then lineMk;             % starts its line
   _goto 4;
 _);
 tokKind := tk0;
 _if input@ = slash _then _(
   get(input);
   _if input@ = star _then _( get(input); skipCm; _goto 5 _);
   prev := slash;
   c := slash;
   _goto 2;
 _);
 nLex := nLex+1;
 _if input@ _in letter _then _(
   getId;
   tokKind := tkWord;
   _if (tok = kint) | (tok = kchar) | (tok = kvoid) | (tok = kstruc) | (tok = ktyped)
   | (tok = if) | (tok = else) | (tok = while) | (tok = do) | (tok = for)
   | (tok = kret) | (tok = kbreak) | (tok = kcont) | (tok = kswit) | (tok = case)
   | (tok = kdefau) | (tok = ksizeo) | (tok = kenum) | (tok = goto) | (tok = kasm)
   | (tok = kunion) | (tok = kunsig) | (tok = kfloat) | (tok = kdoubl)
   _then _goto 3;
   tokKind := tkIdent;
   known := F;                                  % getId has set hash
   % a tag lives in idTable's mirror bucket, as ccom's (hash ^ 0100): no
   % ordinary name can meet it there, nor it one
   _if lk = 4 _then _(
     _if hash >= 64 _then hash := hash-64 _else hash := hash+64;
     lk := 1
   _);
   _case lk _of
   0: _(                                        % definition: the current level only
     curId := idTable[hash];
     _while curId # _NIL _do _(
       _if (curId@.lev = level) & (curId >= scopeM) _then _(
         _if curId@.nm # tok _then curId := curId@.nxt
         _else _( known := T; _goto 3 _)
       _) _else _goto 3;
     _);
   _);
   1, 2: _(
     curId := idTable[hash];
     _while curId # _NIL _do _(
       _if curId@.nm # tok _then curId := curId@.nxt
       _else _goto 3;
     _);
   _);
   3: _(                                        % a field of curRec
     curId := idTabA[hash];
     tokKind := tkField;
     _while curId # _NIL _do _(
       _if curId@.nm # tok _then curId := curId@.nxt
       _else _if curRec = curId@.nxtelt _then _goto 3
       _else curId := curId@.nxt
     _)
   _)
   _end;
3:
   lookup := 1;
   prev := chr(254);
   exit
 _);
 _if input@ <= '9' _then _(
   tokKind := tkInt;
   ivUns := false;
   ival := 0;
   _if input@ = '0' _then _(                    % octal, or 0x: hex; up to a whole word
     i := 0; k := 0;                            % the high and the low 24 bits
     b := 8;
     get(input);
     d := hexDig;
     _if input@ = chX _then _(
       b := 16;
       get(input);
       d := hexDig;
       _if d < 0 _then scanErr(9);
     _);
     m := 16777216 _div b;
     _while (d >= 0) & ((d < 10) | (b = 16)) _do _(
       _if d >= b _then scanErr(9);
       _if i < 16777216 _then i := i*b + k _div m;       % else too large already
       k := (k _mod m)*b + d;
       get(input);
       d := hexDig;
     _);
     _if i >= 16777216 _then _( scanErr(7); i := 0 _);
     ivUns := i >= 131072;                      % as ccom: bits 42-48
     v31[0] := chr(i _div 65536); v31[1] := chr(i _div 256 _mod 256);
     v31[2] := chr(i _mod 256); v31[3] := chr(k _div 65536);
     v31[4] := chr(k _div 256 _mod 256); v31[5] := chr(k _mod 256);
     pck(v31[0], cv.a);
     ival := cv.i;
     _if b = 8 _then realLit;                   % 0.5: the digits were 0
     _if tokKind = tkInt _then intSfx;
     _goto 3;
   _);
   i := 10;
   _repeat
     _if ival > max _then _( scanErr(7); ival := 0 _);
     (*=m-*)ival := i*ival+ord(input@);
     get(input);
   _until input@ > '9';
   realLit;
   _if tokKind = tkInt _then intSfx;
   _goto 3;
 _);
 _if input@ = qu _then _(
   % 'c', or up to 6 characters packed as a word like an alfa: right-
   % justified, with leading zero bytes; such a constant is an int
   get(input);
   i := 0;
   _while (input@ # qu) & (input@ # endl) & (input@ # eofc) _do _(
     c := litCh;
     _if i < 6 _then v31[i] := c;
     i := i+1;
   _);
   _if (input@ # qu) | (i = 0) | (i > 6) _then scanErr(2);
   _if input@ = qu _then get(input);
   _if i > 6 _then i := 6;
   _if i <= 1 _then _( ival := ord(v31[0]); tokKind := tkChar _)
   _else _(
     _while i < 6 _do _(
       _for k := 5 _downto 1 _do v31[k] := v31[k-1];
       v31[0] := chr(0);
       i := i+1;
     _);
     pck(v31[0], cv.a);
     ival := cv.i;
     tokKind := tkInt;
     ivUns := false;
   _);
   _goto 3;
 _);
 _if input@ = dquote _then _(
   % packed 6 characters a word, then the terminator; tok = the first word
   get(input);
   tokKind := tkStr;
   strLen := 0;
   known := F;
   first := T;
   i := 0;
   (loop) _(
     _if input@ = eofc _then fatal(0);
     _if input@ = dquote _then _(
       c := '≡377';
       known := T; get(input)
     _)
     _else _( c := litCh; strLen := strLen+1 _);
     v31[i] := c;
     i := i+1;
     _if (i = 6) | known _then _(
       _while i < 6 _do _( v31[i] := chr(0); i := i+1 _);
       pck(v31[0], cv.a);
       putConst(w, T);
       _if first _then tok := w;
       first := F;
       i := 0;
     _);
     _if ~known _then _goto loop;
   _);
   _goto 3;
 _);
 c := input@;
 prev := c;
 _if c = eofc _then exit;
 get(input);
2:
 % as ccom's lexer: the character and the next one as one key (GOST codes,
 % c*256+d), one case for every two-character token; a third character,
 % as in <<=, is looked at in its case. op= keeps the operator in asgOp
 _case ord(c)*256 + ord(input@) _of
 2581, 2837, 6421, 3093, 22037, 20757, 20501, 19733:  % += -= *= /= %= &= |= ^=
   _( asgOp := c; prev := oASG _);
 7445: prev := chr(78);                         % <=
 7701: prev := chr(79);                         % >=
 7453, 7710: _(                                 % << >>, <<= >>=
   _if c = lt _then prev := oSHL _else prev := oSHR;
   get(input);
   _if input@ = eq _then _( asgOp := prev; prev := oASG; get(input) _);
   exit
 _);
 5397: prev := oEQ;                             % ==
 23317: prev := oNE;                            % !=
 2846: prev := oARROW;                          % ->
 2827: prev := oDEC;                            % --
 2570: prev := oINC;                            % ++
 20560: prev := oORL;                           % ||
 20817: prev := oANDL;                          % &&
 23058: prev := obrace;                         % _(
 23059: prev := cbrace                          % _)
 _end;
 _if prev = c _then _( _if c = undsc _then scanErr(1); exit _);  % one character
 get(input);
_);
(* L 3 *) _proced skipSt;                       % error recovery: past the next ; or to the closing brace or the end
 _(
 _repeat getT _until (tokKind = tk0) & ((prev = semi) | (prev = cbrace) | (prev = eofc));
 _if prev = semi _then getT;
 _);
(* L 3 *) _proced need(c:char);
 _(
 _if (tokKind = tk0) & (prev = c) _then getT
 _else prErr(sSIN, ord(c));
 _);
(* L 3 *) _function getConst(a31:alfa):int;
_var v31:int; _(
 _if a31 = O _then getConst := 0 _else _(
    mapai(a31, v31);
    getConst := pool[v31];
 _)
_);
(* L 3 *) _proced doExpr(_var e:expr);+
(* L 3 *) _proced commaExpr(_var e:expr);+
(* L 3 *) _proced binop(op:char; _var e, r:expr);+
% A constant expression of a declarator, a case label or an enum,
% evaluated now (binop and unary fold constant operands); F if it is not
% a constant. Leaves the token after it.
(* L 3 *) _function constant(_var v:int):bool;
_var e:expr; _(
 doExpr(e);
 _if (e.ek = ekCONST) & (e.ty = boolType) _then _( v := e.inv; constant := T _)
 _else _if (e.ek = ekCONST) & (e.in = _NIL) _then _( v := getConst(e.off); constant := T _)
 _else _( v := 0; constant := F _)
_);
(* L 3 *) _function typeCheck(t1, t2:idptr):bool;
_label 7355;
_var v31:@typchain; v32, v33:idptr;
(* L 4 *) _proced chain;
 _(
 new(v31);
 v31@ := [tchain, v32, v33];
 tchain := v31;
 typeCheck := typeCheck(v32, v33);
 _);

_( (* typeCheck *)
(align) _if (~modeC) | (t1 = t2)
_then _( 7355: typeCheck := T; exit _) _else
 _if t1@.k = t2@.k _then _case t1@.k _of
kSc: _(
    _if ((t1 = alfaType) & (t2 = charType))
    | ((t1 = charType) & (t2 = alfaType))
    _then _goto 7355;
_);
kRng:_if (t1@.lo = t2@.lo) & (t1@.hi = t2@.hi)
  & typeCheck(t1@.bas, t2@.bas)
  _then _goto 7355;
kPtr: _(
 _if (t1 = ptrType) | (t2 = ptrType) _then _goto 7355 _else _(
   v32 := t1@.bas;
   v33 := t2@.bas;
   _if tchain # _NIL _then _(
     v31 := tchain;
     _while v31 # _NIL _do _(
       _if (v31@.t1 = v32) & (v31@.t2 = v33)
       | (v31@.t2 = v32) & (v31@.t1 = v33) _then _goto 7355
       _else v31 := v31@.nxt;
     _);
     chain;
   _) _else _( setup(t1); chain; tchain := _NIL; rollup(t1) _);
   exit
  _)
_);
kSet: _goto 7355;
kArr: _if typeCheck(t1@.bas, t2@.bas) & typeCheck(t1@.rng, t2@.rng)
   _then _goto 7355;
kAlias: sysErr(2);
kFile:_if typeCheck(t1@.bas, t2@.bas) & (t1@.pck = t2@.pck)
  _then _goto 7355;
kRec:
_end;
typeCheck := F
_);

(*=c+ L 3 *) _function mkPtr(t:idptr):idptr;
_var p:idptr; i:int; _(
 i := 1;
 _while i <= ptrN _do _(
   _if ptrB[i] = t _then _( mkPtr := ptrT[i]; exit _);
   i := i+1
 _);
 new(p; k);
 p@ := [0, level, _NIL, t, cType, 1, kPtr];
 mkPtr := p;
_);
% t is made at level 1: its pointer type, made now, lives as long and is
% shared by every t * (mkPtr)
(* L 3 *) _proced sharePtr(t:idptr);
_var p:idptr; _(
 _if (level = '1') & (ptrN < 48) _then _(
   p := mkPtr(t);
   ptrN := ptrN+1;
   ptrB[ptrN] := t;
   ptrT[ptrN] := p
 _)
_);
(* L 3 *) _function mkArr(elt:idptr; n:int):idptr;
_var r, a:idptr; w:word; _(
 new(r; hi);
 r@ := [0, level, _NIL, intType, cType, 1, kRng, 0, n-1];
 new(a; eszoff);
 a@ := [0, level, _NIL, elt, cType, 1, kArr, r];
 _if elt@.sz = 1 _then a@.eszoff := O
 _else _(
   w.i := elt@.sz;
   orExp64(w.i, cv.i);
   putConst(w.a, F);
   a@.eszoff := w.a;
 _);
 (*=m+*)a@.sz := elt@.sz*n;
 _if elt = charType _then a@.sz := (n+5) _div 6;      % packed, six a word
 mkArr := a;
_);
(* L 3 *) _function isSpec:bool;               % the token starts a declaration
 _(
 isSpec := ((tokKind = tkWord) & ((tok = kint) | (tok = kchar) | (tok = kvoid) | (tok = kstruc)
     | (tok = kenum) | (tok = kunion) | (tok = kunsig) | (tok = kfloat) | (tok = kdoubl)))
   | ((tokKind = tkIdent) & (curId # _NIL) & (curId@.cl = cType));
 _);
% '*'... [name] ['[' n ']']...; old = the same name defined at this level
(* L 3 *) _proced mkSig(rt:idptr; _var s:idptr);+
% a function type: one word, bas the signature (a function's record or mkSig's)
(* L 3 *) _function mkFunT(sig:idptr):idptr;
_var t:idptr; _(
 new(t; k);
 t@ := [0, level, _NIL, sig, cType, 1, kFun];
 mkFunT := t;
_);
(* L 3 *) _function isFunP(t:idptr):bool;       % a pointer to a function
 _(
 isFunP := false;
 _if t # _NIL _then _if t@.k = kPtr _then _if t@.bas # _NIL _then isFunP := t@.bas@.k = kFun
 _);
% A declarator: *..., a name (or none), [...]...; or ( *... name [...]... ) ( types ),
% a pointer to a function or an array of them, as pas2c's declarators
(* L 3 *) _proced declr(base:idptr; _var nm:alfa; _var t:idptr; _var h:int; _var old:idptr);
_var d:_array [1..8] _of int; n, np:int; par:bool; sig:idptr; _(
 t := base;
 _while (tokKind = tk0) & (prev = star) _do _( t := mkPtr(t); lookup := 0; getT _);
 np := 0;
 par := (tokKind = tk0) & (prev = oparen);
 _if par _then _(
   lookup := 0; getT;
   _while (tokKind = tk0) & (prev = star) _do _( np := np+1; lookup := 0; getT _);
 _);
 nm := O; h := 0; old := _NIL;
 _if tokKind = tkIdent _then _(
   nm := tok; h := hash;
   _if known _then old := curId;
   getT;
 _);
 n := 0;
 _while (tokKind = tk0) & (prev = obrack) _do _(
   getT;
   _if n = 8 _then prErr(sOPIS, 4)
   _else _if (tokKind = tk0) & (prev = cbrack) _then _( n := n+1; d[n] := 0 _)
   _else _(
     n := n+1;
     _if ~constant(d[n]) _then prErr(sOPIS, 4);
   _);
   need(cbrack);
 _);
 _if par _then _(
   need(cparen);                                % (name)(...) is the function name itself
   _if (np > 0) & (tokKind = tk0) & (prev = oparen) _then _( mkSig(t, sig); t := mkFunT(sig) _);
   _while np > 0 _do _( t := mkPtr(t); np := np-1 _);
 _);
 _while n > 0 _do _( t := mkArr(t, d[n]); n := n-1 _);
_);
% Declaration specifiers: int, char, void (t = nil), struct, a typedef name.
% Reads the next token with lookup 0, for a declarator name.
(*=c- L 3 *) _proced spec(_var t:idptr);
_var r, f, ft, ft2, old, g, bt:idptr; nm, fn:alfa; sz, h, bs, i, bl, bw, k:int; more, un, brace:bool;
(*=c+*)
% as ccom's readTag: the tag after struct, union or enum, if any, in nm, its
% bucket in h and its entry in r; brace: a body follows. The body enters
% (or completes) the tag of its own scope only, else the innermost is used
(* L 4 *) _proced readTg;
 _(
 lookup := 4;
 getT;
 nm := O; h := 0; r := _NIL;
 _if tokKind = tkIdent _then _( nm := tok; h := hash; r := curId; lookup := 0; getT _);
 brace := (tokKind = tk0) & (prev = obrace);
 _if ~brace & (nm = O) _then prErr(sOPIS, 5);
 _if brace & (r # _NIL) _then
   _if (r@.lev # level) | ~(r >= scopeM) _then r := _NIL;
 _);
_( (* spec *)
 _if tokKind = tkIdent _then _(
   _if isSpec _then t := curId@.bas             % a typedef name
   _else _( prErr(sOPIS, 6); t := intType _)
 _) _else _if tok = kint _then t := intType
 _else _if (tok = kfloat) | (tok = kdoubl) _then t := realType  % one real type
 _else _if tok = kunsig _then _(                % unsigned [int]
   t := alfaType;
   lookup := 0;
   getT;
   _if (tokKind # tkWord) | (tok # kint) _then exit
 _)
 _else _if tok = kchar _then t := charType
 _else _if tok = kvoid _then t := _NIL
 _else _if tok = kenum _then _(                 % enum [tag] [_( name [= c], ... _)]: int
   readTg;
   t := intType;
   _if ~brace _then _(
     _if r # _NIL _then _( _if r@.k = kRec _then t := r _)
     _else _if nm # O _then prErr(sOPIS, 6);
     exit
   _);
   _if r # _NIL _then prErr(sOPIS, 1)
   _else _if nm # O _then _(                    % the tag is another name of int
     new(r; k);
     r@ := [nm, level, idTable[h], intType, cType, 1, kAlias];
     idTable[h] := r;
   _);
   sz := 0;
   lookup := 0;
   getT;
   _while tokKind = tkIdent _do _(
     _if known _then prErr(sOPIS, 1);
     nm := tok; h := hash;
     getT;
     _if (tokKind = tk0) & (prev = eq) _then _(
       getT;
       _if ~constant(sz) _then prErr(sOPIS, 11);
     _);
     new(r; eoff);                              % 6 words: eoff is the first
     r@ := [nm, level, idTable[h], _NIL, cConst];
     idTable[h] := r;
     cv.i := sz;
     putConst(nm, false);
     r@.eoff := nm;
     sz := sz+1;
     _if (tokKind = tk0) & (prev = comma) _then _( lookup := 0; getT _);
   _);
   _if (tokKind # tk0) | (prev # cbrace) _then prErr(sSIN, ord(cbrace));
 _) _else _(                                    % struct|union [tag] [_( fields _)]
   un := tok = kunion;
   readTg;
   _if brace _then _(
     % a tag used before in this scope (sz = -1) is completed in place
     _if r # _NIL _then _if (r@.k # kRec) | (r@.sz # -1) _then _(
       prErr(sOPIS, 1);
       r := _NIL; nm := O
     _);
     _if r = _NIL _then _(
       new(r; k);
       _if nm = O _then r@ := [nm, level, _NIL, _NIL, cType, 0, kRec]
       _else _( r@ := [nm, level, idTable[h], _NIL, cType, 0, kRec]; idTable[h] := r _);
       sharePtr(r);
     _);
     sz := 0;
     bl := 0;                                   % bits left in the word of bit fields
     getT;
     _while (tokKind # tk0) | ((prev # cbrace) & (prev # eofc)) _do _(
       spec(ft);
       _repeat
         _if (tokKind = tk0) & (prev = colon) _then _( fn := O; ft2 := ft _)  % unnamed
         _else declr(ft, fn, ft2, h, old);
         _if ft2 = _NIL _then _( prErr(sOPIS, 2); ft2 := intType _);
         _if (tokKind = tk0) & (prev = colon) _then _(
           % a bit field, as pas2c: from the high end of a word down; one
           % that does not fit starts the next word, an ordinary member
           % ends the run, width 0 too. Its type is a kRng over the declared
           % type, lo the shift of its low bit, hi its width (1..40)
           getT;
           _if ~constant(i) _then prErr(sOPIS, 27)
           _else _if (ft2 # intType) & (ft2 # charType) & (ft2 # alfaType) & (ft2@.k # kPtr)
           _then prErr(sOPIS, 28)
           _else _if (i < 0) | (i > 40) | ((i = 0) & (fn # O)) _then prErr(sOPIS, 29)
           _else _if (ft2@.k = kPtr) & (i # 15) _then prErr(sOPIS, 29)  % a pointer: :15
           _else _if i = 0 _then bl := 0
           _else _(
             _if un _then _( bs := 0; k := 48-i; _if sz < 1 _then sz := 1 _)
             _else _(
               _if i > bl _then _( bw := sz; sz := sz+1; bl := 48 _);
               bl := bl-i;
               k := bl;
               bs := bw
             _);
             _if fn # O _then _(
               new(bt);
               bt@ := [O, level, _NIL, ft2, cType, 1, kRng];
               bt@.lo := k;
               bt@.hi := i;
               new(f; fld8);
               f@ := [fn, level, idTabA[h], _NIL, cField, _NIL, , r];
               idTabA[h] := f;
               f@.fld6 := bt;
               f@.hi := bs;
             _)
           _)
         _) _else _(
         bl := 0;
         _if un _then bs := 0 _else bs := sz;     % the offset of this member
         _if (fn = O) & (ft2@.k = kRec) _then _(  % an anonymous struct or union:
           i := 0;                              % its fields become ours
           _while i <= 127 _do _(
             f := idTabA[i];
             _while f # _NIL _do _(
               _if (f@.cl = cField) & (f@.fld7 = ft2) _then _(
                 new(g; fld8);
                 g@ := [f@.nm, level, idTabA[i], _NIL, cField, _NIL, , r];
                 idTabA[i] := g;
                 g@.fld6 := f@.fld6;
                 g@.hi := f@.hi+bs;
               _);
               f := f@.nxt;
             _);
             i := i+1;
           _);
         _) _else _(
           new(f; fld8);
           f@ := [fn, level, idTabA[h], _NIL, cField, _NIL, , r];
           idTabA[h] := f;
           f@.fld6 := ft2;
           f@.hi := bs;
         _);
         _if ~un _then sz := sz+ft2@.sz
         _else _if ft2@.sz > sz _then sz := ft2@.sz;
         _);
         more := (tokKind = tk0) & (prev = comma);
         _if more _then _( lookup := 0; getT _)
       _until ~more;
       need(semi);
     _);
     r@.sz := sz;
   _) _else _(
     t := intType;
     _if nm = O _then exit;
     _if r = _NIL _then _(                      % not defined yet: incomplete
       new(r; k);
       r@ := [nm, level, idTable[h], _NIL, cType, -1, kRec];
       idTable[h] := r;
       sharePtr(r);
     _);
     _if r@.k = kRec _then t := r;              % else an enum's tag
     exit
   _);
   t := r;
 _);
 lookup := 0;
 getT;
_);
   (* L 3 *) _proced replace(list:pInst; src, dst:alfa);
_var p:pInst; _(
 p := list;
 _while p # _NIL _do _with p@ _do _(
   _if a = src _then a := dst;
   p := nxt;
 _)
_);
% e (ek3, inverted) ends in a jump to e.off, where it goes on when true, and
% would be followed by ПБ lab; e.off: invert that jump to lab instead, as
% ccom's branch over a uj
(* L 3 *) _function flipJ(_var e:expr; lab:alfa):bool;
_var p:pInst; _(
 flipJ := false;
 p := e.in;
 _if p # _NIL _then
 _if ((p@.op = 'У0') | (p@.op = 'У1') | (p@.op = 'И0') | (p@.op = 'И1')) & (p@.a = e.off) _then _(
   _if p@.op = 'У0' _then p@.op := 'У1' _else _if p@.op = 'У1' _then p@.op := 'У0'
   _else _if p@.op = 'И0' _then p@.op := 'И1' _else p@.op := 'И0';
   p@.a := lab;
   flipJ := true
 _)
_);
% some node of list p still jumps to (or loads from) label l
(* L 3 *) _function labUsed(p:pInst; l:alfa):bool;
 _(
 labUsed := false;
 _while p # _NIL _do _(
   _if p@.a = l _then _( labUsed := true; exit _);
   p := p@.nxt
 _)
 _);
(* L 3 *) _proced mkInst(_var i:pInst);
 _(
 new(i);
 _if i = _NIL _then sysErr(0);
_);
(* L 3 *) _proced form1(n:int; _var ret:expr);
_label 11523, 11525, 11631, 11703, 11735;
_var v31, cur:pInst; v33:alfa;
(* L 4 *) _proced addInst;
_(
 mkInst(cur);
 cur@ := [ ret.in, reqAU ];
 ret.in := cur;
_);
_( (* form1 *) (*=a0*)
(a) addInst;
_with cur@ _do _case n _of
0: _( a := zero;
11523: op := XTA;
11525: m := basReg;
_);
1: _(a := one; _goto 11523 _);
2: _(a := one; au := auINT; op := 'СР'; _goto 11525 _); (* ineff *)
3: _(
 cur@ := [, , ret.reg, XTA, ret.off];
 ret.ek := ek3;
 _if (ret.reg = O)
 & (ret.off # O)
 & (nxt@.op # 'ИА')
 & (nxt@.op # 'ИК') _then m := basReg;
_);
4: _(
 a := 'ТR';
 au := auSETINT;
 _goto 11703;
_);
5: _(
cur@ := [, 1, basReg, 'АУ', curOff];
 form1(fIMUL, ret);
_);
6: cur@ := [, 1, 0, 'ИЗ', 'ЧМ1'];
7: cur@ := [, , ret.reg, 'АВ', ret.off];
8: cur@ := [, , 0, XTA, 0];
9, 14: sysErr(5);
10: cur@ := [, , '17', XTA, ret.off];
11: 11631: _( cur@ := [, , '15', 'ПА', 0]; addInst; cur@ := [, , 0, 'ВИ', '15'] _);
12: _( cur@ := [, , ret.reg, 'ИА', ret.off]; addInst; cur@ := [, , '15', 'ПА', 0] _);
13: cur@ := [, , '11', 'ПА', 0];
15: cur@ := [, 2, 0, 'РА', '23'];
16: _( op := 'ЛС'; a := 'Z64'; m := O_); (* inefficient *)
17: _if modeM _then _(
   cur@ := [, 1, , , 'ЦУ'];
   11703:
   cur@ := [, , '16', 'ПВ'];
 _) _else cur@ := [, , 0, 'МР', '30'];
18: _(   cur@ := [, 4, , , 'R']; _goto 11703 _);
19: cur@ := [, , '17', 'ЗЧ', 0];
20: cur@ := [, , basReg, 'ЛУ', one];
21: _( v33 := 'АС';
11735:
cur@ := [, 1, 0, v33, one] _);
22: _( v33 := 'АВ'; _goto 11735_);
23: _(
  _if (ret.reg # O) | (ret.off # O) _then _(
   cur@ := [, , ret.reg, 'ИА', ret.off];
   addInst;
 _) _else _if (ret.in@.nxt # _NIL) & (ret.in@.nxt@.op = 'ИК') _then_(
 v31 := ret.in;
 ret.in := v31@.nxt;
 ret.in@.op := XTA;
 ret.ek := ek3;
 v31 := ret.in;
 _if (v31@.m = '17') & (v31@.a = O) _then _(
   v31 := v31@.nxt;
   _if (v31@.m = '17') & (v31@.a = O) & (v31@.op = 'ЗЧ') _then
    ret.in := v31@.nxt;
 _);
 exit
 _);
 _goto 11631
_);
24: _(
 cur@ := [,2, ret.ty@.lev, 'ИА', ret.ty@.hi];
 addInst;
 cur@ := [, , '12', 'ПА', 0];
 addInst;
 cur@ := [, , '16', 'ПВ', 'ВП7'];
_);
25:cur@ := [, , level, 'ИК', v2B];
26:cur@ := [, , 0, 0, 0];
27: _( op := 'СМ';
putConst(a, F);
m := basReg _);
28: cur@:= [, , basReg, 'ЛУ', curOff]
_end; (* 12127 *)
_);
(* L 3 *) _proced form2(f:int; _var ret:expr; arg:alfa);
_label 12164, 12166, 12205, 12211, 12240, 12242, 12355;
_var cur:pInst; v32:alfa; curlev, tolev:int;
(* L 4 *) _proced addInst;
 _(
 mkInst(cur);
 cur@ := [ret.in, 0];
 ret.in := cur;
 _);
_( (* form2 *)
 _if (f > 23) _then sysErr(4);
 _if (f # fFIXRT) _then addInst;
 _with cur@ _do _case f _of
 fLAB:cur@ := [, , label, , arg];
 fGOTO: _(
  op := 'ПБ';
12164:
 m := basReg;
12166:
 a := arg;
 _);
 fU1A:_( op := 'У1'; _goto 12164 _);
 fUZA:_( op := 'У0'; _goto 12164 _);
 fCMD: cur@ := [, reqAU, ret.reg, arg, ret.off];
 fVTM15: 12205: _( m := '15'; op := 'ПА'; _goto 12166 _);
 fBCALL: 12211: _(
   _if modeX _then _( m := '10'; op := 'ИА'; a := O; addInst_); (*ineff*)
   _if f = 8 _then _goto 12205 _else _goto 12240;
 _);
 6, 13, 18, 21: sysErr(f);
 fBVTM15: _goto 12211;
 fSTKOP: cur@ := [, ,  '17', arg, 0];
 fPUSH: _( m := '17'; op := 'ЗЧ'; _goto 12166 _);
 fCALL: 12240: _( m := '16'; 12242: op := 'ПВ'; _goto 12166 _);
 fFIXRT: _if level = arg _then exit
 _else _(
   mapai(level, curlev);
   mapai(arg, tolev);
   addInst;
   _if tolev+1 = curlev _then cur@ := [, , '13', 'ПИ', level]
   _else _(
     arg := rets[curlev,tolev];
     _if arg = O _then _(
       TNL(arg);
       rets[curlev,tolev] := arg;
     _);
     _goto 12211
   _)
 _);
 fST11: _( m := '11'; op := 'ЗЧ'; _goto 12166 _);
 fVJM14: _( m := '14'; _goto 12242 _);
 fSETREG: _(                                     % immediate
  cur@ := [, , ret.reg, 'ИА', ret.off];
  addInst;
  cur@ := [, , arg, 'ПА', 0];
  dump(ret.in);
 _);
 fEQ:_( op := 'СР'; m := O; _goto 12166_);
 fMATH: cur@ := [, ,0, 'Э050', arg];
 fMVSTK:cur@ := [, , '17', 'СА', arg];
 fOVFL: _(
  cur@ := [,1, '15', 'ПА', 'ОV'];
   addInst;
   mapia(lineNum, v32);
   cur@ := [, , '14', 'ПА', v32];
 12355: addInst;
 _goto 12211;
 _);
 fCALL1: _(
 cur@ := [, , ret.reg, XTA, ret.off];
 ret.ek := ek3;
 _goto 12355
 _)
 _end; (* 12421 *)
_);
(* L 3 *) _proced P12422(a31, a32:alfa; a33: int; _var ret:expr);
_var v31:pInst; v32:alfa; _(
 mkInst(v31);
 mapia(a33, v32);
 v31@ := [ ret.in, 0, a31, a32, v32];
 ret.in := v31;
_);
(* L 3 *) _proced L12445(_var ret:expr);
_var v31:int; _(
 v31 := 23;
 _with ret _do _if ty@.k = kFile _then _(
   _if inv = 1 _then  v31 := 3
   _else _if reg = O _then _(
     _if off = '7' _then v31 := 0
     _else _if off = '10' _then _(
       v31 := 3;
       reg := O;
       off := 'Z64';
     _)
   _)
 _);
  form1(v31, ret);
 _);
(* L 3 *) _proced store(_var ret:expr);
_(
 _if ret.ek = ek2 _then _(
   putInsn('17ЗЧ');
   form2(fSETREG, ret, '15');
   putInsn('17СЧ'); putInsn('15ЗЧ');
   exit
 _);
 form2(fCMD, ret, 'ЗЧ');
 dump(ret.in);
_);
% A condition as 0 or 1 in A, as pas2c's COND2INT: one instruction that
% dump expands (see c2iM there). j is the jump on false ('У0'/'У1') to a
% new label, or else lab is the label the list jumps to: on false when j
% is '0', on true when j is '1'.
(* L 3 *) _proced c2int(j, lab:alfa; _var ret:expr);
_var c:pInst; _(
 mkInst(c);
 c@ := [ret.in, auANY, c2iM, j, lab];
 ret.in := c;
_);
(* L 3 *) _proced load(_var ret:expr);
_(
 _with ret _do _if ty = boolType _then _case ek _of
 ekCONST: _if inv = 0 _then form1(0, ret) _else form1(1, ret);
 ek1: _(  form1(fLD, ret); _if inv # 0 _then form1(2, ret) _);
 ek2:  _if off # label _then _(
   _if inv = 0 _then c2int('У0', O, ret) _else c2int('У1', O, ret)
  _) _else _if inv # 0 _then form1(2, ret);
 ek3: _if inv = 0 _then c2int(O, off, ret) _else c2int('1', off, ret)
 _end _else _( (* 12624 *)
   _if ek # ek3 _then _(
    form1(fLD, ret);
    ek := ek3;
    exit
   _)
  _);
 ret.ek := ek3
 _);
(* L 3 *) _proced L12635(_var ret:expr);
_(
 load(ret);
 dump(ret.in);
_);
% dump a statement's list, holding a final call (hold); not after a ИК/ИА
% prefix, whose C a ПА would take
(* L 3 *) _proced dumpH(p:pInst);
_var q:pInst; _(
 _if p # _NIL _then _if (p@.op = 'ПВ') & (p@.a # O) & (p@.m # O) _then _(
   q := p@.nxt;
   _if q # _NIL _then _if (q@.op = 'ИК') | (q@.op = 'ИА') _then _( dump(p); exit _);
   dump(q);
   hold(p@.m, p@.a);
   exit
 _);
 dump(p)
_);
(* L 3 *) _proced append(what:pinst; _var where:pinst);
_var i:pinst; _(
 _if where = _NIL _then where := what
 _else _(
   i := where;
   _while i@.nxt # _NIL _do i := i@.nxt;
   i@.nxt := what;
 _)
_);
(* L 3 *) _proced appInst(_var src, dst:expr);
_(
  append(src.in, dst.in);
_);
(* L 3 *) _proced P12713(_var a31, a32: expr; a33:alfa);
_(
  load(a31);
  form1(fPSH, a31);
  load(a32);
  form2(fVJM14, a32, a33);
  append(a31.in, a32.in);
  a31.in := a32.in;
_);
(* L 3 *) _proced apply(arg:alfa; stack:bool; _var e1, e2:expr; au:int);
_label 12747, 12752, 12775, 13013, 13045;
 _(
 _case e1.ek _of
 ekCONST, ek1: _case e2.ek _of
   ekCONST, ek1: 12747: _(
   form1(fLD, e1);
 12752:
 append(e1.in, e2.in);
 reqAU := au;
 form2(fCMD, e2, arg);
 e1 := [3, , , , e2.in, 0];
   _);
   ek2: _(
   form1(fLD, e2);
   _if stack _then _(
  12775:
   append(e2.in, e1.in);
 reqAU := au;
 form2(fCMD, e1, arg);
 e1 := [3, , , , , 0];
 _) _else 13013: _(
  form1(fPSH, e2);
  _if e1.ek # ek3 _then  form1(fLD, e1);
  e1.off := O;
  e1.reg := '17';
  _goto 12775;
 _); (* 13027 *)
   _);
   ek3:_if stack _then _goto 12775 _else _goto 13013
 _end;
 ek2: _case e2.ek _of
   ekCONST,ek1: _goto 12747;
   ek2: 13045: _( form1(fLD, e2); _goto 13013 _);
   ek3: _goto 13013 _end;
 ek3: _case e2.ek _of
   ekCONST, ek1: _goto 12752;
   ek2: _goto 13045;
   ek3: _goto 13013
   _end
 _end;
 reqAU := 0
_);
(* L 3 *) _proced P13176(a31:bool; _var a32, a33:expr);
_label 13246, 13261, 13323, 13462;
_var v31:alfa; v32:int; v33:expr; _(
 _if a31 _then _(
   a32.inv := ord(odd(a32.inv+1));
   a33.inv := ord(odd(a33.inv+1));
 _);
 _case a32.ek _of
 ekCONST: (* 13213 *) _case a33.ek _of
   ekCONST: _if a32.inv+a33.inv # 2 _then a32.inv := 0;
   ek1, ek2, ek3: _if a32.inv = 0 _then a33.in := _NIL _else a32 := a33
 _end;
 ek1: (* 13245 *) _case a33.ek _of
   ekCONST: 13246: _if a33.inv = 0 _then a32 := [0, , , , _NIL, 0];
   ek1, ek2: _( form1(fLD, a32);
     13261: _if a32.inv = 0 _then v32 := 3 _else v32 := 2;
     TNL(v31);
     form2(v32, a32, v31);
     _if a33.ek = ek1 _then form1(fLD, a33);
     _if a33.inv = 0 _then v32 := 3 _else v32 := 2;
     form2(v32, a33, v31);
     appInst(a32, a33);
     a32.in := a33.in;
     a32 := [3, v31, , , , 0];
   _);
   ek3: 13323: _(
   _if a32.inv = 0 _then v32 := 3 _else v32 := 2;
   _if a33.inv = 0 _then _(
    _if a32.ek = ek1 _then form1(fLD, a32);
    form2(v32, a32, a33.off);
    a32.off := a33.off;
   _) _else _(
    TNL(v31);
    _if ~flipJ(a33, v31) _then _( form2(fGOTO, a33, v31); form2(fLAB, a33, a33.off) _)
    _else _if labUsed(a33.in, a33.off) _then form2(fLAB, a33, a33.off);
    _if a32.ek = ek1 _then form1(fLD, a32);
    form2(v32, a32, v31);
    a32.off := v31;
   _);
   appInst(a33, a32);
   a32 := [3, , , , , 0];
  _)
 _end;
 ek2: (* 13407 *) _case a33.ek _of
   ekCONST: _goto 13246;
   ek1, ek2: _goto 13261;
   ek3: _goto 13323
 _end;
 ek3: (* 13422 *) _case a33.ek _of
   ekCONST: _goto 13246;
   ek1, ek2: _(
   v33 := a32;
   a32 := a33;
   a33 := v33;
   _goto 13323;
   _);
   ek3:
   _if a33.inv = a32.inv _then _(
    _if a33.inv = 0 _then _(
     replace(a33.in, a33.off, a32.off);
     13462:
     appInst(a32, a33);
     a32.in := a33.in;
    _) _else _(
     TNL(v31);
     form2(fGOTO, a32, v31);
     form2(fLAB, a32, a32.off);
     form2(fLAB, a33, v31);
     appInst(a32, a33);
     a32 := [, a33.off, , , a33.in];
 _)
 _) _else _(
  _if a32.inv = 0 _then _(
   form2(fGOTO, a33, a32.off);
   form2(fLAB, a33, a33.off);
  _) _else _(
   form2(fGOTO, a32, a33.off);
   form2(fLAB, a32, a32.off);
   a32.off := a33.off;
  _);
  a32.inv := 0;
  _goto 13462;
 _)
 _end
 _end;
 _if a31 _then a32.inv := ord(odd(a32.inv+1));
_);
(* L 3 *) _proced L13566(_var a31:alfa);
 _(
 _if curLab # O _then a31 := curLab
 _else _(
   TNL(a31);
   cmd(cLAB, a31);
 _)
 _);
% the next register for a pointer pinned at this level, M(level+1) and up,
% three at most: the entry saves them in frame words 3..5 (Zik), as the
% display register above this level that a nested function sets or a
% deeper caller's; АДСИС gives back every register it uses
% (tests/pascal/nestwrite)
% a pointer register may hold, as ccom's isWordPtr: not to char, void or a
% function
(* L 3 *) _function isWPtr(t:idptr):bool;
 _(
 isWPtr := false;
 _if t@.k = kPtr _then _if (t@.bas # _NIL) & (t@.bas # charType) _then
   isWPtr := t@.bas@.k # kFun
 _);
(* L 3 *) _function pinNew:int;
_var k:int; _(
 mapai(level, k);
 pinR := pinR+1;
 _if pinR > pinMx _then pinMx := pinR;
 pinNew := k+pinR
_);
(* L 3 *) _function pinReg(_var e:expr):alfa;
_var k:int; r:alfa; _(
 r := O;
 _if (e.ek = ek1) & (e.in = _NIL) & (e.reg = level) & (e.inv = 0) _then _(
   k := pinB+1;
   _while k <= pinN _do _(
     _if (pinV[k]@.off = e.off) & (pinV[k]@.bas # _NIL) _then mapia(ord(pinV[k]@.bas), r);
     k := k+1
   _)
 _);
 pinReg := r
_);
% e is assigned (n = 19) or its address taken (17): error n if it is a
% register pointer of an enclosing function, whose register would keep the
% old value (only its word is in reach here)
(*=c- L 3 *) _proced pinOut(_var e:expr; n:int);
_var k:int; _(
 _if (e.ek = ek1) & (e.in = _NIL) & (e.reg # level) _then _(
   k := pinB;
   _while k > 0 _do _(
     _if (pinV[k]@.off = e.off) & (pinV[k]@.lev = e.reg) & (pinV[k]@.bas # _NIL) _then prErr(sVYR, n);
     k := k-1
   _)
 _)
_);
(*=c+ L 3 *) _proced P13734(_var a31, a32:expr);   % a31 := a32
_var v31:int; v32:alfa; v33, v34:pinst; _(
 v31 := a31.ty@.sz;
 _if (v31 = 1) _then _(
  _if (a31.ek = ek2) & (a31.in@.op = 'ИК') _then _(
   v33 := a31.in;
   _while (v33@.op = 'ИК') _do _( v34 := v33; v33 := v33@.nxt _);
   append(v33, a32.in);
   L12635(a32);
   v34@.nxt := _NIL;
   a31.ek := ek1;
   store(a31);
  _) _else _(
   v32 := pinReg(a31);                          % before store builds a31's list
   _if pinB > 0 _then pinOut(a31, 19);
   L12635(a32);
   store(a31);
   _if v32 # O _then putIarg('УИ', v32);        % a pinned pointer: its register too
  _)
 _) _else _(
  v31 := v31-1;
  mapia(v31, v32);
  form2(fSETREG, a32, '12');
  form2(fSETREG, a31, '14');
  cmd(cCOPY, v32);                               % multi-word copy
 _)
_);
(* L 4 *) _proced condJump(_var a41:expr; a42:alfa);   % to a42 if a41 is false
_label 22750;
_var u:bool;
_(
 _case a41.ek _of
 ekCONST:  _if a41.inv = 0 _then  cmd(cGOTO, a42);
 ek2: _goto 22750;
 ek1: _(
   form1(fLD, a41);
22750:
   dump(a41.in);
   cmd(3-a41.inv, a42);
 _);
 ek3: _if a41.inv = 0 _then _(
   replace(a41.in, a41.off, a42);
   dump(a41.in);
 _) _else _(
   u := flipJ(a41, a42);
   dump(a41.in);
   _if ~u _then cmd(cGOTO, a42);
   _if ~u | labUsed(a41.in, a41.off) _then cmd(cLAB, a41.off);
 _)
 _end
_);
(* L 3 *) _proced emit(_var e:expr; au:int; m, op, a:alfa);
_var p:pInst; _(
 mkInst(p);
 p@ := [e.in, au, m, op, a];
 e.in := p;
_);
% A store to a pinned pointer (its value still in A) also sets its register,
% as ccom's p = e (its frame word stays the spill slot for calls)
(* L 3 *) _proced pinSet(_var e, l:expr);
_var r:alfa; _(
 r := pinReg(e);
 _if r # O _then emit(l, auANY, O, 'УИ', r)
_);
% A pinned pointer as a condition, true when not null: its register is
% tested itself, r И0 to the false label (ПИО, as ccom's if (p)), with A and
% the AU mode left as they are; an ek3 condition, which ! inverts
(* L 3 *) _function pinCnd(_var e, p:expr):bool;
_var r, l:alfa; q:expr; _(
 r := pinReg(p);
 pinCnd := r # O;
 _if r # O _then _(
   TNL(l);
   q.in := _NIL;
   emit(q, auANY, r, 'И0', l);
   e := [ek3, l, O, boolType, q.in, 0];
 _)
_);
(* L 3 *) _proced cnst(_var e:expr; v:int; t:idptr);
 _(
 cv.i := v;
 e := [ekCONST, O, 0, t, _NIL, 0];
 putConst(e.off, F);
 _);
% A bit field's type: a kRng (see spec)
(* L 3 *) _function isBits(t:idptr):bool;
 _( isBits := false; _if t # _NIL _then isBits := t@.k = kRng _);
% 2^w-1, the mask of a field of w bits: all1 >> (48-w), as pas2c
(* L 3 *) _function bitMask(w:int):int;
 _( bitMask := shw(all1, 112-w) _);
(* L 3 *) _proced toInt(_var e:expr);+
% A value as a real: an int through АДСИС's R, which leaves real mode
(* L 3 *) _proced toReal(_var e:expr);
_var x:word; _(
 _if e.ty = realType _then exit;
 toInt(e);
 _if (e.ek = ekCONST) & (e.in = _NIL) _then _(
   x.r := getConst(e.off);
   cnst(e, x.i, realType)
 _) _else _(
   load(e);
   form1(fTOREAL, e);
   e.ty := realType
 _)
_);
% A value for a place of type t (assignment, argument, result)
(* L 3 *) _proced conv(t:idptr; _var e:expr);
 _( _if t = realType _then toReal(e) _else toInt(e) _);
% A byte lvalue (a char of a packed array or under a char *) is the
% expression of its byte address, word*6+k, marked with inv = 5;
% the helpers ЛБ and ЗБ load and store it.
(* L 3 *) _proced useByte;
 _(
 _if ~bytes _then _(
   bytes := T;
   cv.i := inverse(6); putConst(inv6, F);
   cv.i := 4000000000000060B; putConst(c48, F);     % 48 and -48, exponent 0100
   cv.i := 4037777777777720B; putConst(cM48, F);
   cv.i := 255; putConst(c377, F);
   cv.i := 7760000000000000B; putConst(cHi, F);    % 0377 << 40
 _)
 _);
% the address of an lvalue, in A; of a char, the byte address
% a word address in e times 6, its byte address: it is not negative, so
% multiplied in line as index does, without ЦУ
(* L 3 *) _proced byteA(_var e:expr);
_var w:word; _(
 load(e);
 w.i := 6;
 orExp64(w.i, cv.i);
 putConst(w.a, F);
 curOff := w.a;
 form1(5, e);
 e.in@ := [, , 0, 'МР', '30'];
_);
(* L 3 *) _proced addr(_var e:expr);
_var r:expr; isCh:bool; _(
 _if e.inv = 5 _then _(
   e.inv := 0;
   load(e);
   e.ty := mkPtr(charType);
   exit
 _);
 _if (e.ek # ek1) & (e.ek # ek2) _then prErr(sVYR, 1);
 _if isBits(e.ty) _then prErr(sVYR, 16);         % & of a bit field
 isCh := e.ty = charType;
 L12445(e);
 e.ek := ek3;
 e.inv := 0;
 _if isCh _then _(                              % a char word: its low byte
   byteA(e);
   e.ty := intType;
   cnst(r, 5, intType);
   binop(plus, e, r);
   e.ty := mkPtr(charType);
 _) _else e.ty := mkPtr(e.ty);
 _);
% an arithmetic value: a condition becomes 0 or 1, an array its address
(* L 3 *) _proced toInt(* _var e:expr *)+
_var r, e2b:expr; x:word; n:int; _(
 _if e.ty = realType _then _(                   % toward zero, as C: TR(|x|), sign of x
   _if (e.ek = ekCONST) & (e.in = _NIL) _then _(
     x.i := getConst(e.off);
     _if x.r < 0.0 _then n := -trunc(-x.r) _else n := trunc(x.r);
     cnst(e, n, intType)
   _) _else _(
     load(e);
     form1(fPSH, e);
     emit(e, auFL, O, 'МВ', O);
     form1(fTRUNC, e);
     emit(e, auINT, '17', 'ИЗ', O);
     e.ty := intType
   _)
 _) _else _if isBits(e.ty) _then _(              % word >> shift, & mask
   n := e.ty@.lo;
   x.i := e.ty@.hi;
   r.ty := e.ty@.bas;
   e.ty := intType;
   load(e);
   _if n > 0 _then P12422(O, 'СД', 64+n, e);
   _if n+x.i < 48 _then _( cnst(e2b, bitMask(x.i), intType); apply('ЛУ', T, e, e2b, 0) _);
   e.ty := r.ty;
   e.ek := ek3;
   e.inv := 0
 _) _else _if e.inv = 5 _then _(                         % load a byte
   useByte;
   e.inv := 0;
   load(e);
   form2(fVJM14, e, 'ЛБ');
   e.in@.au := auSETINT;
   e.ek := ek3;
   e.ty := charType;
 _) _else _if e.ty = _NIL _then _( prErr(sVYR, 2); e.ty := intType _)
 _else _if e.ty = boolType _then _(
   _if e.ek = ekCONST _then cnst(e, e.inv, intType) _else _( load(e); e.ty := intType _)
 _)
 _else _if e.ty@.k = kArr _then _(
   _if e.ty@.bas = charType _then _(            % a char array: a byte pointer
     addr(e);
     byteA(e);
     e.ty := mkPtr(charType);
   _) _else _( addr(e); e.ty := mkPtr(e.ty@.bas@.bas) _)
 _) _else _if e.ty@.k = kRec _then prErr(sVYR, 3);
 _);
% as ccom's zeroTest and omegaIsZeroTest: x != 0 is x, when x is an int
% or a pointer still in memory, whose load, a СЧ, leaves the logical omega,
% or computed in A by an instruction that leaves it (СЧ, ЛУ, ЛС, СР, СД,
% ВИ), so the jump (or ! as a value) needs no СР 0 first. Not a char
% (false at 0377), a bit field or a real
(* L 3 *) _function omegaL(op:alfa):bool;
 _( omegaL := (op = XTA) | (op = 'ЛУ') | (op = 'ЛС') | (op = 'СР') | (op = 'СД') | (op = 'ВИ') _);
(* L 3 *) _function zeroT(_var e:expr):bool;
_var ok:bool; op:alfa; _(
 zeroT := false;
 _if (e.inv = 0) & (e.ty # _NIL) _then
 _if (e.ty # charType) & (e.ty # realType) & ~isBits(e.ty) _then
 _if (e.ty@.k = kSc) | (e.ty@.k = kPtr) _then _(
   ok := e.ek = ek1;
   _if (e.ek = ek3) & (e.in # _NIL) _then _(
     ok := omegaL(e.in@.op)
   _);
   _if ok _then _(
     _if e.ek = ek1 _then form1(fLD, e);
     e.ek := ek2; e.off := O; e.ty := boolType; e.inv := 0;
     zeroT := true
   _)
 _)
_);
(* L 3 *) _proced rel(op:char; _var e, r:expr);  % comparison: a condition in e
_var oc, v32:int; v34, rl:bool; v35:alfa; _(
 _if (op = oNE) | (op = oEQ) _then _(            % p != 0, 0 == p: the register
   _if r.ek = ekCONST _then _if getConst(r.off) = 0 _then _if pinCnd(e, e) _then _(
     _if op = oEQ _then e.inv := 1;
     exit
   _);
   _if e.ek = ekCONST _then _if getConst(e.off) = 0 _then _if pinCnd(e, r) _then _(
     _if op = oEQ _then e.inv := 1;
     exit
   _);
   _if r.ek = ekCONST _then _if getConst(r.off) = 0 _then _if zeroT(e) _then _(
     _if op = oEQ _then e.inv := 1;
     exit
   _);
   _if e.ek = ekCONST _then _if getConst(e.off) = 0 _then _if zeroT(r) _then _(
     e := r;
     _if op = oEQ _then e.inv := 1;
     exit
   _)
 _);
 rl := (e.ty = realType) | (r.ty = realType);
 _if rl _then _( toReal(e); toReal(r) _);
 _if op = oNE _then oc := 0 _else _if op = oEQ _then oc := 1
 _else _if op = lt _then oc := 2 _else _if op = chr(79) _then oc := 3
 _else _if op = gt _then oc := 4 _else oc := 5;
 _case oc _of
 0, 1: _( v35 := 'СР'; v34 := T _);
 2, 3: _( v35 := 'АВ'; v34 := F; oc := oc-2 _);
 4, 5: _( v35 := 'ОВ'; v34 := F; oc := oc-4 _)
 _end;
 % reals as Pascal-autocode: == and != compare the words; < and >
 % subtract in real mode, and РА 23 (fAU23) is integer mode again with an
 % additive mode for the jump, so that the sign still decides the jump
 _if rl & (v35 # 'СР') _then _( apply(v35, v34, e, r, auFL); form1(fAU23, e) _)
 _else apply(v35, v34, e, r, 1);
 e := [2, , , boolType, , oc];
_);
(* L 3 *) _proced toCond(_var e:expr);           % a char is false at 0377
_var r:expr; n:int; x:word; _(
 _if e.ty = boolType _then exit;
 _if pinCnd(e, e) _then exit;
 _if e.ty = realType _then _( x.r := 0.0; cnst(r, x.i, realType); rel(oNE, e, r); exit _);
 toInt(e);
 _if e.ty = charType _then n := 255 _else n := 0;
 _if e.ek = ekCONST _then _(
   e.inv := ord(getConst(e.off) # n);
   e.ty := boolType;
 _) _else _if ~zeroT(e) _then _(
   cnst(r, n, intType);
   rel(oNE, e, r);
 _)
_);
% + - * / and comparisons with a real operand: the other one becomes real,
% the operation runs in real mode; constants fold with the compiler's own
% real arithmetic, which is the machine's
(* L 3 *) _proced realOp(op:char; _var e, r:expr);
_var x, y:word; ok:bool; _(
 toReal(e); toReal(r);
 _if (e.ek = ekCONST) & (r.ek = ekCONST) & (e.in = _NIL) & (r.in = _NIL) _then _(
   x.i := getConst(e.off); y.i := getConst(r.off); ok := true;
   _if op = plus _then x.r := x.r+y.r
   _else _if op = minus _then x.r := x.r-y.r
   _else _if op = star _then x.r := x.r*y.r
   _else _if (op = slash) & (y.r # 0.0) _then x.r := x.r/y.r
   _else ok := false;
   _if ok _then _( cnst(e, x.i, realType); exit _)
 _);
 _if op = plus _then apply('АС', T, e, r, auFL)
 _else _if op = minus _then apply('АВ', F, e, r, auFL)
 _else _if op = star _then apply('АУ', T, e, r, auFL)
 _else _if op = slash _then apply('АД', F, e, r, auFL)
 _else _if (op = oEQ) | (op = oNE) | (op = lt) | (op = gt) | (op = chr(78)) | (op = chr(79)) _then _(
   rel(op, e, r);
   exit
 _) _else prErr(sVYR, 15);                     % % & | ^ << >> on a real
 e.ty := realType;
 e.inv := 0;
_);
(* L 3 *) _proced binop(* op:char; _var e, r:expr *)+
_var pt:idptr; s, a, b:int; v:expr; ok, us, cut:bool; x, y:word; _(
 _if (op = oANDL) | (op = oORL) _then _(
   toCond(e); toCond(r);
   P13176(op = oORL, e, r);
   e.ty := boolType;
   exit
 _);
 _if (e.ty = realType) | (r.ty = realType) _then _( realOp(op, e, r); exit _);
 us := (e.ty = alfaType) | (r.ty = alfaType);  % unsigned: modulo 2^48
 toInt(e); toInt(r);
 _if (e.ek = ekCONST) & (r.ek = ekCONST) & (e.ty@.k # kPtr) & (r.ty@.k # kPtr) _then _(
   % both constant: evaluated now, as C requires (cf. ccom's mkExprFold)
   % with the same machine operations as at run time, so that words such
   % as 'ABCDEF' >> 40 fold too
   a := getConst(e.off); b := getConst(r.off); ok := T;
   _if op = plus _then a := a+b
   _else _if op = minus _then a := a-b
   _else _if op = star _then a := a*b
   _else _if (op = slash) | (op = percnt) _then _(
     _if b = 0 _then _( prErr(sVYR, 15); b := 1 _);
     s := abs(a) _div abs(b);
     _if op = percnt _then s := abs(a)-s*abs(b);
     _if op = slash _then _( _if (a < 0) # (b < 0) _then s := -s _)
     _else _if a < 0 _then s := -s;
     a := s
   _) _else _if (op = amp) | (op = bar) | (op = caret) _then _(
     x.i := a; y.i := b;                        % words as sets: ЛУ, ЛС
     _if op = amp _then x.b := x.b*y.b
     _else _if op = bar _then x.b := x.b+y.b
     _else x.b := (x.b+y.b)-(x.b*y.b);
     a := x.i
   _)
   _else _if op = oSHL _then _(                  % СД, then & -1 as at run time
     x.i := shw(a, 64-b);
     _if ~us _then _( y.i := -1; x.b := x.b*y.b _);
     a := x.i
   _)
   _else _if op = oSHR _then a := shw(a, 64+b)
   _else _if (op = oEQ) | (op = oNE) | (op = lt) | (op = gt) | (op = chr(78))
   | (op = chr(79)) _then _(
     % not ord(a = b): pasauto leaves such a condition unnormalized
     _if op = oEQ _then ok := a = b
     _else _if op = oNE _then ok := a # b
     _else _if op = lt _then ok := a < b
     _else _if op = gt _then ok := a > b
     _else _if op = chr(78) _then ok := a <= b
     _else ok := a >= b;
     _if ok _then a := 1 _else a := 0;
     ok := T
   _) _else ok := F;
   _if ok _then _( _if us _then cnst(e, a, alfaType) _else cnst(e, a, intType); exit _);
 _);
 % by 2^a: a shift; unsigned / and % too, a shift and a mask, as ccom
 _if (op = star) & (e.ek = ekCONST) _then _( v := e; e := r; r := v _);
 _if (r.ek = ekCONST) & ((op = star) | (us & ((op = slash) | (op = percnt)))) _then _(
   s := getConst(r.off); a := 1; x.i := 2;
   _while (a < 48) & (x.i # s) _do _( a := a+1; x.i := shw(x.i, 63) _);
   _if a < 48 _then
     _if op = percnt _then _( op := amp; cnst(r, bitMask(a), intType) _)
     _else _(
       _if op = star _then op := oSHL _else op := oSHR;
       cnst(r, a, intType)
     _)
 _);
 pt := _NIL;
 _if (op = plus) | (op = minus) _then _(
   _if (op = plus) & (r.ty@.k = kPtr) & (e.ty@.k # kPtr) _then _( v := e; e := r; r := v _);
   _if e.ty@.k = kPtr _then _(
     pt := e.ty;
     _if r.ty@.k = kPtr _then _(            % pointer - pointer
       apply('АВ', F, e, r, 1);
       s := pt@.bas@.sz;
       e.ty := intType;
       _if s # 1 _then _( cnst(r, s, intType); binop(slash, e, r) _);
       exit
     _);
     s := 1;
     _if pt@.bas # _NIL _then s := pt@.bas@.sz;
     _if s # 1 _then _( cnst(v, s, intType); binop(star, r, v) _);
   _)
 _);
 _if op = plus _then apply('АС', T, e, r, 1)
 _else _if op = minus _then apply('АВ', F, e, r, 1)
 _else _if op = star _then _(
   load(e);
   form1(fORZ64, e);
   apply('АУ', T, e, r, 1);
   form1(fIMUL, e);
 _) _else _if op = slash _then _(
   % trunc(a/b) = TR(|x|) with the sign of x = a/b
   _if e.ek # ek3 _then form1(fLD, e);
   form1(fTOREAL, e);
   _if r.ek # ek3 _then form1(fLD, r);
   form1(fTOREAL, r);
   apply('АД', F, e, r, auFL);
   form1(fPSH, e);
   emit(e, auFL, O, 'МВ', O);
   form1(fTRUNC, e);
   emit(e, auINT, '17', 'ИЗ', O);
 _) _else _if op = percnt _then _(
   % |a| mod |b| with the sign of a
   load(e);
   form1(fPSH, e);
   emit(e, auINT, O, 'МВ', O);
   load(r);
   emit(r, auINT, O, 'МВ', O);
   P12713(e, r, imod);
   emit(e, auINT, '17', 'ИЗ', O);
 _) _else _if op = amp _then apply('ЛУ', T, e, r, 0)
 _else _if op = bar _then apply('ЛС', T, e, r, 0)
 _else _if op = caret _then apply('СР', T, e, r, 0)
 _else _if (op = oSHL) | (op = oSHR) _then _(
   _if r.ek = ekCONST _then _(
     s := getConst(r.off);
     cut := (e.ty # charType) | (s > 32);       % a char << 32 is still an int
     _if op = oSHL _then s := -s;
     load(e);
     P12422(O, 'СД', 64+s, e);
   _) _else _(
     cut := true;
     load(r);
     _if op = oSHL _then form1(fNEG, r);
     form1(fPSH, r);
     load(e);
     append(r.in, e.in);
     emit(e, auANY, '17', 'ИК', O);
     P12422(O, 'СД', 64, e);
   _);
   _if (op = oSHL) & ~us & cut _then _( cnst(r, -1, intType); apply('ЛУ', T, e, r, 0) _);
 _) _else _(
   rel(op, e, r);
   exit
 _);
 _if pt # _NIL _then e.ty := pt _else _if us _then e.ty := alfaType _else e.ty := intType;
 e.inv := 0;
_);
(* L 3 *) _proced deref(_var e:expr);
_var pt:idptr; r:alfa; p, q:pInst; c:int; _(
 _if isBits(e.ty) _then                         % a pointer bit field
   _if (e.ty@.lo = 0) & (e.ty@.bas@.k = kPtr) _then e.ty := e.ty@.bas
   _else toInt(e);                              % at shift 0, ИК takes its 15 bits
 _if e.ty = _NIL _then pt := _NIL
 _else _if e.ty@.k = kArr _then _( toInt(e); pt := e.ty@.bas _)
 _else _if e.ty@.k # kPtr _then pt := _NIL
 _else pt := e.ty@.bas;
 _if pt = _NIL _then _( prErr(sVYR, 4); pt := intType _);
 _if pt@.k = kFun _then exit;                   % *f is f, as pas2c's
 _if pt = charType _then _( e.inv := 5; e.ty := charType; exit _);
 % p[c], *(p + c), (p - c)->f for a variable p and a constant c: the list
 % СЧ p, АС c becomes p again, and c goes into the address, as ccom's DEREF
 c := 0;
 p := e.in;
 _if (e.ek = ek3) & (p # _NIL) _then _(
   q := p@.nxt;
   _if q # _NIL _then
   _if (q@.nxt = _NIL) & (q@.op = XTA) & (q@.m # O) & (q@.m # '17')
     & ((p@.op = 'АВ') | (p@.op = 'АС')) & (p@.m = O) _then _(
     c := getConst(p@.a);
     _if p@.op = 'АВ' _then c := -c;
     _if abs(c) > 2000 _then c := 0             % past a short address
     _else e := [ek1, q@.a, q@.m, e.ty, _NIL, 0]
   _)
 _);
 r := pinReg(e);                                % a register pointer: the
 _if r # O _then                                % object is at (Mr)
 _else _if (e.ek = ek1) & (e.in = _NIL) _then _(
   emit(e, auANY, e.reg, 'ИК', e.off);
 _) _else _(
   load(e);
   emit(e, auANY, '17', 'ЗЧ', O);
   emit(e, auANY, '17', 'ИК', O);
   e.ek := ek2;
 _);
 e.off := O;
 _if c # 0 _then alfAdd(e.off, c);
 e.reg := r;
 e.ty := pt;
 e.inv := 0;
_);
(* L 4 *) _proced pre(_var e:expr; a41:int);   % L16651 of the Pascal LValue
 _(
  _if a41 = 1 _then emit(e, auANY, e.reg, 'ИК', e.off)
  _else _(
    emit(e, auANY, '17', 'ЗЧ', O);
    _if (a41 = 0) _then emit(e, auANY, '17', 'ИК', O);
  _)
 _);
% e[v34] for an array e
(* L 3 *) _proced index(_var e, v34:expr);
_label 17254, 17266;
_var v31, v32, v33:idptr; v3E, l3v15z:pInst; l3obj2z, l3v23z, k:int; r:alfa; x:expr;
_(
 toInt(v34);
 _if isBits(e.ty) _then toInt(e);              % a pointer bit field: its value
 _if (e.ty@.k = kArr) & (e.ty@.bas = charType) _then toInt(e);
 v31 := e.ty;
 v32 := v31@.bas;
 _if v31@.k = kPtr _then _(
   r := pinReg(e);
   _if (r = O) | (v34.ek = ekCONST) _then _(
     binop(plus, e, v34);
     deref(e);
     exit
   _);
   % a register pointer and a variable index: an array at (Mr), the index,
   % which may be negative, in words
   l3v23z := v32@.sz;
   _if l3v23z # 1 _then _( cnst(x, l3v23z, intType); binop(star, v34, x) _);
   l3v23z := 1;
   e.reg := r;
   e.off := O
 _) _else _(
   _if v31@.k # kArr _then _( prErr(sVYR, 5); exit _);
   v33 := v31@.rng;
   l3v23z := v32@.sz
 _);
 % a[x - c], a[x + c] (x a variable, c a constant): c goes into the address
 % and x indexes alone, so that a variable index is a bare ИК
 _if (v34.ek = ek3) & (v34.in # _NIL) _then _(
   v3E := v34.in;
   l3v15z := v3E@.nxt;
   _if (l3v15z # _NIL) _then
   _if (l3v15z@.nxt = _NIL) & (l3v15z@.op = XTA) & (l3v15z@.m # O)
     & ((v3E@.op = 'АВ') | (v3E@.op = 'АС')) & (v3E@.m = O) _then _(
     l3obj2z := getConst(v3E@.a);
     _if v3E@.op = 'АВ' _then l3obj2z := -l3obj2z;
     l3obj2z := l3obj2z*l3v23z;
     mapai(e.off, k);
     _if k+l3obj2z >= 0 _then _(
       alfAdd(e.off, l3obj2z);
       v34 := [ek1, l3v15z@.a, l3v15z@.m, intType, _NIL, 0];
     _)
   _)
 _);
 _if v34.ek = ekCONST _then _(
   l3obj2z := getConst(v34.off);
   _if (l3obj2z < v33@.lo) | (l3obj2z > v33@.hi) _then prErr(sVYR, 6);
   _if l3v23z # 1 _then l3obj2z := l3obj2z*l3v23z;
   alfAdd(e.off, l3obj2z);
 _) _else _(
   _if l3v23z # 1 _then _(
     curOff := v31@.eszoff;
     load(v34);
     form1(5, v34);
     v34.in@ := [, , 0, 'МР', '30'];
   _);
   _if e.in = _NIL _then _(
     _if v34.ek = ek3 _then _(
       v34 := [2, 0, '17'];
       form2(fCMD, v34, 'ЗЧ');
       e.ek := ek2;
     _) _else e.ek := v34.ek;
     form2(fCMD, v34, 'ИК');
     e.in := v34.in;
   _) _else _(
     v3E := e.in@.nxt;
     _if (v3E = _NIL) _then _(
17254:
       _if v34.ek # ek3 _then load(v34);
       append(v34.in, e.in);
       e.in@.op := 'АС';
17266:
       e.in@.au := auINT;
       pre(e, 0);
       e.ek := ek2;
     _) _else _(
       l3v15z := v3E@.nxt;
       _if v3E@.op = 'ИК' _then _(
         _if e.ek = ek1 _then _goto 17254
         _else _(
           e.in@.op := XTA;
           _if v34.ek # ek1 _then_(
             pre(e, 2);
             _if v34.ek = ek2 _then load(v34);
             v34 := [, 0, '17'];
           _);
           form2(fCMD, v34, 'АС');
           append(e.in, v34.in);
           e.in := v34.in;
           _goto 17266;
         _)
       _) _else _(
         _if v34.ek # ek1 _then _(
           _if v34.ek = ek2 _then load(v34);
           v34 := [, v3E@.a, v3E@.m ];
           mkInst(l3v15z);
           l3v15z@ := v3E@;
         _);
         form2(fCMD, v34, 'АС');
         v34.in@.au := auINT;
         v3E@.nxt := v34.in;
         append(l3v15z, e.in);
         e.ek := ek2;
       _)
     _)
   _)
 _);
 e.ty := v32;
_);
% the field named by the current token (read with lookup 3) of the struct e
(* L 3 *) _proced field(_var e:expr);
 _(
 _if (tokKind # tkField) | (curId = _NIL) _then prErr(sVYR, 7)
 _else _(
   alfAdd(e.off, curId@.hi);
   e.ty := curId@.fld6;
 _);
 getT;
 _);
% A built-in with a value, the token is its name: an ek3 list. АДСИС
% returns in A: getchar (input@, then GI), malloc(n) (AL with M12 = n words
% and M14 = the address of a frame temp), mark (the first free word, the
% first word of the heap's control pair, whose address is in 75231), tnl,
% MAPГА, MAPЯГА, mapia, mapai.
% Built-ins that give a value (the others are statements)
(* L 3 *) _function isVal(n:int):bool;
 _( isVal := ((n >= 8) & (n <= 15)) | (n = 17) | (n = 20) _);
(* L 3 *) _proced incdec(_var e:expr; inc, post:bool);+
(* L 3 *) _proced bValue(fi:idptr; _var e:expr);
_var n:int; t:alfa; c:pInst; ct:idptr;
(* L 4 *) _proced put1(m, op, a:alfa; au:int);
 _(
 mkInst(c);
 c@ := [e.in, au, m, op, a];
 e.in := c;
 _);
_(
 n := ord(fi@.bas);
 getT;
 need(oparen);
 _if n = 20 _then _(                            % va_arg(ap, T): *ap--, as T
   doExpr(e);
   need(comma);
   _if ~isSpec _then prErr(sOPIS, 7);
   spec(ct);
   _while (tokKind = tk0) & (prev = star) _do _( ct := mkPtr(ct); getT _);
   _if ct@.sz # 1 _then prErr(sOPIS, 9);
   incdec(e, false, true);
   e.ty := mkPtr(intType);
   deref(e);
   e.ty := ct;
   load(e);                                     % a value, also as a statement
   need(cparen);
   exit
 _);
 _if (n = 9) | (n >= 12) _then _( doExpr(e); toInt(e); load(e) _)
 _else e := [ek3, O, O, intType, _NIL, 0];
 _case n _of
 8: _(
   put1('1', XTA, '7', auANY);
   put1('17', 'ЗЧ', O, auANY);
   put1('16', 'ПВ', 'GI', auSETINT);
   put1('17', XTA, O, auANY);
 _);
 9: _(
   heapUse := true;
   t := v2B;
   alfAdd(v2B, 1);
   put1(O, 'УИ', '12', auANY);
   put1(level, 'ИА', t, auANY);
   put1('14', 'ПА', O, auANY);
   put1('16', 'ПВ', 'АL', auSETINT);
   put1(level, XTA, t, auANY);
 _);
 10: _( put1(O, 'ИК', '75231', auANY); put1(O, XTA, O, auANY) _);
 11: put1('16', 'ПВ', 'ТNL', auSETINT);
 12: put1('16', 'ПВ', 'ГА', auSETINT);
 13: put1('16', 'ПВ', 'ЯГА', auSETINT);
 14: put1('16', 'ПВ', 'IА', auSETINT);
 15: put1('16', 'ПВ', 'АI', auSETINT);
 17: _(                                         % setjmp(jb): SJ returns 0, and
   sjUse := true;                               % longjmp returns here again
   put1('16', 'ПВ', 'SJ', auSETINT)
 _)
 _end;
 _if (n = 8) | (n = 12) _then e.ty := charType _else e.ty := intType;
 e.ek := ek3; e.off := O; e.reg := O; e.inv := 0;
 need(cparen);
_);
% a call of the user function a31; the token is (
% the arguments of a call to a31 (a function or a signature record), the
% token is (: their list in v31.in, the last argument left in A. The
% arguments past the named ones of a function with ... (m of them) are
% pushed first, the last of them first, so that the first lies in the word
% below the callee's frame (va_start); the caller pops them after the call
(* L 3 *) _proced callArg(a31:idptr; _var v31:expr; _var m:int);
_label 1;
_var v37:alfa; l3v11z, v3E, na:int; a32, l3v18z, ex:pInst; more, va:bool; p:idptr;
_(
  l3v11z := 6;                                  % the links and the saved registers
  p := a31@.alist;                              % the parameters, through bas
  na := a31@.args;
  _if na >= vaF _then _( na := na-vaF; va := true _) _else va := false;
  m := 0;
  ex := _NIL;
  _if na >= 2 _then _(
    v31.in := _NIL;
    mapia(l3v11z, v37);
    form2(fMVSTK, v31, v37);
    a32 := v31.in;
  _) _else a32 := _NIL;
  v3E := 0;
  getT;
  _if (tokKind # tk0) | (prev # cparen) _then
  _repeat
    v3E := v3E+1;
    doExpr(v31);
    _if va & (v3E > na) _then _(                 % an extra: its value, pushed
      _if v31.ty # realType _then toInt(v31);  % an array's address, a byte
      load(v31);
      form1(fPSH, v31);
      append(v31.in, ex);
      m := m+1;
      _goto 1
    _);
    _if p # _NIL _then _( conv(p@.vty, v31); p := p@.bas _) _else toInt(v31);
    load(v31);
    _if v3E # 1 _then _(
      l3v18z := v31.in;
      v31.in := a32;
      form1(fPSH, v31);
      a32 := v31.in;
      v31.in := l3v18z;
    _);
    append(a32, v31.in);
    a32 := v31.in;
1:
    more := (tokKind = tk0) & (prev = comma);
    _if more _then getT;
  _until ~more;
  need(cparen);
  _if v3E - m # na _then prErr(sVYZ, 1);
  _if ex # _NIL _then append(ex, a32);
  v31.in := a32;
_);
% after a call with m > 0 extras: they are popped, A kept
(* L 3 *) _proced popArg(m:int; _var v31:expr);
_var v37:alfa; _(
  mapia(-m, v37);
  emit(v31, auANY, '17', 'СА', v37)
_);
% after the call: our pinned registers back, the result in A
(* L 3 *) _proced callEnd(a31:idptr; _var v31, ret:expr);
 _(
  _if v31.in@.au # auINT _then v31.in@.au := auSETINT;
  % the result is in A; the callee has given back the display register it
  % set (Zik saves it, ВЫХi restores it) and the registers above it that
  % it pins or its asm may use (Zik/ВЫХiSk, as ccom's entry): our pins
  % need no reload
  ret := [ek3, O, O, a31@.vty, v31.in, 0];
_);
(* L 3 *) _proced actCall(a31:idptr; _var ret:expr);
_var v31:expr; m:int; _(
 _if a31@.lbl = rtMk _then rtUse := true;
 (*=a1*)_if a31@.nm = 'tmpfil' _then _( tmpUse := true; fileUse := true _);
 _if a31@.nm = 'fopen' _then fileUse := true;(*=a0*)
 callArg(a31, v31, m);
 form2(fBCALL, v31, a31@.orignm);
 _if a31@.lbl = rtMk _then v31.in@.au := auINT;  % the runtime wants РА3
 _if m > 0 _then popArg(m, v31);
 callEnd(a31, v31, ret);
_);
% a call through e, a pointer to a function, as pas2c: a pointer word is
% reached by ИК, which leaves A, the last argument, alone; any other is
% loaded after the arguments and goes into М14, A pushed around it
(* L 3 *) _proced indCal(_var e:expr);
_var v31:expr; sig:idptr; m:int; _(
 sig := e.ty@.bas@.bas;
 _if (e.ek = ek1) & (e.in = _NIL) & (e.reg # O) & (e.reg # '17') _then _(
   callArg(sig, v31, m);
   emit(v31, auANY, e.reg, 'ИК', e.off);
 _) _else _(
   load(e);
   callArg(sig, v31, m);
   _if sig@.args > 0 _then form1(fPSH, v31);
   append(v31.in, e.in);                        % the arguments, then the pointer
   v31.in := e.in;
   emit(v31, auANY, O, 'УИ', '14');
   _if sig@.args > 0 _then emit(v31, auANY, '17', XTA, O);
   emit(v31, auANY, '14', 'ИА', O);
 _);
 form2(fCALL, v31, O);
 v31.in@.au := auINT;                           % it may be the runtime's
 _if m > 0 _then popArg(m, v31);
 callEnd(sig, v31, e);
_);
% a function named without ( is its entry address, as pas2c's designator;
% a nested function would need a display a call through a pointer cannot set
(* L 3 *) _proced funAdr(fi:idptr; _var e:expr);
_var t:idptr; _(
 _if fi@.lev # '1' _then _( prErr(sVYZ, 2); cnst(e, 0, intType); exit _);
 _if fi@.lbl = rtMk _then rtUse := true;
 (*=a1*)_if fi@.nm = 'tmpfil' _then _( tmpUse := true; fileUse := true _);
 _if fi@.nm = 'fopen' _then fileUse := true;(*=a0*)
 t := mkFunT(fi);
 t := mkPtr(t);
 e := [ek3, O, O, t, _NIL, 0];
 emit(e, auANY, '15', 'ПА', fi@.orignm);
 emit(e, auANY, O, 'ВИ', '15');
_);
(* L 3 *) _proced unary(_var e:expr);+
(* L 3 *) _proced primary(_var e:expr);
_var ct:idptr; fi:idptr; n:int; x:word; _(
 _if (tokKind = tkInt) | (tokKind = tkChar) _then _(
   _if tokKind = tkChar _then ct := charType
   _else _if ivUns _then ct := alfaType
   _else ct := intType;
   cnst(e, ival, ct);
   getT;
 _) _else _if (tokKind = tkWord) & (tok = ksizeo) _then _(
   getT;
   _if (tokKind = tk0) & (prev = oparen) _then _(
     getT;
     _if isSpec _then _(
       spec(ct);
       _while (tokKind = tk0) & (prev = star) _do _( ct := mkPtr(ct); getT _);
     _) _else _( commaExpr(e); ct := e.ty _);
     need(cparen);
   _) _else _( unary(e); ct := e.ty _);
   _if ct = _NIL _then cnst(e, 1, intType) _else cnst(e, ct@.sz, intType);
 _) _else _if tokKind = tkReal _then _(
   x.r := rval;
   cnst(e, x.i, realType);
   getT;
 _) _else _if tokKind = tkStr _then _(
   mapai(tok, n);
   cnst(e, 6*n, mkPtr(charType));
   getT;
 _) _else _if tokKind = tkIdent _then _(
   fi := curId;
   _if fi = _NIL _then _( prErr(sVYR, 8); cnst(e, 0, intType); getT _)
   _else _if (fi@.cl = cVar) | ((fi@.cl = cConst) & (fi@.bas # _NIL)) _then _(
     e := [ek1, fi@.off, fi@.lev, fi@.vty, _NIL, 0];
     getT;
   _) _else _if fi@.cl = cConst _then _(        % an enum constant
     e := [ekCONST, fi@.eoff, O, intType, _NIL, 0];
     getT;
   _) _else _if (fi@.cl = cFun) & (fi@.lev # O) _then _(
     getT;
     _if (tokKind = tk0) & (prev = oparen) _then actCall(fi, e)
     _else funAdr(fi, e)
   _) _else _if (fi@.cl = cFun) & isVal(ord(fi@.bas)) _then bValue(fi, e)
   _else _( prErr(sVYR, 9); cnst(e, 0, intType); getT _)
 _) _else _( prErr(sVYR, 10); cnst(e, 0, intType); getT _)
_);
% ++/-- inside an expression, for a simple variable: the list loads it,
% stores the new value and leaves the old one (post) or the new one in A
(* L 3 *) _function simpVar(_var e:expr):bool;
 _(
 simpVar := (e.ek = ek1) & (e.in = _NIL) & (e.inv # 5) & (e.ty # _NIL);
 _if isBits(e.ty) _then simpVar := false;
 _);
% e1 = e2 inside an expression: e1 becomes a list that stores the value
% and leaves it in A, so that it can be used under && || ?: as well
% e1 = e2 for a bit field e1 of shift s, width w, mask m: v = e2 goes on
% the stack, and the word W becomes W ^ ((((W >> s) ^ v) & m) << s), with
% only small constants. The value of the list is v & m (want); a statement
% wants none, and then v is not masked and not kept. The leftmost field of
% a word (s + w = 48) needs no & m: W >> s has no other bits. A computed
% address goes to a frame temporary first
(* L 3 *) _proced bitAsg(_var e1, e2:expr; want:bool);
_var a, w, mk:expr; s, n:int; t:alfa; _(
 s := e1.ty@.lo;
 n := e1.ty@.hi;
 conv(e1.ty@.bas, e2);
 load(e2);
 cnst(mk, bitMask(n), intType);
 _if want _then emit(e2, auANY, O, 'ЛУ', mk.off);
 emit(e2, auANY, '17', 'ЗЧ', O);                 % v
 a := e1;
 a.ty := intType;
 _if (a.ek = ek1) & (a.in = _NIL) _then _( w := a; t := O _)
 _else _(
   t := v2B;
   alfAdd(v2B, 1);
   addr(a);
   emit(a, auANY, level, 'ЗЧ', t);
   append(e2.in, a.in);
   e2.in := a.in;
   w := [ek1, O, O, intType, _NIL, 0]
 _);
 _if t # O _then emit(e2, auANY, level, 'ИК', t);
 emit(e2, auANY, w.reg, XTA, w.off);
 _if s > 0 _then P12422(O, 'СД', 64+s, e2);
 _if want _then emit(e2, auANY, '17', 'СР', '-1')  % v, kept as the result
 _else emit(e2, auANY, '17', 'СР', O);           % v, popped
 _if s+n < 48 _then emit(e2, auANY, O, 'ЛУ', mk.off);
 _if s > 0 _then P12422(O, 'СД', 64-s, e2);
 _if t # O _then emit(e2, auANY, level, 'ИК', t);
 emit(e2, auANY, w.reg, 'СР', w.off);
 _if t # O _then emit(e2, auANY, level, 'ИК', t);
 emit(e2, auANY, w.reg, 'ЗЧ', w.off);
 _if want _then emit(e2, auANY, '17', XTA, O);
 e2.ek := ek3;
 e2.ty := e1.ty@.bas;
 e2.inv := 0;
_);
(* L 3 *) _proced asgVal(_var e1, e2:expr);
_var a:expr; _(
 _if isBits(e1.ty) _then _( bitAsg(e1, e2, true); e1 := e2; exit _);
 _if (e1.inv # 5) & (e1.ty # _NIL) _then        % one word only
   _if (e1.ty@.k = kRec) | (e1.ty@.k = kArr) _then _( prErr(sVYR, 14); e1 := e2; exit _);
 conv(e1.ty, e2);
 _if e1.inv = 5 _then _(                        % a byte: ЗБ returns it in A
   useByte;
   a := e1;
   a.inv := 0;
   load(a);
   form1(fPSH, a);
   load(e2);
   append(a.in, e2.in);
   form2(fVJM14, e2, 'ЗБ');
   e2.in@.au := auSETINT;
   e2.ty := charType;
 _) _else _if ((e1.ek # ek1) & (e1.ek # ek2)) | (e1.ty = _NIL) _then prErr(sVYR, 13)
 _else _if simpVar(e1) _then _(
   _if pinB > 0 _then pinOut(e1, 19);
   load(e2);
   emit(e2, auANY, e1.reg, 'ЗЧ', e1.off);
   pinSet(e1, e2);
   e2.ty := e1.ty;
 _) _else _(                                    % the address, then the value
   a := e1;
   _if a.ty = charType _then a.ty := intType;   % a char word, not its byte
   addr(a);
   form1(fPSH, a);
   load(e2);
   append(a.in, e2.in);
   emit(e2, auANY, '17', 'ИК', O);
   emit(e2, auANY, O, 'ЗЧ', O);
   e2.ty := e1.ty;
 _);
 e2.ek := ek3;
 e2.inv := 0;
 e1 := e2;
_);
% e1 op= e2 inside an expression; a computed address is kept in a new
% frame word, set by a list that runs first
(* L 3 *) _proced opAsg(op:char; _var e1, e2:expr);
_var a, lv:expr; t:alfa; _(
 _if simpVar(e1) _then _(
   lv := e1;
   binop(op, e1, e2);
   asgVal(lv, e1);
   exit
 _);
 _if (e1.inv # 5) & (e1.ek # ek1) & (e1.ek # ek2) _then _( prErr(sVYR, 13); exit _);
 t := v2B;
 alfAdd(v2B, 1);
 a := e1;
 _if e1.inv = 5 _then _(                        % the byte address
   a.inv := 0;
   a.ty := intType;
   load(a);
   emit(a, auANY, level, 'ЗЧ', t);
   e1 := [ek1, t, level, charType, _NIL, 5];
   lv := e1;
 _) _else _(
   _if (a.ty = charType) | isBits(a.ty) _then a.ty := intType;
   addr(a);
   emit(a, auANY, level, 'ЗЧ', t);
   lv := [ek1, O, O, e1.ty, _NIL, 0];
   emit(lv, auANY, level, 'ИК', t);
   e1 := [ek1, O, O, lv.ty, _NIL, 0];
   emit(e1, auANY, level, 'ИК', t);
 _);
 binop(op, e1, e2);
 asgVal(lv, e1);
 append(a.in, lv.in);
 e1 := lv;
_);
(* L 3 *) _proced incdec(* _var e:expr; inc, post:bool *)+
_var k, a:int; c:expr; opn, pr:alfa; x:word; _(
 _if e.ty = realType _then _(                   % x += 1.0, then the old value
   x.r := 1.0;
   cnst(c, x.i, realType);
   _if inc _then opAsg(plus, e, c) _else opAsg(minus, e, c);
   _if post _then _(
     _if inc _then opn := 'АВ' _else opn := 'АС';
     emit(e, auFL, O, opn, c.off);
   _);
   exit
 _);
 k := 1;
 _if e.ty # _NIL _then
   _if (e.ty@.k = kPtr) & (e.ty@.bas # _NIL) _then k := e.ty@.bas@.sz;
 _if ~simpVar(e) _then _(                       % ++e is e += 1, e++ is (e += 1) - 1
   cnst(c, 1, intType);
   _if inc _then opAsg(plus, e, c) _else opAsg(minus, e, c);
   _if post _then _(
     cnst(c, k, intType);
     _if inc _then opn := 'АВ' _else opn := 'АС';
     emit(e, auINT, O, opn, c.off);
   _);
   exit
 _);
 cnst(c, k, intType);
 _if inc _then opn := 'АС' _else opn := 'АВ';
 pr := pinReg(e);                               % before the list makes e.in
 _if pinB > 0 _then pinOut(e, 19);
 emit(e, auANY, e.reg, XTA, e.off);
 emit(e, auINT, O, opn, c.off);
 emit(e, auANY, e.reg, 'ЗЧ', e.off);
 _if pr # O _then emit(e, auANY, O, 'УИ', pr);
 _if post _then _(
   _if inc _then opn := 'АВ' _else opn := 'АС';
   emit(e, auINT, O, opn, c.off);
 _);
 e.ek := ek3;
 e.inv := 0;
_);
% Takes a name out of the symbol table, wherever its bucket chain has it
(* L 3 *) _proced unlink(v:idptr);
_var k:int; p:idptr; _(
 k := 0;
 _while k <= 127 _do _(
   _if idTable[k] = v _then idTable[k] := v@.nxt
   _else _if idTable[k] # _NIL _then _(
     p := idTable[k];
     _while p@.nxt # _NIL _do
       _if p@.nxt = v _then p@.nxt := v@.nxt _else p := p@.nxt;
   _);
   k := k+1
 _)
_);
% The register a pointer variable is pinned in (see stmt), or O: e must be
% that variable itself, in the current function
(* L 3 *) _proced postfix(_var e:expr);
_var ix:expr; r:alfa; _(
 (loop) _if tokKind = tk0 _then _(
   _if (prev = oparen) & isFunP(e.ty) _then _( indCal(e); _goto loop _);
   _if prev = obrack _then _(
     getT;
     commaExpr(ix);
     need(cbrack);
     index(e, ix);
     _goto loop;
   _);
   _if (prev = oARROW) | (prev = dot) _then _(
     _if prev = oARROW _then deref(e);
     _if (e.ty = _NIL) | (e.ty@.k # kRec) _then prErr(sVYR, 11);
     lookup := 3;
     curRec := e.ty;
     getT;
     field(e);
     _goto loop;
   _);
   _if ((prev = oINC) | (prev = oDEC)) & ((e.ek = ek1) | (e.ek = ek2) | (e.inv = 5)) _then _(
     incdec(e, prev = oINC, T);
     getT;
     _goto loop;
   _)
 _)
_);
(* L 3 *) _proced unary(* _var e:expr *)+
_var op:char; ct:idptr; r:expr; x, y:word; _(
 _if tokKind = tk0 _then _(
   op := prev;
   _if op = oparen _then _(
     getT;
     _if isSpec _then _(                        % a cast
       spec(ct);
       _while (tokKind = tk0) & (prev = star) _do _( ct := mkPtr(ct); getT _);
       need(cparen);
       unary(e);
       _if ct = realType _then toReal(e) _else _( toInt(e); e.ty := ct _);
       exit
     _);
     commaExpr(e);
     need(cparen);
     postfix(e);
     exit
   _);
   _if (op # minus) & (op # plus) & (op # '≡133') & (op # '≡123') & (op # star) & (op # amp)
   & (op # oINC) & (op # oDEC) _then _(
     prErr(sVYR, 12); cnst(e, 0, intType); getT; exit
   _);
   getT;
   unary(e);
   _if (op = minus) & (e.ty = realType) _then _(
     _if (e.ek = ekCONST) & (e.in = _NIL) _then _(
       x.i := getConst(e.off); x.r := -x.r; cnst(e, x.i, realType)
     _) _else _( load(e); form1(fNEG, e); e.in@.au := auFL; e.ty := realType _)
   _) _else _if op = minus _then _(
     toInt(e);
     _if e.ek = ekCONST _then cnst(e, -getConst(e.off), e.ty)
     _else _( load(e); form1(fNEG, e); e.ty := intType _)
   _) _else _if op = plus _then _( _if e.ty # realType _then toInt(e) _)
   _else _if op = '≡133' _then _( toCond(e); e.inv := ord(odd(e.inv+1)) _)
   _else _if op = '≡123' _then _(                 % every bit of the word, as pas2c
     toInt(e);
     _if e.ek = ekCONST _then _(
       x.i := getConst(e.off); y.i := all1; x.b := y.b-x.b; cnst(e, x.i, e.ty)
     _) _else _( load(e); cnst(r, all1, intType); apply('СР', T, e, r, 0) _);
     _if e.ty # alfaType _then e.ty := intType
   _) _else _if op = star _then deref(e)
   _else _if (op = oINC) | (op = oDEC) _then incdec(e, op = oINC, F)
   _else _if (e.ek = ek3) & isFunP(e.ty) _then  % &f is f, as in C
   _else _(
     _if pinReg(e) # O _then prErr(sVYR, 17);   % & of a register pointer
     _if pinB > 0 _then pinOut(e, 17);
     addr(e)
   _);
   exit
 _);
 primary(e);
 postfix(e);
_);
(* L 3 *) _function prec(c:char):int;
 _(
 _if c = oORL _then prec := 1 _else _if c = oANDL _then prec := 2
 _else _if c = bar _then prec := 3 _else _if c = caret _then prec := 4
 _else _if c = amp _then prec := 5 _else _if (c = oEQ) | (c = oNE) _then prec := 6
 _else _if (c = lt) | (c = gt) | (c = chr(78)) | (c = chr(79)) _then prec := 7
 _else _if (c = oSHL) | (c = oSHR) _then prec := 8
 _else _if (c = plus) | (c = minus) _then prec := 9
 _else _if (c = star) | (c = slash) | (c = percnt) _then prec := 10
 _else prec := 0;
 _);
% the binary operators after the operand e, of precedence minp and above
% A constant e leaves no pool words of its partial results: those added
% since m, the pool's size when e's evaluation began, go, and its value is
% looked for below m, or put just after it (unless the words added are just
% the value's own). A string is a constant too, but its words stay
(* L 3 *) _proced cmpC(_var e:expr; m:int);
_var k:int; _(
 _if (e.ek = ekCONST) & (e.in = _NIL) & (poolIdx > m) & (e.ty # boolType) _then
   _if e.ty@.k # kPtr _then _(
     mapai(e.off, k);
     _if (poolIdx > m+1) | (k # m+1) _then _(
       cv.i := getConst(e.off);
       poolIdx := m;
       putConst(e.off, F)
     _)
   _)
_);
% binary operators of precedence minp or more after e, whose evaluation
% began with the pool's size m
(* L 3 *) _proced binRest(_var e:expr; minp, m:int);
_var op:char; p, mr:int; r:expr; _(
 (loop) _if tokKind = tk0 _then _(
   op := prev;
   p := prec(op);
   _if (p = 0) | (p < minp) _then exit;
   getT;
   mr := poolIdx;
   unary(r);
   binRest(r, p+1, mr);
   binop(op, e, r);
   cmpC(e, m);
   _goto loop;
 _)
_);
% the list of e, then a jump to lab if the condition e is false
(* L 3 *) _proced jmpF(_var e:expr; lab:alfa);
_var u:bool; _(
 _case e.ek _of
 ekCONST: _( e.in := _NIL; _if e.inv = 0 _then form2(fGOTO, e, lab) _);
 ek1, ek2: _(
   _if e.ek = ek1 _then form1(fLD, e);
   form2(fUZA-e.inv, e, lab);
 _);
 ek3: _if e.inv = 0 _then replace(e.in, e.off, lab)
   _else _(
     u := flipJ(e, lab);
     _if ~u _then form2(fGOTO, e, lab);
     _if ~u | labUsed(e.in, e.off) _then form2(fLAB, e, e.off)
   _)
 _end
 _);
% after the condition e: ? a : b, a list: e, if false to l1; a; to l2;
% l1: b; l2:. Both operands may be void calls.
(* L 3 *) _proced condRest(_var e:expr);
_var a, b:expr; l1, l2, op:alfa; _(
 _if (tokKind # tk0) | (prev # '≡136') _then exit;
 getT;
 toCond(e);
 TNL(l1); TNL(l2);
 jmpF(e, l1);
 commaExpr(a);                                  % c ? a, b : d is C's
 need(colon);
 unary(b);
 binRest(b, 1, poolIdx);                         % b's own words stay
 condRest(b);
 _if (a.ty = realType) | (b.ty = realType) _then _(
   toReal(a); toReal(b);
   load(a); load(b);
 _) _else _if (a.ty # _NIL) | (b.ty # _NIL) _then _(
   toInt(a); toInt(b);
   load(a); load(b);
   _if a.ty@.k # kPtr _then
     _if b.ty@.k = kPtr _then a.ty := b.ty
     _else _if (a.ty # charType) | (b.ty # charType) _then a.ty := intType;
 _);
 op := O;                                       % both leave the logical omega:
 _if (a.in # _NIL) & (b.in # _NIL) _then _(     % so does the join (zeroT)
   op := a.in@.op;
   _if b.in@.op # op _then
     _if ~omegaL(op) | ~omegaL(b.in@.op) _then op := O
 _);
 _if ~omegaL(op) _then op := O;
 form2(fGOTO, a, l2);
 form2(fLAB, a, l1);
 append(e.in, a.in);
 append(a.in, b.in);
 form2(fLAB, b, l2);
 b.in@.op := op;
 e := [ek3, O, O, a.ty, b.in, 0];
_);
% an expression: a conditional one, or an assignment, = or op=; a
% constant one leaves no pool words of its partial results (cmpC)
(* L 3 *) _proced doExpr(* _var e:expr *)+
_var r:expr; op:char; m:int; _(
 m := poolIdx;
 unary(e);
 binRest(e, 1, m);
 condRest(e);
 cmpC(e, m);
 _if tokKind # tk0 _then exit;
 _if prev = eq _then _( getT; doExpr(r); asgVal(e, r) _)
 _else _if prev = oASG _then _( op := asgOp; getT; doExpr(r); opAsg(op, e, r) _);
 _);
% C's full expression, the only place a comma is an operator (pas2c's
% fullExpression): the value is the right operand's, and the left one's list
% goes in front of the right one's. An operand whose list is a prefix to its
% address (ek1, ek2) is loaded first, as its prefix must not change A.
(* L 3 *) _proced commaExpr(* _var e:expr *)+
_var r:expr; l:pInst; _(
 doExpr(e);
 _while (tokKind = tk0) & (prev = comma) _do _(
   getT;
   _if e.ty = boolType _then load(e)            % places a condition's labels
   _else _if (e.ek # ek3) & (e.in # _NIL) _then load(e);
   l := e.in;
   doExpr(r);
   _if l # _NIL _then _(
     _if (r.ty # boolType) & (r.ty # _NIL) & (r.ek # ek3) _then load(r)
     _else _if (r.ty = boolType) & (r.ek = ekCONST) _then load(r);
     append(l, r.in);                           % lists are newest first: l runs before
   _);
   e := r;
 _)
_);
(* L 3 *) _proced assign(_var e1, e2:expr);
 _(
 _if e1.inv = 5 _then _(                        % store a byte: the address, then ЗБ
   useByte;
   toInt(e2);
   e1.inv := 0;
   load(e1);
   form1(fPSH, e1);
   load(e2);
   append(e1.in, e2.in);
   form2(fVJM14, e2, 'ЗБ');
   e2.in@.au := auSETINT;
   dump(e2.in);
   exit
 _);
 _if (e1.ek # ek1) & (e1.ek # ek2) _then prErr(sOPER, 1);
 _if isBits(e1.ty) _then _( bitAsg(e1, e2, false); dump(e2.in); exit _);
 _if (e2.ty = _NIL) | (e2.ty # e1.ty) | (e1.ty@.k # kRec) _then conv(e1.ty, e2);
 P13734(e1, e2);
 _);
% a copy of an instruction list: apply links code after the last node of
% an operand's list, so two exprs must not share one
(* L 3 *) _function copyL(p:pInst):pInst;
_var q:pInst; _(
 _if p = _NIL _then copyL := _NIL
 _else _( mkInst(q); q@ := p@; q@.nxt := copyL(p@.nxt); copyL := q _)
 _);
% e1 op= e2: the lvalue is used twice, so a computed address goes to a temporary
(* L 3 *) _proced compnd(op:char; _var e1, e2:expr);
_var e3, tm:expr; _(
 _if e1.inv = 5 _then _(
   _if (e1.ek # ek1) | (e1.in # _NIL) _then _(
     _if v2T = O _then _( v2T := v2B; alfAdd(v2B, 1) _);
     e3 := e1;
     e3.inv := 0;
     e3.ty := intType;
     tm := [ek1, v2T, level, intType, _NIL, 0];
     P13734(tm, e3);
     e1 := [ek1, v2T, level, charType, _NIL, 5];
   _)
 _) _else _if (e1.ek # ek1) & (e1.ek # ek2) _then _( prErr(sOPER, 1); exit _)
 _else _if e1.ek = ek2 _then _(
   _if v2T = O _then _( v2T := v2B; alfAdd(v2B, 1) _);
   e3 := e1;
   addr(e3);
   tm := [ek1, v2T, level, intType, _NIL, 0];
   P13734(tm, e3);
   e3 := [ek1, O, O, e1.ty, _NIL, 0];
   emit(e3, auANY, level, 'ИК', v2T);
   e1 := e3;
 _);
 e3 := e1;
 e3.in := copyL(e1.in);                         % e1's WTC prefix is used again
 binop(op, e3, e2);
 assign(e1, e3);
_);
(* L 3 *) _proced builtin(fi:idptr);
_var e, w, z:expr; n:int; l, m, k2:alfa; _(
 n := ord(fi@.bas);
 getT;
 need(oparen);
 _if (n = 2) | (n = 3) _then _(                % puts, putstr
   _if tokKind = tkStr _then _(
     mapia(strLen, l);
     P4511(6, tok, l);
     getT;
   _) _else _(
     doExpr(e);
     toInt(e);
     useByte;
     l := v2B;
     alfAdd(v2B, 1);
     w := [ek1, l, level, intType, _NIL, 0];
     setAUInt;
     P13734(w, e);
     TNL(m); TNL(k2);
     metka(m);
     e := [ek1, l, level, charType, _NIL, 5];
     toInt(e);
     L12635(e);
     putIarg('СР', c377);
     putIarg('У0', k2);
     putIarg('СР', c377);
     putInsn('1ЗЧ10');
     putAlign('16ПВРО');
     ГГ(level); putIarg(XTA, l);
     putIarg('АС', one);
     ГГ(level); putIarg('ЗЧ', l);
     cmd(cGOTO, m);
     cmd(cLAB, k2);
   _);
   _if n = 2 _then hold('16', 'РR');
 _) _else _if n = 5 _then _(                    % rewrite(): drop the output
   putAlign('16ПВRО');
 _) _else _if (n = 19) | (n = 21) _then _(       % va_start(ap, last), va_end(ap)
   doExpr(e);
   _if n = 19 _then _(                          % ap = the word below last's frame
     need(comma);
     doExpr(z);
     _if (z.ek # ek1) | (z.in # _NIL) | (z.reg = O) | (z.reg = '1') _then prErr(sVYZ, 3);
     w := [ek3, O, O, intType, _NIL, 0];
     emit(w, auANY, O, 'ВИ', z.reg);
     cnst(z, 1, intType);
     binop(minus, w, z);
     assign(e, w);
   _)
 _) _else _if n = 22 _then _(                   % bind("prompt\172"): a terminal
   _if tokKind = tkStr _then _(                 % line into INPUT, as Pascal's
     putIarg('15ПА', tok);                      % BIND (АДСИС's Ф, in СИАДС)
     getT
   _) _else _( prErr(sVYZ, 4); doExpr(e) _);
   putAlign('12ПВФ');
 _) _else _if n = 7 _then _(                    % exit(): to the end of main
   _if exitLab = O _then TNL(exitLab);
   putInsn('1ПИ13');
   cmd(cGOTO, exitLab);
 _) _else _(
   doExpr(e);
   toInt(e);
   _if n = 4 _then _(                           % ГГ(w): w without its leading zero bytes
     L12635(e);
     hold('14', 'ГГ');
   _) _else _if n = 16 _then _(                 % tnlset(c): tnl's labels start with c
     L12635(e);
     hold('16', 'SL');
   _) _else _if n = 18 _then _(                 % longjmp(jb, v): v, then jb in A
     need(comma);
     doExpr(w);
     toInt(w);
     L12635(w);
     putInsn('17ЗЧ');
     L12635(e);
     putAlign('16ПВLJ');
     ljUse := true;
   _) _else _if n = 6 _then _(                  % release(m): the heap back to mark m
     L12635(e);
     putIarg('ИК', '75231');
     putInsn('ЗЧ');
   _) _else _if n = 1 _then _(                  % printi
     cnst(w, 0, intType);
     L12635(w);
     putInsn('17ЗЧ');
     L12635(e);
     hold('16', 'ОWI');
   _) _else _(                                  % putchar: '\n' prints the line
     _if e.ek = ekCONST _then n := getConst(e.off) _else n := -1;
     L12635(e);
     _if n = 125 _then hold('16', 'РR')
     _else _if n >= 0 _then _( putInsn('1ЗЧ10'); hold('16', 'РО') _)
     _else _(                                   % 10(М1) gets '\n' too: РR ignores it
       TNL(l); TNL(m);
       putInsn('1ЗЧ10');
       cnst(w, 125, intType);
       putIarg('СР', w.off);
       putIarg('У0', l);
       hold('16', 'РО');
       cmd(cGOTO, m);
       cmd(cLAB, l);
       putAlign('16ПВРR');
       cmd(cLAB, m);
     _)
   _)
 _);
 curAU := 1;
 need(cparen);
_);
% assignment, op=, ++/--, a call: without the terminator
(* L 3 *) _proced simp1;
_var e1, e2:expr; op:char; _(
 _if (tokKind = tkIdent) & (curId # _NIL) & (curId@.cl = cFun) _then _(
   _if (curId@.lev = O) & ~isVal(ord(curId@.bas)) _then _( builtin(curId); exit _);
   unary(e1);
   dumpH(e1.in);
   exit
 _);
 _if (tokKind = tk0) & ((prev = oINC) | (prev = oDEC)) _then _(
   op := prev;
   getT;
   unary(e1);
   _if op = oINC _then op := plus _else op := minus;
   cnst(e2, 1, intType);
   compnd(op, e1, e2);
   exit
 _);
 unary(e1);
 _if (tokKind = tk0) & (prev = eq) _then _(
   getT;
   doExpr(e2);
   assign(e1, e2);
 _) _else _if (tokKind = tk0) & (prev = oASG) _then _(
   op := asgOp;
   getT;
   doExpr(e2);
   compnd(op, e1, e2);
 _) _else _if (tokKind = tk0) & ((prev = oINC) | (prev = oDEC)) _then _(
   _if prev = oINC _then op := plus _else op := minus;
   getT;
   cnst(e2, 1, intType);
   compnd(op, e1, e2);
 _) _else _if (tokKind = tk0) & ((prec(prev) > 0) | (prev = '≡136')) _then _(
   binRest(e1, 1, poolIdx);                     % p && f(), c ? f() : g()
   condRest(e1);
   _if e1.ty # _NIL _then _( toInt(e1); load(e1) _);
   dump(e1.in);
 _) _else _if e1.ek = ek3 _then _(              % x++, a call, (a && f())
   _if e1.ty = boolType _then load(e1)          % places a condition's labels
   _else _if e1.in # _NIL _then
   _if ((e1.in@.op = 'АС') | (e1.in@.op = 'АВ')) & (e1.in@.m = O) _then
   _if e1.in@.nxt # _NIL _then
   _if (e1.in@.nxt@.op = 'ЗЧ') | (e1.in@.nxt@.op = 'УИ') _then
     e1.in := e1.in@.nxt;                       % x++: its old value is not wanted
   dumpH(e1.in)
 _) _else prErr(sOPER, 2);
_);
% a statement's expression: a comma runs its operands in turn
(* L 3 *) _proced simple;
_(
 simp1;
 _while (tokKind = tk0) & (prev = comma) _do _( getT; simp1 _)
_);
(* L 3 *) _proced decl;+
% The autocode label of the goto label nm; def: it is defined here
(* L 3 *) _proced labRef(nm:alfa; _var lab:alfa; def:bool);
_var i:int; _(
 i := labB+1;
 _while (i <= labN) & (labNm[i] # nm) _do i := i+1;
 _if i > labN _then _(
   _if labN = 32 _then sysErr(25);
   labN := i;
   labNm[i] := nm;
   TNL(labA[i]);
   labD[i] := F;
 _);
 _if def _then _(
   _if labD[i] _then prErr(sOPER, 10);
   labD[i] := T;
 _);
 lab := labA[i];
_);
% the names made since mark leave the table, as ccom's exitScope: the newest
% are at the head of each chain
(* L 3 *) _proced trim(_var table:_array [0..127] _of idptr; mark:idptr);
 _(
 v2D := 0;
 _while v2D <= 127 _do _(
   obj2 := table[v2D];
   _if (obj2 # _NIL) & (obj2 >= mark) _then _(  % few chains have a new head
     _repeat obj2 := obj2@.nxt _until (obj2 = _NIL) | (obj2 < mark);
     table[v2D] := obj2
   _);
   v2D := v2D+1;
 _);
 _);
(*=c- L 3 *) _proced stmt;
_var e1, e2:expr; l1, l2, l3, sb, sd, cw, dl:alfa; m:pInst; i, k, lo, hi, j:int; wx, wy:word;
   bm, os:idptr; ds:bool;
(*=c+*)
(* L 4 *) _proced condE;                       % ( e ): the condition in e1
 _(
 need(oparen);
 commaExpr(e1);
 toCond(e1);
 need(cparen);
 _);
(* L 4 *) _proced cond(_var lab:alfa);         % ( e ): to a new label lab if false
 _( condE; TNL(lab); condJump(e1, lab) _);
(* L 4 *) _proced body(b, c:alfa; _var u:bool);  % a loop body; u: c is used
_var sb, sc:alfa; su:bool; _(
 sb := brkLab; sc := contLab; su := contU;
 brkLab := b; contLab := c; contU := false;
 stmt;
 u := contU;
 brkLab := sb; contLab := sc; contU := su;
 _);
_( (* stmt *)
 _if (tokKind # tkWord) | ((tok # kbreak) & (tok # kcont) & (tok # goto) & (tok # kret))
 _then flush;                                   % a jump statement may take it
 _if tokKind = tk0 _then _(
   _if prev = obrace _then _(
     % as ccom's blockStatement: the block's names end at its closing brace,
     % and its frame words are free again after it
     setup(bm); sb := v2B; ds := dSeen; dSeen := false;
     os := scopeM; scopeM := bm;
     getT;
     % 'register T *p = e;' at the head of a block, as in pas2c: p is an
     % ordinary pointer variable whose frame word is also its spill slot, and
     % its value stays in M(level+k) until the block ends, so that p->f is
     % one instruction. Other declarations, or no register left, ignore it
     i := pinN; lo := pinR;
     _while (tokKind = tkIdent) & (tok = kregis) _do _(
       getT;
       lastVar := _NIL; lastInit := false;
       _if isSpec _then decl _else prErr(sOPIS, 4);
       _if (lastVar # _NIL) & (pinN < 12) _then _(
         pinN := pinN+1;
         pinV[pinN] := lastVar;
         _if isWPtr(lastVar@.vty) & (pinR < 3) _then _(
           k := pinNew;
           lastVar@.bas := ptr(k);
           _if ~lastInit _then _( ГГ(level); putIarg(XTA, lastVar@.off) _);
           mapia(k, l1); putIarg('УИ', l1);
         _)
       _)
     _);
     _while (tokKind # tk0) | ((prev # cbrace) & (prev # eofc)) _do stmt;
     need(cbrace);
     _while pinN > i _do _(                    % the block's register names end here
       unlink(pinV[pinN]);
       pinN := pinN-1
     _);
     pinR := lo;
     _if dSeen _then _( trim(idTable, bm); trim(idTabA, bm) _);
     dSeen := ds; scopeM := os;
     mapai(v2B, k);
     _if k > hiB _then hiB := k;
     mapai(sb, j);
     _if v2T # O _then _( mapai(v2T, k); _if k >= j _then v2T := O _);
     v2B := sb;
     exit
   _);
   _if prev = semi _then _( getT; exit _);
 _);
 _if isSpec | ((tokKind = tkIdent) & (tok = kstati)) _then _( decl; exit _);
 _if tokKind = tkIdent _then _(                 % name: a label
   skipB;
   _if input@ = colon _then _(
     get(input);
     labRef(tok, l1, T);
     metka(l1);
     getT;
     stmt;
     exit
   _)
 _);
 _if tokKind = tkWord _then _(
   _if tok = goto _then _(
     getT;
     _if tokKind # tkIdent _then prErr(sOPER, 9)
     _else _( labRef(tok, l1, F); setAUInt; cmd(cGOTO, l1) _);
     getT;
     need(semi);
     exit
   _);
   _if tok = kasm _then _(
     prevOp := O;                               % its text is not ours to read
     pinMx := 3;                                % and may use M(level+1..level+3)
     % asm("text"): the text in ITM, from a left half; it has to end a
     % word, and the AU mode is unknown afterwards
     skipB;
     _if input@ = oparen _then get(input) _else prErr(sSIN, ord(oparen));
     skipB;
     _if input@ = dquote _then get(input) _else prErr(sSIN, ord(dquote));
     align;
     k := litEnc;
     litEnc := 0;
     _while (input@ # dquote) & (input@ # eofc) & (input@ # endl) _do
       _if (input@ = sp) | (input@ > '≡200') _then get(input)   % AITM takes no spaces
       _else _( output@ := litCh; put(output) _);
     litEnc := k;
     _if input@ = dquote _then get(input) _else prErr(sSIN, ord(dquote));
     leftInsn := T;
     curAU := 0;
     curLab := O;
     getT;
     need(cparen);
     need(semi);
     exit
   _);
   _if tok = ktyped _then _( decl; exit _);
   _if tok = if _then _(
     getT;
     setAUInt;
     setup(m);
     condE;
     % if (c) break; continue; goto L;: to the target when c holds, with no
     % ПБ to jump over (ccom inverts the branch over the ПБ at the label)
     l3 := O;
     _if tokKind = tkWord _then _(
       _if tok = kbreak _then l3 := brkLab
       _else _if tok = kcont _then _( l3 := contLab; contU := true _)
       _else _if (tok = kret) & (level # '1') & ~modeX _then _(  % return; (no value)
         skipB;
         _if input@ = semi _then l3 := exitL
       _)
       _else _if tok = goto _then _(
         getT;
         _if tokKind # tkIdent _then prErr(sOPER, 9) _else labRef(tok, l3, F)
       _)
     _);
     _if l3 # O _then _(
       e1.inv := ord(odd(e1.inv+1));
       condJump(e1, l3);
       rollup(m);
       getT;
       need(semi);
       _if (tokKind = tkWord) & (tok = else) _then _( getT; stmt _);
       exit
     _);
     TNL(l1);
     condJump(e1, l1);
     rollup(m);
     stmt;
     _if (tokKind = tkWord) & (tok = else) _then _(
       getT;
       TNL(l2);
       cmd(cGOTO, l2);
       cmd(cLAB, l1);
       stmt;
       cmd(cLAB, l2);
     _) _else cmd(cLAB, l1);
     exit
   _);
   _if tok = while _then _(
     getT;
     setAUInt;
     L13566(l1);
     setup(m); cond(l2); rollup(m);
     body(l2, l1, ds);
     setAUInt;
     cmd(cGOTO, l1);
     cmd(cLAB, l2);
     curAU := 1;
     exit
   _);
   _if tok = do _then _(
     getT;
     setAUInt;
     L13566(l1);
     TNL(l2); TNL(l3);
     body(l2, l3, ds);
     _if ds _then cmd(cLAB, l3);                % the continue label, if used
     _if (tokKind = tkWord) & (tok = while) _then getT _else prErr(sOPER, 3);
     setAUInt;
     setup(m);
     need(oparen);
     commaExpr(e1);
     toCond(e1);
     need(cparen);
     e1.inv := ord(odd(e1.inv+1));
     condJump(e1, l1);
     rollup(m);
     need(semi);
     cmd(cLAB, l2);
     curAU := 1;
     exit
   _);
   _if tok = for _then _(
     % init; to l1; sb: step; l1: cond (to l2 if false); body (continue: to
     % sb); to sb; l2:. The condition is held as a list while the step,
     % which comes after it in the source, is written. With no step, as
     % while: l1: cond; body (continue: to l1); to l1; l2:
     getT;
     need(oparen);
     setAUInt;
     _if (tokKind # tk0) | (prev # semi) _then _( setup(m); simple; rollup(m) _);
     need(semi);
     setAUInt;
     TNL(l2);
     setup(m);
     ds := (tokKind # tk0) | (prev # semi);
     _if ds _then _( commaExpr(e1); toCond(e1) _);
     need(semi);
     _if (tokKind = tk0) & (prev = cparen) _then _( L13566(l1); sb := l1 _)
     _else _(
       TNL(l1);
       cmd(cGOTO, l1);
       TNL(sb);
       cmd(cLAB, sb);
       setup(bm); simple; rollup(bm);
       setAUInt;
       cmd(cLAB, l1);
     _);
     _if ds _then condJump(e1, l2);
     rollup(m);
     need(cparen);
     body(l2, sb, ds);
     setAUInt;
     cmd(cGOTO, sb);
     cmd(cLAB, l2);
     curAU := 1;
     exit
   _);
   _if tok = kret _then _(
     getT;
     _if (tokKind # tk0) | (prev # semi) _then _(
       _if a22@.vty = _NIL _then prErr(sOPER, 4);
       setup(m);
       commaExpr(e2);                           % the result goes back in A
       conv(a22@.vty, e2);
       setAUInt;
       load(e2);
       dumpH(e2.in);
       rollup(m);
     _);
     need(semi);
     L4225(1);
     exit
   _);
   _if (tok = kbreak) | (tok = kcont) _then _(
     _if tok = kbreak _then l1 := brkLab _else _( l1 := contLab; contU := true _);
     _if l1 = O _then prErr(sOPER, 5) _else cmd(cGOTO, l1);
     getT;
     need(semi);
     exit
   _);
   _if tok = kswit _then _(
     getT;
     setup(m);
     need(oparen);
     commaExpr(e1);
     toInt(e1);
     need(cparen);
     % the value stays in A: only the jump to the dispatch comes between
     % (a call held at the end returns straight to it)
     setAUInt;
     load(e1);
     dumpH(e1.in);
     rollup(m);
     setAUInt;
     TNL(l1);
     cmd(cGOTO, l1);
     TNL(l2);
     sb := brkLab; k := swBase; sd := swDef;
     swBase := caseN; swDef := O; brkLab := l2;
     stmt;
     setAUInt;
     cmd(cGOTO, l2);
     metka(l1);
     lo := 0; hi := -1;
     i := swBase+1;
     _if i <= caseN _then _( lo := caseK[i]; hi := lo _);
     _while i <= caseN _do _(
       _if caseK[i] < lo _then lo := caseK[i];
       _if caseK[i] > hi _then hi := caseK[i];
       i := i+1
     _);
     j := caseN-swBase;
     dl := swDef;
     _if dl = O _then dl := l2;
     % a table from eight labels (its dispatch, 10 weighted, is the
     % chain's АСР, У0 for three and a third labels; common cases tend to
     % come first), with no more gaps than labels, or for a large switch
     % fewer than 2 * labels - 18
     _if (hi-lo >= 0) & (hi-lo < 512) & (j >= 8)
       & ((hi-lo+1 <= 2*j) | (hi-lo+19 < 3*j)) _then _(
       % dense: A := value-lo, checked against 0..hi-lo, is the index of a
       % table of one jump a word, as Pascal-autocode's case. Values without
       % a label go to the default. Under /*=Pn*/ a table of more than n
       % entries is packed, as pas2c: two jumps a word, the index A/2, and
       % the bit shifted out goes to Y: МР brings it back, so the left У0
       % takes an even value, the right ПБ an odd one
       ds := (modeP >= 0) & (hi-lo+1 > modeP);
       flush;
       cv.i := hi+1; putConst(cw, F); putIarg('АВ', cw);
       putIarg('У0', dl);
       cv.i := hi-lo+1; putConst(cw, F); putIarg('АС', cw);
       putIarg('У1', dl);
       _if ds _then putInsn('СД101');
       putInsn('УИ15');
       _if ds _then putInsn('МР');
       TNL(l3);
       putIarg('15ПБ', l3);
       align; ГГ(l3); write(icolon);            % no metka: its РА7 would shift the table
       j := lo;
       _while j <= hi _do _(
         l1 := dl;
         i := swBase+1;
         _while i <= caseN _do _( _if caseK[i] = j _then l1 := caseL[i]; i := i+1 _);
         _if ~ds _then _( putIarg('ПБ', l1); putSep(O) _)  % ПБ L=,
         _else _if (j-lo) _mod 2 = 0 _then putIarg('У0', l1) _else putIarg('ПБ', l1);
         j := j+1
       _);
       align
     _) _else _(
       % as pas2c: the value (in A) is compared with each label by АСР with
       % its difference from the one before (АСР undoes itself), then У0
       i := swBase+1;
       flush;
       wy.i := 0;
       _while i <= caseN _do _(
         wx.i := caseK[i];
         cv.b := (wx.b+wy.b)-(wx.b*wy.b);
         putConst(cw, F);
         putIarg('СР', cw);
         putIarg('У0', caseL[i]);
         wy.i := caseK[i];
         i := i+1;
       _);
       _if swDef # O _then cmd(cGOTO, swDef);
     _);
     metka(l2);
     caseN := swBase; swBase := k; swDef := sd; brkLab := sb;
     exit
   _);
   _if (tok = case) | (tok = kdefau) _then _(
     _if swBase < 0 _then prErr(sOPER, 6);
     TNL(l1);
     _if tok = case _then _(
       getT;
       _if ~constant(k) _then prErr(sOPER, 7);
       i := swBase+1;
       _while i <= caseN _do _( _if caseK[i] = k _then prErr(sOPER, 8); i := i+1 _);
       _if caseN = 200 _then sysErr(24);
       caseN := caseN+1;
       caseK[caseN] := k;
       caseL[caseN] := l1;
     _) _else _( swDef := l1; getT _);
     need(colon);
     metka(l1);
     exit
   _);
 _);
 setup(m);
 simple;
 rollup(m);
 _if (tokKind = tk0) & (prev = semi) _then getT
 _else _( prErr(sSIN, ord(semi)); skipSt _);
_);
(* L 3 *) _proced params(p:idptr; _var off:alfa);
_label 1;
_var v, last, pt, old:idptr; nm:alfa; h:int; more, reg:bool;
_(
 p@.alist := _NIL;
 p@.args := 0;
 last := _NIL;
 regPN := 0;
 getT;
 _if (tokKind = tk0) & (prev = cparen) _then _( getT; exit _);
 _repeat
   _if (tokKind = tk0) & (prev = dot) _then _(   % ..., after a named one: three
     _if p@.args = 0 _then prErr(sOPIS, 8);      % tokens, so that getT is not
     p@.args := p@.args+vaF; getT; need(dot); need(dot); _goto 1   % slowed
   _);
   reg := (tokKind = tkIdent) & (tok = kregis);
   _if reg _then getT;
   _if ~isSpec _then prErr(sOPIS, 7);
   spec(pt);
   declr(pt, nm, pt, h, old);
   more := (tokKind = tk0) & (prev = comma);
   _if pt = _NIL _then _(
     _if (p@.args # 0) | more | (nm # O) _then prErr(sOPIS, 8);
   _) _else _(
     _if pt@.k = kArr _then pt := mkPtr(pt@.bas);
     _if pt@.sz # 1 _then prErr(sOPIS, 9);
     new(v; off);                               % no trace: 7 words
     v@.cl := cConst;
     v@ := [nm, level, idTable[h]];
     idTable[h] := v;
     v@.vty := pt;
     v@.off := off;
     alfAdd(off, 1);
     p@.args := p@.args+1;
     _if reg & (regPN < 3) _then _( regPN := regPN+1; regP[regPN] := v _);
     _if last = _NIL _then p@.alist := v _else last@.bas := v;
     last := v;
   _);
   _if more _then getT;
 _until ~more;
1:
 need(cparen);
 _if last # _NIL _then last@.bas := p;
_);
% a function type's ( types ): a signature record like a function's own
% (fty, alist chained through bas, args); the names are not entered
(* L 3 *) _proced mkSig(* rt:idptr; _var s:idptr *)+
_label 1;
_var v, last, pt, old:idptr; nm:alfa; h:int; more:bool; _(
 new(s; args);
 s@ := [O, level, _NIL, _NIL, cFun, rt, _NIL, O, O, 0];
 last := _NIL;
 getT;
 _if (tokKind = tk0) & (prev = cparen) _then _( getT; exit _);
 _repeat
   _if (tokKind = tk0) & (prev = dot) _then _(
     _if s@.args = 0 _then prErr(sOPIS, 8);
     s@.args := s@.args+vaF; getT; need(dot); need(dot); _goto 1
   _);
   _if ~isSpec _then prErr(sOPIS, 7);
   spec(pt);
   declr(pt, nm, pt, h, old);
   more := (tokKind = tk0) & (prev = comma);
   _if pt = _NIL _then _(
     _if (s@.args # 0) | more _then prErr(sOPIS, 8);
   _) _else _(
     _if pt@.k = kArr _then pt := mkPtr(pt@.bas);
     _if pt@.sz # 1 _then prErr(sOPIS, 9);
     new(v; vty);
     v@ := [O, level, _NIL, _NIL, cVar, pt];
     s@.args := s@.args+1;
     _if last = _NIL _then s@.alist := v _else last@.bas := v;
     last := v;
   _);
   _if more _then getT;
 _until ~more;
1:
 need(cparen);
_);
% a function, the token is (: a prototype or a definition
(* L 3 *) _proced funDef(rt:idptr; nm:alfa; h:int; old:idptr);
_var skip, sb, sc:alfa; pn, r, cf, r1, pu:int; p1, sm:idptr; _(
 _if old # _NIL _then _(
   _if (old@.cl # cFun) | (old@.chain = _NIL) _then _( prErr(sOPIS, 1); old := _NIL _)
 _);
 _if old = _NIL _then _(
   new(obj1; chain);                            % to chain: 11 words
   TNL(v26);
   TNL(v27);
   obj1@ := [nm, level, idTable[h], _NIL, cFun, rt, _NIL, v27, v26, 0, _NIL];
   idTable[h] := obj1;
   (*=a1*)_if nm = 'main' _then mainId := obj1;
   _if (nm = 'ftoa') & (level = '1') _then ftoaId := obj1;(*=a0*)
 _) _else obj1 := old;
 v28 := level;
 alfAdd(level, 1);
 % functions nest at most two deep (level 4), as deep as СИ's own source,
 % so that the registers M(level+1..level+3) exist for register pointers
 mapai(level, pn);
 _if pn > 4 _then prErr(sOPIS, 26);
 v27 := '6';
 setup(v2L);
 sm := scopeM; scopeM := v2L;
 params(obj1, v27);
 setup(v25);
 protoD := false;
 _if (tokKind = tk0) & ((prev = semi) | (prev = comma)) _then _(
   _if old = _NIL _then _(
     obj1@.chain := fwdProcList;
     fwdProcList := obj1;
   _);
   level := v28;
   trim(idTable, v2L);
   trim(idTabA, v2L);
   scopeM := sm;
   protoD := true;                              % the ; or , is decl's
   exit
 _);
 _if old # _NIL _then _(                       % the prototype is satisfied
   _if fwdProcList = obj1 _then fwdProcList := obj1@.chain
   _else _(
     obj2 := fwdProcList;
     _while obj2@.chain # obj1 _do obj2 := obj2@.chain;
     obj2@.chain := obj1@.chain;
   _);
   obj1@.chain := _NIL;
 _);
 _if (tokKind # tk0) | (prev # obrace) _then _( prErr(sOPIS, 10); skipSt; level := v28; scopeM := sm; exit _);
 _if v28 # '1' _then _(                        % nested, as in pasauto: its code
   setAUInt;                                    % goes where the parent is, so
   TNL(skip);                                   % jump over it
   cmd(cGOTO, skip);
   sb := brkLab; sc := contLab; brkLab := O; contLab := O;
 _);
 pn := pinB; pinB := pinN;                    % the outer pins are not this function's
 r := pinR; pinR := 0;
 cf := curFn; pu := pinMx; pinMx := 0;
 % register formals, pointers to words, as the block's register pointers;
 % a parameter's bas chains the list, so pinV gets a record of its own,
 % found by its offset; L4225 loads the registers after the prologue
 r1 := 1;
 _while r1 <= regPN _do _(
   p1 := regP[r1];
   _if isWPtr(p1@.vty) & (pinR < 3) _then _(
     pinN := pinN+1;
     new(pinV[pinN]; off);
     pinV[pinN]@.lev := p1@.lev;
     pinV[pinN]@.off := p1@.off;
     pinV[pinN]@.bas := ptr(pinNew)
   _);
   r1 := r1+1
 _);
 programme(v27, obj1);
 fnF[curFn] := fnF[curFn]+pinMx;               % the registers its entry saves
 svU[fnF[curFn] _div 8, pinMx] := true;
 mapai(v27, v2D);
 mapia(v2D-2-pinMx, v27);                      % Zik has pushed 2+k words
 curFn := cf; pinMx := pu;
 pinN := pinB; pinB := pn; pinR := r;
 P4511(7, obj1@.lbl, v27);
 level := v28;
 rollup(v25);
 trim(idTable, v2L);
 trim(idTabA, v2L);
 scopeM := sm;
 protoD := false;
 _if v28 # '1' _then _(
   cmd(cLAB, skip);
   curAU := 1;
   brkLab := sb; contLab := sc;
 _);
 getT;
 _);
(*=c- L 3 *) _proced decl(* *)+
_var bt, t2, v, old:idptr; nm:alfa; h:int; e1, e2:expr; more, st:bool; b:alfa;
(*=c+*)
(* L 4 *) _proced addVar;
 _(
 _if old # _NIL _then prErr(sOPIS, 1);
 _if t2 = _NIL _then _( prErr(sOPIS, 2); t2 := intType _);
 _if st | (level = '1') _then _( b := v2B; v2B := gTop _);    % a global word
 new(v; off);                                   % no trace: 7 words
 v@ := [nm, level, idTable[h], _NIL, cVar, t2, v2B];
 _if st _then v@.lev := '1';
 lastVar := v;
 idTable[h] := v;
 alfAdd(v2B, t2@.sz);
 _if (tokKind = tk0) & (prev = eq) _then _(
   getT;
   _if (tokKind = tkStr) & (t2@.k = kArr) & (t2@.bas = charType) _then _(
     _if t2@.sz = 0 _then _(                    % char s[] = "...": its length
       t2 := mkArr(charType, strLen+1);
       v@.vty := t2;
       alfAdd(v2B, t2@.sz);
     _);
     e1 := [ek1, v@.off, level, t2, _NIL, 0];
     e2 := [ek1, tok, O, t2, _NIL, 0];
     _if v@.lev = '1' _then _(
       _if gsN = 32 _then sysErr(25);
       gsN := gsN+1;
       gsD[gsN] := v@.off;
       gsS[gsN] := tok;
       gsZ[gsN] := t2@.rng@.hi+1;              % its length
     _) _else _( setAUInt; P13734(e1, e2) _);
     getT;
     _if v@.lev = '1' _then _( gTop := v2B; v2B := b _);
     exit
   _);
   doExpr(e2);
   toInt(e2);
   e1 := [ek1, v@.off, level, t2, _NIL, 0];
   _if st _then _(                              % once, at the start: a constant
     _if (e2.ek # ekCONST) | (e2.in # _NIL) | (t2@.k = kArr) _then prErr(sOPIS, 30)
     _else _(
       _if gsN = 32 _then sysErr(25);
       gsN := gsN+1;
       gsD[gsN] := v@.off;
       gsS[gsN] := e2.off;
       gsZ[gsN] := 0;
     _)
   _) _else _if level = '1' _then _(
     load(e2);
     e1.in := e2.in;
     form2(fCMD, e1, 'ЗЧ');
     append(gInit, e1.in);
     gInit := e1.in;
   _) _else _(
     setAUInt;
     P13734(e1, e2);
     lastInit := true;                          % the value is still in A
   _)
 _);
 _if v@.lev = '1' _then _( gTop := v2B; v2B := b _)
 _);
_(
 dSeen := true;
 _if (tokKind = tkWord) & (tok = ktyped) _then _(
   getT;
   spec(bt);
   declr(bt, nm, t2, h, old);
   _if old # _NIL _then prErr(sOPIS, 1);
   new(v; k);
   v@ := [nm, level, idTable[h], t2, cType, 1, kAlias];
   idTable[h] := v;
   need(semi);
   exit
 _);
 st := (tokKind = tkIdent) & (tok = kstati);                                  % static: a global word, unless
 _if st _then _( getT; st := level # '1' _);    % in the file, where it is one
 spec(bt);
 _if (tokKind = tk0) & (prev = semi) _then _( getT; exit _);
 declr(bt, nm, t2, h, old);
 % as ccom's declRun: a name followed by ( is a function, among variables
 % too, and a prototype may be followed by more declarators
 _repeat
   _if (tokKind = tk0) & (prev = oparen) _then _(
     funDef(t2, nm, h, old);
     _if ~protoD _then exit                     % a definition ends it
   _) _else addVar;
   more := (tokKind = tk0) & (prev = comma);
   _if more _then _( lookup := 0; getT; declr(bt, nm, t2, h, old) _);
 _until ~more;
 need(semi);
_);
(* L 3 *) _proced header;
_var prog:idptr; v33:alfa; i, k, m:int;
(*=c- L 4 *) _proced dumpConst(_var an, ak:int);(*=c+*)
_( code(4СЧ3=УИ5,6ПА46=ПБfirst,loop:);
 put(output);
 code(first:14ПАcheck=ПБstart,zero:14ПВdigit=,check:У0zero=,nezero:);
 put(output);
 code(14ПАnezero=ПБdigit,again:);
 put(output); code(ВИ6=);
 output@ := ;
 code(ВИ5=4СР4,У0fin=5СА1,ПБloop=,);
 code(start:5СЧ=,4ЗЧ6=15ПА-17,digit:4СЧ6=СД/-3/,4ЗЧ6=МР,);
 output@ := ;
 code(=15КЦnext,ПБagain=,next:14ПБ=,fin:);
 put(output);
_);
_( (* header *)
  new(prog; chain);
  (*=a1*)prog@.nm := 'СИ';(*=a0*)
  prog@.orignm := 'АД';
  prog@.lbl := 'СА';
  prog@.alist := _NIL;
  prog@.args := 0;
  prog@.vty := _NIL;
  v33 := zero;
  getT;
  _if modeL _then ГГ('ПВ;``К') _else ГГ('В;` `К');
  write('Д=0000,ЗАГР=77040,LОАD,UNLОАD,СН,Ч=12,LI=4,ИА=74000,УРЕГ=ИА(3),Z0=УРЕГ(2),ПБИ15,ЕF,Н,Т,Е,ОС=Е(5),SL=ОС(2),Z64,РR=SL(10),МОD=РR(3),VR,СПТ,СПЛ,RF=VR(5),ЧМ1,ГТ=RF(5),RС=ГТ(6),СР=RС(4),АВ,ОВ,RWF,СТХТ=ОВ(5),WS,WС,WА,WВ,WI,WR,WL,ОWS,ОWС,ОWА,ОWВ,ОWI,ОWR,ОWL,ИК=ОWL(2),СЧ,ЗЧ,ЦУ=74136,ТR=74141,D=74145,N=74151,РА=74173,R=74202,АL=74206,GI=74222,RI=74251,РО=74257,RО=74313,МI=74323,UN=74337,РF=74715,GF=74760,СL=75075,ГА=75104,ЯГА=75115,ТNL=75165,ОV=75241,IА=75361,АI=75363,ГГ=75365,Ф=74655,RSR=75714,ПФ=74013,',
    'РRNТF=74413,РUТС=75002,FРRNТ=74407,GЕТС=74723,FОРЕN=75674,FСLОS=75547,ТМРFL=75056,FILES=75650,RЕWND=75541,',
    'Н;КД,К;');
  programme(v33, prog);
  P3330;
  % ВЫХ, ВЫХi: return from a C function of level 2, i with the result in A,
  % as pas2c's C/E does (АДСИС's Е loads the caller's frame through A):
  % M17 := M13, Mi := the old Mi from frame word 2, M13 := the caller's
  % frame, then to the return address, all through ИК/ПА; РА3 first, since
  % a caller is in integer mode after a call (a real result may have left
  % real mode). ВЫХiSk, ..., ВЫХiS1 before it give back the k registers
  % Zik saved in frame words 3..2+k, by ИК/ПА too, so A is kept.
  i := 2;
  _while i <= 7 _do _(
    _if extras[i] # O _then _(
      m := 3;
      _while (m > 0) & ~svU[i, m] _do m := m-1;
      _for k := m _downto 1 _do _(
        wVyx(i); write('S', k:0, ':13ИК', k+2:0, '=', i+k:0, 'ПА,')
      _);
      wVyx(i);
      write(':РА3=13ПИ17,13ИК2=', i:0, 'ПА,13ИК=13ПА,17ИК1=ПБ,')
    _);
    i := i+1
  _);
  % setjmp/longjmp, as pas2c's: a jmp_buf is 9 words, M13 (the frame),
  % M17 (the stack), M16 (where setjmp returns), then M2..M7 (the display
  % and the register pointers), which the frames longjmp skips do not give
  % back. SJ: A = jb, returns 0. LJ: A = jb, the value on the stack (0
  % gives 1); it loads the registers through C, which leaves A alone
  _if sjUse _then
    write('SJ:УИ14=ВИ13,14ЗЧ=ВИ17,14ЗЧ1=ВИ16,14ЗЧ2=ВИ2,14ЗЧ3=ВИ3,',
      '14ЗЧ4=ВИ4,14ЗЧ5=ВИ5,14ЗЧ6=ВИ6,14ЗЧ7=ВИ7,14ЗЧ10=СЧ,РА3=16ПБ,');
  _if ljUse _then
    write('LJ:УИ14=17СЧ,СР=У1LJ1,15ПА1=ВИ15,LJ1:14ИК=13ПА,14ИК1=17ПА,',
      '14ИК3=2ПА,14ИК4=3ПА,14ИК5=4ПА,14ИК6=5ПА,14ИК7=6ПА,14ИК10=7ПА,',
      'РА7=14ИК2,ПБ=,');
  % each function's entry and exit, now that the helpers are defined
  _if fnN > 0 _then _(
    write('Э;');
    i := 1;
    _while i <= fnN _do _(
      k := fnF[i] _div 8;
      m := fnF[i] _mod 4;                      % the registers saved
      ГГ(pfx('Z', fnL[i])); write(':Z', k*10+m:0);
      _if fnF[i] _mod 8 >= 4 _then write('U');
      ГГ(',', pfx('X', fnL[i])); write(':'); wVyx(k);
      _if m > 0 _then write('S', m:0);
      write(icomma);
      i := i+1
    _);
    write('К;')
  _);
  _if bytes _then _(
    % ЛБ: A = byte address p -> A = the byte. p times the reciprocal of 6
    % is q, the word, to М15, and in Y the fraction f = k/6 and a little.
    % f*(-48) is -8k-1, to М11: the byte is word q >> (40 - 8k) & 0377.
    write('ЛБ:РА3=АУ'); ГГ(inv6);
    write(',УИ15=МР100,АУ'); ГГ(cM48);
    write('=УИ11,15СЧ=11СД151,ЛУ'); ГГ(c377);
    write('=14ПБ,');
    % ЗБ: stack top = p, A = the byte; pops p, returns the byte in A.
    % f*48 is 8k, to М11, and the word gets
    % w ^= (w & (0377<<40 >> 8k)) ^ (c<<40 >> 8k)
    write('ЗБ:РА3=ЛУ'); ГГ(c377);
    write(',17СМ-2=АУ'); ГГ(inv6);
    write(',УИ15=МР100,АУ'); ГГ(c48);
    write('=УИ11,17СЧ-1=СД30,11СД100=СМ'); ГГ(cHi);
    write(',11СД100=15ЛУ,17СР=15СР,15ЗЧ=17СЧ,17СА-1=14ПБ,');
  _);
  write('Х:Н;11,С;');
  dumpConst(pool[9], pool[poolIdx]);
  write('Н;1,С;');
  printOct(withSp(prog@.nm));
  write(icomma);
  printOct(getDate);
  write(icomma, 'Н;5,Л;ДХ,Н;7,К;10ПВУРЕГ=');
  putSep('ИА');
  write('10СА-10=10ПБАД,');
  P4511(7, 'СА', v33);
_);
_( (* programme *)
 _if tok = sp _then _(
   init;
   _if input@ = hatch _then _(                  % the very first character; a
     get(input);                                % marker there is #1
     _if input@ > '9' _then second;
     ppDone := T;
     lineNum := 0;
     _while input@ # endl _do get(input)
   _);
   header;
   exit
 _);
 v2B := a21;
 % As pasauto: each function is an autocode block, so that its labels leave
 % AITM's name table at Е; (the function's own name is global, with *)
 v2J := level = '1';
 _if ~v2J _then _( align; ГГ('В;К;') _);
 v2V := O;
 v2T := O;
 hiB := 0;
 swBase := -1;
 curAU := 1;
 _if level = '1' _then _(
   gsN := 0;
   gTop := v2B;
   setup(scopeM);
   sharePtr(intType); sharePtr(charType); sharePtr(alfaType);    % int *, char *,
   sharePtr(realType); sharePtr(_NIL);          % unsigned *, double *, void *
   _while (tokKind # tk0) | (prev # eofc) _do _(
     _if isSpec | ((tokKind = tkWord) & (tok = ktyped)) | (tok = kstati) _then decl
     _else _( prErr(block, 1); skipSt _)
   _);
   v2B := gTop;
   _if fwdProcList # intType _then prErr(block, 23);
   _if mainId = _NIL _then prErr(block, 24);
 _);
 TNL(v26);
 _if (*=c-*)(v26 & 01603777T # 0)(*=c+*) & (seqGOST # chr(75)) _then _(
   seqGOST := succ(seqGOST);
   MAPГA(seqGOST, seqITM);
   TNL(seqITM)
 _);
 L4225(0);
 curLab := O;
 _if level = '1' _then _(
   % C globals start as zero: 1:12 and up
   mapai(v2B, v2D);
   v2D := v2D-10;
   _if v2D > 0 _then _(
     putIarg(XTA, zero);
     mapia(v2D, v26);
     ГГ('15ПА-');
     putSep(v26);
     TNL(v28);
     metka(v28);
     mapia(v2D+10, v26);
     putIarg('1ИА', v26);
     putInsn('15ЗЧ');
     ГГ('15КЦ');
     putSep(v28);
   _);
   v2D := 1;
   _while v2D <= gsN _do _(                     % strings and statics' constants
     obj1 := intType;
     _if gsZ[v2D] # 0 _then obj1 := mkArr(charType, gsZ[v2D]);
     e1 := [ek1, gsD[v2D], level, obj1, _NIL, 0];
     e2 := [ek1, gsS[v2D], O, obj1, _NIL, 0];
     _if gsZ[v2D] = 0 _then e2.ek := ekCONST;
     P13734(e1, e2);
     v2D := v2D+1;
   _);
   dump(gInit);
   _if heapUse | (modeK # 100) _then _(
     % as pasauto: CL makes a heap of modeK K words at M17 (4K unless
     % /*=Kn*/ says otherwise), after the globals are cleared, which would
     % clear its control pair; without it AL uses whatever pair 75231 holds
     _if modeK = 100 _then modeK := 4;
     ГГ('12ПА'); (*=m+*)mapia(modeK*1024, v26); putInsn(v26);(*=m-*)
     cmd(call16, 'СL');
   _);
   _if rtUse & (ftoaId # _NIL) _then _(        % printf's %e and %f call it
     ГГ('15ПА'); putSep(ftoaId@.orignm);
     putInsn('ВИ15'); putInsn('ЗЧПФ')
   _);
   % tmpfile's zones: СПТ makes the list of the free ones on the stack, as
   % a Pascal program with files does at its start
   _if tmpUse _then cmd(call16, 'СПТ');
   % the FILEs, on the stack after them: as many as the driver's ФАЙЛЫ N
   _if fileUse _then cmd(call16, 'FILES');
   _if mainId # _NIL _then cmd(call16, mainId@.orignm);
   _if exitLab # O _then cmd(cLAB, exitLab);    % exit(): M13 = M1 already
   curAU := 0;
   setAUInt;
   % print a last line without '\n': АДСИС's OUTPUT holds one when its
   % pointer 75224 has left the start 75205 or its byte mask 74254 the
   % initial 74216 (RO resets both, PO moves them)
   TNL(v26); TNL(v28);
   putIarg(XTA, '75224');
   putIarg('СР', '75205');
   putIarg('У1', v28);
   putIarg(XTA, '74254');
   putIarg('СР', '74216');
   putIarg('У0', v26);
   cmd(cLAB, v28);
   putAlign('16ПВРR');
   cmd(cLAB, v26);
 _) _else _(
   lb0 := labN; lb1 := labB; labB := labN;
   getT;
   _while (tokKind # tk0) | ((prev # cbrace) & (prev # eofc)) _do stmt;
   v2D := labB+1;
   _while v2D <= labN _do _(                    % a goto to a label never defined
     _if ~labD[v2D] _then _( tok := labNm[v2D]; prErr(sOPER, 11) _);
     v2D := v2D+1;
   _);
   labN := lb0; labB := lb1;
 _);
 mapai(v2B, v2D);
 _if hiB > v2D _then mapia(hiB, v2B);           % the deepest block's words
 L4225(1);
 align;
 _if ~v2J _then ГГ('Е;К;');
 a21 := v2B;
_);

_function time:int;_( code(Э0634=,); time :=; _);
% the driver's word 01120, still in page 33: drum 25 when СИПРЕП has run
_function srcDsc:int;_( code(ИА67120=СЧ,); srcDsc :=; _);
_(
  elapsed := time;
  code(ЗЧ75776=);
  tok := sp;
  (*=a1*)_if srcDsc = 250000B _then writeln(' ПРЕПРОЦЕССОР: 0 ОШИБОК')
  _else writeln(' СИ-АВТОКОД 0.1');
  programme(tok, curId);
  _if errSeen _then 27721: fatal(1);
  (*=a0*)write('Н;66005,Е;!≡1400000000');
  mapia(poolIdx+1, tok);code(ПБZ0=);
_).
