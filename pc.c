/*=K8*/                                 /* as pasauto: the stack lies above the heap, below ПАСК at 066000 */
/* pc.c: the Pascal-autocode translator (КВСЕ, 2248:01101) in СИ, translated
   from pasauto.pas (pasauto-92d39cb with 2248's set-constructor patch) by
   tools/p2c.py --generic and then by hand (doc/pascal.md) */

enum {
  spaces = '      ',
  sp = ' ',
  asg = '\200',
  c4096 = 4096,
  T = 1,
  F = 0,
  O = '0',
  branch = 'branch',
  back = 'back',
  kexit = 'exit',
  select = 'select',
  not = 'not',
  and = 'and',
  or = 'or',
  label = 'label',
  type = 'type',
  with = 'with',
  downto = 'downto',
  kfor = 'for',
  repeat = 'repeat',
  until = 'until',
  kwhile = 'while',
  kdo = 'do',
  to = 'to',
  go = 'go',
  kif = 'if',
  then = 'then',
  kelse = 'else',
  kgoto = 'goto',
  begin = 'begin',
  in = 'in',
  kdiv = 'div',
  mod = 'mod',
  extern = 'extern',
  const = 'const',
  var = 'var',
  functi = 'functi',
  proced = 'proced',
  nil = 'nil',
  record = 'record',
  kcase = 'case',
  of = 'of',
  end = 'end',
  array = 'array',
  file = 'file',
  set = 'set',
  icomma = /*=A0*/ ',',
  icolon = ':',
  ieq = '=',
  e050 = 'Э050',
  asn = 'СД',
  vm = 'ВМ',
  yta = 'МР',
  xts = 'СМ',
  mv = 'МВ',
  utm = 'СА',
  pi = 'ПИ',
  aox = 'ЛС',
  wtc = 'ИК',
  ntr = 'РА',
  mul = 'АУ',
  div = 'АД',
  add = 'АС',
  rsub = 'ОВ',
  xxta = 'СЧ',
  utc = 'ИА',
  sub = 'АВ',
  vtm = 'ПА',
  ita = 'ВИ',
  uj = 'ПБ',
  u1a = 'У1',
  uza = 'У0',
  avx = 'ИЗ',
  aex = 'СР',
  vjm = 'ПВ',
  atx = 'ЗЧ',
  aax = 'ЛУ',
  z64 = 'Z64',
  bp = '10',
  bputc = '10ИА',
  istar = '*',
  zz = /*=A1*/ 'z',
  c127 = 127,
  i6 = 06400000000000006,
  c100 = 100,
  auANY = 0,
  auINT = 1,
  auSETINT = 2,
  auFL = 3,
  auSETFL = 4,
  cType = 0,
  cConst = 1,
  cVar = 2,
  cFun = 3,
  cField = 4,
  cCase = 5,
  c6 = 6,
  kSc = 0,
  kRng = 1,
  kPtr = 2,
  kSet = 3,
  kArr = 4,
  kRec = 5,
  kFile = 6,
  kAlias = 7,
  ekCONST = 0,
  ek1 = 1,
  ek2 = 2,
  ek3 = 3,
  tk0 = 0,
  tkIdent = 1,
  tkWord = 2,
  tkInt = 3,
  tkStr = 4,
  tkReal = 5,
  tkChar = 6,
  tkField = 7,
  block = 'БЛОК',
  arrow = '@',
  dot = '.',
  oparen = '(',
  colon = ':',
  semi = ';',
  lt = '<',
  gt = '>',
  star = '*',
  slash = '/',
  minus = '-',
  plus = '+',
  eq = '=',
  neq = '#',
  qu = '\'',
  comma = ',',
  cparen = ')',
  obrack = '[',
  cbrack = ']',
  one = /*=A0*/ '13',
  zero = '12',
  e48 = 04000000000000000,
  fLD = 3,
  fTRUNC = 4,
  fNEG = 6,
  fSUB = 7,
  fZERO = 8,
  fLDSTK = 10,
  fLEA = 11,
  fUVTM15 = 12,
  fVTM11 = 13,
  fAU23 = 15,
  fORZ64 = 16,
  fIMUL = 17,
  fTOREAL = 18,
  fPSH = 19,
  fMOD2 = 20,
  fADD1 = 21,
  fSUB1 = 22,
  fCHKPARM = 24,
  fWTC = 25,
  fEMPTY = 26,
  fXTS = 27,
  fLAB = 0,
  fGOTO = 1,
  fU1A = 2,
  fUZA = 3,
  fCMD = 4,
  fBCALL = 5,
  fVTM15 = 7,
  fBVTM15 = 8,
  fSTKOP = 9,
  fPUSH = 10,
  fCALL = 11,
  fFIXRT = 12,
  fST11 = 14,
  fVJM14 = 15,
  fSETREG = 16,
  fEQ = 17,
  fMATH = 19,
  fMVSTK = 20,
  fOVFL = 22,
  fCALL1 = 23,
  cLAB = 0,
  cGOTO = 1,
  call14 = 8,
  cLEA = 11,
  call16 = 12,
  cCOPY = 14,
  mask = '070000',
  max = 1000000000000,
  packed = /*=A1*/ 'PACKED',
  fp = 'ФОРПАР',
  val = 0,
  ref = 1,
  fun = 2,
  proc = 3,
  param = 'ПАРАМ',
  bpaex = /*=A0*/ '10СР',
  bpaax = '10ЛУ',
  spaex = '17СР',
  c4 = '15СЧ',
  c5 = '17СР-1',
  c6Ж1 = '15СР',
  c7 = '16ПВIS',
  sel = 0,
  ins = 1,
  shft = 2,
  mnojit = /*=A1*/ 'МНОЖИТ',
  stfun = 'СТФУН',
  perem = 'ПЕРЕМ',
  imod = /*=A0*/ 'MOD',
  termЖ1 = /*=A1*/ 'TERM',
  oMUL = 0,
  oDIVR = 1,
  oAND = 2,
  oDIVI = 3,
  oMOD = 4,
  c80 = 80,
  oADD = 0,
  oSUB = 1,
  oOR = 2,
  eErr = 'EXPR',
  zun = /*=A0*/ 'UN',
  zia = 'IА',
  zai = 'АI',
  ztnl = 'ТNL',
  zgg = 'ГГ',
  zga = 'ГА',
  zyaga = 'ЯГА',
  ziaca = '1ИАСА',
  zpvro = '16ПВRО',
  zpvpo = '16ПВРО',
  zpvgi = '16ПВGI',
  zpvri = '15ПВRI',
  zpvpr = '16ПВРR',
  zpvsl = '16ПВSL',
  wri = /*=A1*/ 'WRITE',
  ENDENUM
};
struct word {
  union {
    struct {
      unsigned a;
    };
    struct {
      unsigned b;
    };
    struct {
      int i;
    };
    struct {
      struct ident *id;
    };
    struct {
      double r;
    };
  };
};
struct typchain {
  struct typchain *nxt;
  struct ident *t1;
  struct ident *t2;
};
struct labels {
  int num;
  int line;
  unsigned lev;
  unsigned lab;
  struct labels *nxt;
  int def;
};
struct ident {
  unsigned nm;
  unsigned lev;
  struct ident *nxt;
  struct ident *bas;
  int cl;
  union {
    struct {
      int sz;
      int k;
      union {
        struct {
          int lo;
          int hi;
        };
        struct {
          int max;
          unsigned lstoff;
        };
        struct {
          struct ident *rng;
          unsigned eszoff;
        };
        struct {
          int pck;
        };
      };
    };
    struct {
      struct ident *vty;
      unsigned off;
      int trace;
    };
    struct {
      struct ident *ety;
      unsigned eoff;
      struct ident *nxtelt;
    };
    struct {
      struct ident *fld5;
      struct ident *fld6;
      struct ident *fld7;
      struct ident *fld8;
    };
    struct {
      struct word cs5;
      int cs6;
      struct word cs7;
      struct word cs8;
    };
    struct {
      struct ident *fty;
      unsigned desc;
      struct ident *alist;
      unsigned lbl;
      unsigned orignm;
      int args;
      struct ident *chain;
      struct ident *setup;
    };
  };
};
struct expr {
  int ek;
  unsigned off;
  unsigned reg;
  struct ident *ty;
  struct inst *in;
  int inv;
};
struct inst {
  struct inst *nxt;
  int au;
  unsigned m;
  unsigned op;
  unsigned a;
};
struct extFile {
  unsigned nm;
  int nuz;
  int len;
  int def;
  struct extFile *nxt;
};
struct oneinsn {
  struct oneinsn *next;
  int mode;
  unsigned ir;
  unsigned op;
  unsigned addr;
};
struct item {
  struct item *f0;
  int off;
  unsigned f2;
  unsigned f3;
};
int ich, och;                 /* input@, output@ */
/* Pascal-autocode built-ins without a СИ counterpart */
int iabs(int x) { if (x < 0) return -x; return x; }
/* pck/unpck: six word-per-character elements <-> a word, first in the high byte */
unsigned pck(int *v) { unsigned w; w = v[0]; w = w << 8 | v[1]; w = w << 8 | v[2]; w = w << 8 | v[3]; w = w << 8 | v[4]; return w << 8 | v[5]; }
void unpck(int *v, int w) { int k; for (k = 5; k >= 0; k--) { v[k] = w & 0377; w = w >> 8; } }
/* shift(x, n): СД 64+n, right for n > 0, left for n < 0 */
unsigned shift(unsigned x, int n) { if (n >= 0) return x >> n; return x << -n; }
/* minel(s): the least element of a set, the highest bit */
int minel(unsigned s) { int n; n = 0; while (s && !(s >> 47)) { n++; s = s << 1; } return n; }
/* card(s): the elements of a set */
int card(unsigned s) { int n; n = 0; while (s) { n = n + (s >> 47); s = s << 1; } return n; }
struct psave {
  unsigned *a21;
  struct ident **a22;
  struct ident *obj1;
  struct ident *obj2;
  struct ident *v23;
  struct ident *v24;
  struct ident *v25;
  unsigned v26;
  unsigned v27;
  unsigned v28;
  unsigned v29;
  unsigned v2A;
  unsigned v2B;
  unsigned v2C;
  int v2D;
  int v2E;
  int v2F;
  int v2G;
  int v2H;
  int v2I;
  int v2J;
  int isFunc;
  struct ident *v2L;
  struct ident *v2M;
  struct ident *lhs;
  struct ident *newConst;
  struct labels *v2P;
  struct labels *v2Q;
  struct inst *stLabs;
  int v2S;
  int constOp;
  int constVal;
  unsigned v2V;
  unsigned v2W;
};
struct pstate {
  struct psave s;                /* kept across a nested programme */
} pg;                            /* programme's frame */
int modeB;
double rval;
int hasFiles;
int hasExtFiles;
int modeF;
int modeG;
int u16z;
int modeDe;
int modeCH;
int modeeL;
int inInclude;
int errcnt;
int maxerr;
int nLex;
int lineNum;
int hash;
int ival;
int curWith;
int nWith;
int poolIdx;
int strLen;
int poolStart;
int poolAddr;
int dynMem;
int modeK;
int reqAU;
int curAU;
unsigned XTA;
unsigned tok;
unsigned level;
unsigned two;
unsigned curOff;
unsigned curLab;
unsigned nilOff;
unsigned basReg;
unsigned defSection;
unsigned fname;
int *u47z;
int endl;
int seqGOST;
int seqITM;
int prev;
int tokKind;
int lookup;
int undefCnt;
int modeA;
struct word cv;
int allowUndef;
int allowLong;
int modeC;
int known;
int leftInsn;
int needToken;
int unsMd;                              /* pasauto's unsigned */
int errSeen;
int modeE;
int modeP;
int modeT;
int modeR;
int modeM;
int modeL;
int silent;
int modeI;
int skipping;
int modeX;
struct ident *curId;
struct ident *fwdProcList;
struct ident *curRec;
struct ident *textFile;
struct ident *inFile;
struct ident *outFile;
struct ident *ptrType;
struct ident *setType;
struct ident *boolType;
struct ident *intType;
struct ident *realType;
struct ident *charType;
struct ident *alfaType;
struct ident *dummyId;
int extCnt;
int entrCnt;
int elapsed;
int savedNum;
int stdin[8];                           /* INPUT's state while an include file is read */
int modeV;
int modeS;
int g100z;
int noDisplay;
int octal;
int doOctal;
struct extFile *curExtF;
struct extFile *extFList;
unsigned extFcnt;
int funcHelper;
int gotoHelper;
int varHelper;
unsigned rets[6][6];
unsigned extras[17];
struct ident *idTable[128];
struct ident *idTabA[128];
struct expr withs[19];
int dummy[4];
int pool[4096];
struct labels *labList;
struct typchain *tchain;
int extSym[101];
int entryS[101];
int u4837z;
int u4838z;
void P3330(void);
void programme(unsigned *a21, struct ident **a22);
void init(void);
void getT(void);
void doComment(void);
int typeCheck(struct ident *t1, struct ident *t2);
void parseType(int restrict, unsigned tname, struct ident **ret, int bckt);
void doFields(int *sz, struct ident *rec, struct ident *head);
void form1(int n, struct expr *ret);
void form2(int f, struct expr *ret, unsigned arg);
void factor(struct expr *ret);
void doExpr(struct expr *ret);
void actPar(struct ident *a31, struct inst **a32);
void LValue(struct expr *ret);
void factor(struct expr *ret);
void stdCall(int *l3v10z, struct expr *ret, struct ident **v31, int *v32, int *v33, unsigned *v34, int *v35);
void doSet(int *l3v10z, struct expr *ret, struct ident **v31, int *v32, int *v33, unsigned *v34, int *v35);
void LValue(struct expr *ret);
void L16651(int a41, unsigned *l3v10z, struct inst **l3v16z, unsigned *v3D);
void term(struct expr *ret);
void doDIVI(struct expr *ret, struct expr *v35);
void sexpr(struct expr *ret);
void doStmt(void);
void standProc(struct inst **l3v10z, unsigned *stName, unsigned *v31, unsigned *v32, unsigned *v33, int *v34, unsigned *v35, int *v37, struct inst **v3B, struct expr *e1, struct expr *e2, struct ident **t1, struct ident **t2);
void header(void);
void wrInt(int i)
{
  printi(i);
}
void wrFName(void)
{
  if (inInclude)
    {
      { ГГ('*ФАЙЛ '); ГГ(fname); }
      putchar('\n');
    }
}
void fatal(int i)
{
  rewrite();
  wrFName();
  if (i == 0)
    putstr("ВСТРЕТИЛСЯ КОНЕЦ ФАЙЛА");
  else if (i == 1)
    {
      putstr("НЕ ЗАКРЫТА УСЛ СЕКЦИЯ");
      ГГ(' СТР.=');
      wrInt(ival);
    }
  else if (i == 2)
    {
      putstr("ВЛОЖЕННОСТЬ !");
      ГГ(' СТР.=');
      wrInt(lineNum);
    }
  else if (i == 3)
    putstr("НЕ ЗАКРЫТ КОММЕНТАРИЙ");
  else if (i == 4)
    {
      { ГГ('ФАЙЛ '); ГГ(fname); }
      putstr(" НЕ НАЙДЕН");
    }
  else if (i == 5)
    {
      ГГ('В ');
      wrInt(lineNum);
      putstr(" СТРОКАХ ОБНАРУЖЕНО ");
      wrInt(errcnt);
      ГГ(' ОШИБ.');
    }
  else
    {
      putstr("ОШ ПРЕПРОЦЕССОРА");
      ГГ(' СТР.=');
      wrInt(lineNum);
    }
  putchar('\n');
  asm("ПБ76002=,");                      /* back to ПУЛЬТ */
}
void errMsg(unsigned a, int i)
{
  rewrite();
  wrFName();
  switch (a) {
  case 'ОШИБКА':
    {
      putstr("ТРЕБУЕТСЯ ");
      if (i == 0)
        putstr("ЗАПЯТАЯ");
      else if (i == 1)
        putstr("ПРОСТАЯ ПЕРЕМЕННАЯ");
      else if (i == 2)
        putstr("КОНСТАНТА");
      else
        {

        }
    }
    break;
  case 'to':
    {
      if (i == 0)
        putstr("НЕЛЬЗЯ ПРИСВАИВАТЬ ФАЙЛЫ");
      else if (i == 1)
        putstr("НЕСООТВ ТИПОВ ПРИ := ");
      else if (i >= 2 && i <= 4)
        {
          ГГ('МЕТКА ');
          wrInt(ival);
          if (i == 2)
            putstr(" ОТСУТСТ В СПИСКЕ МЕТОК");
          else if (i == 3)
            {
              putstr(" УЖЕ ОПРЕД В СТРОКЕ ");
              wrInt(cv.i);
            }
          else
            putstr(" НЕ ОПРЕД");
        }
      else if (i == 5)
        putstr("ИД НЕ ОПРЕД");
      else if (i == 6)
        putstr("ИД НЕ ПЕРЕМЕН");
      else if (i == 7)
        putstr("ДВАЖДЫ ОПИСАН ВНЕШ ФАЙЛ");
      else if (i == 8)
        putstr("НЕПРАВ ПАРАМ ДЛЯ ВНЕШ ФАЙЛА");
      else if (i == 9)
        putstr("INРUТ∨ОUТРUТ НЕЛЬЗЯ");
      else if (i == 10)
        putstr("МЕТКИ И GОТО В ВRАNСН НЕЛЬЗЯ");
    }
    break;
  case 'sexpr':
    {
      if (i == 0)
        putstr("УНАРНЫЕ + - ТОЛЬКО ДЛЯ RЕАL ИЛИ ЦЙ");
      else if (i == 1)
        putstr("ДОЛЖНЫ БЫТЬ ТИПЫ RЕАL ИЛИ ЦЙ");
      else if (((i == 2)) || ((i == 3)))
        putstr("ТРЕБУЮТСЯ ДРУГИЕ ТИПЫ ОПЕРАНДОВ");
    }
    break;
  }
}
void varF1(unsigned a31, int *j)
{
  { ГГ(/*=A0*/ 'F'); ГГ(a31); }
  putstr(":УИ15=15И1");
  ГГ(a31);
  putstr(",ЛУZ64=У");
  putchar(((((unsigned)0240000000000 << (*j) & 04000000000000000) != 0)) ? '0' : '1');
  { ГГ('O'); ГГ(a31); }
  ГГ(',15ПА');
  printi((*j));
  ГГ('=ПБМI,');
  if ((*j) == 15)
    putstr("Э;ОРF:РО,ОGF:GI,ОRWF:RО,К;ОRF:16ПИ15=ПБRI,");
  else
    (*j) = (*j) + 1;
}
void varF2(unsigned a31, int *j)
{
  { ГГ('F'); ГГ(a31); ГГ(':12ПА'); ГГ(a31); ГГ('=14ПАО'); ГГ(a31); }
  putchar(icomma);
  if ((*j) == 25)
    putstr("FW:УИ15=15И0FW(2),17СЧ=12ПБ,ЛУZ64=У0FW(4),17СЧ=14ПБ,15ПА21=ПБМI,");
  else
    ГГ('ПБFW=,');
  (*j) = (*j) + 1;
}
void P3330(void)
{
  int i;
  int j;
  int ii;
  int m;
  unsigned a;
  /* P3330 */
  putstr("У;А1,К;");
  for (i = 3; i <= 8; i++)
    for (j = 1; j <= i - 2; j++)
      {
        a = rets[i - 3][j - 1];
        if (a != O)
          {
            ГГ(a);
            putchar(icolon);
            ii = i;
            ГГ('13ПИ');
            a = mapia(i);
            ГГ(a);
            while (ii >= j + 2)
              {
                { ГГ('='); ГГ(a); ГГ('СЧ2,УИ'); }
                m = ii - 1;
                a = mapia(m);
                ГГ(a);
                ii = ii - 1;
              }
            ГГ('=16ПБ,');
          }
      }
  if (extras[17 - 1] != O)
    putstr("IS:17СЧ=ИЗЧМ1,УМ11=11СД100,СРИА=17СМ-2,11СД100=17ЗЧ-2,15СР=17ЛУ,17СР=15ЗЧ,16ПБ=,");
  if (modeX)
    {
      ГГ('Э;Z1:');
      if (extras[15 - 1] != utc)
        ГГ('Z8,');
      else
        ГГ('Z1Z,');
      putstr("ОРF:РО,ОGF:GI,ОRWF:RО,К;");
    }
  else
    {
      i = 1;
      while (i <= 16)
        {
          if (extras[i - 1] != O)
            switch (i - 1) {
            case 0:
              putstr("Э;СОС:ИА(1236),СОЯ:СОС(1),К;DS:14СЧ=УИ14,ВИ12=СР13,У0DS(6)=СЧСОС,14ЗЧ=ВИ12,14ЗЧ1=ВИ14,ЗЧСОС=16ПБ,СЧСОЯ=14ЗЧ,ВИ14=ЗЧСОЯ,16ПБ=,");
              break;
            /* Proc/func entry helpers */
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
              /* no printf: СИАДС would replace АДСИС, which the program translated needs */
              putstr("Z");
              printi(i);
              putstr(":РА3=ВИ13,17ПИ13=17ПИ");
              printi(i);
              putstr(",ВМ16=ВМ");
              printi(i - 1);
              putstr(",13ЗЧ2=14ПБ,");
              break;
            case 7:
              putstr("ПА:УИ15=15И0ПА(4),15СЧ=У1ПА(3),15СЧ1=ИА,УИ15=16ПБ,ЛУZ64=У0ПА(7),1ИА10=15ПА,16ПБ=,1ИА7=15ПА,16ПБ=,");
              break;
            case 8:
              {
                putstr("ВИ:УИ15=15И0ВИ(2),");
                putstr("15СЧ2=16ПБ,ЛУZ64=16У0,СЧ13=16ПБ,");
              }
              break;
            /* Basic routines for formal parameters-files */
            case 9:
              {
                j = 12;
                varF1('РF', &j);
                varF1('GF', &j);
                varF1('RWF', &j);
                varF1('RF', &j);
              }
              break;
            /* Write routines for formal parameters-files */
            case 10:
              {
                j = 20;
                varF1('WS', &j);
                varF2('WС', &j);
                varF2('WА', &j);
                varF2('WВ', &j);
                varF2('WI', &j);
                varF2('WR', &j);
                varF1('WL', &j);
              }
              break;
            /* ROUND */
            case 11:
              putstr("АС:РА=15ПААС+2,15АС=ПБТR,Ч;0.5,К;");
              break;
            case 12:
              putstr("ПБ:1ПИ15=16ПВRС,13СЧ1=СД117,СД37=У0Е,ПБЕF=,");
              break;
            /* BRANCH */
            case 13:
              putstr("ТОШ:17ЗЧ=16ПВRО,11СЧ=14ПВГГ,СЧ=17СМ-2,16ПВОWI=,16ПВРR=,1СЧLI=У076002,17СЧ=ПБВА,ЕА:ВМ15=1СМLI,17ПИ15=ВМ15,1ЗЧLI=РА3,16ПБ=,NА:ВИ15=1ИКLI,ЗЧ-1=16ПБ,FА:1ИКLI=17ПА-2,17СЧ2=1ЗЧLI,РА3=16ПБ,ВА:РА3=ВМ13,1АВLI=У1ВА1,ВА3:13СЧ1=СД117,17ЗЧ=14ПА77777,ВИ14=17ЛУ,У0ВА2=УИ14,14ИА=14ПВ,ВА2:13СЧ=УИ13,ВА6:1АВLI=У0ВА3,15ПАВА4=16ПВВА8,ВА7:1ИКLI=СЧ,У0ВА5=1ЗЧLI,ВИ13=ПБВА6,ВА5:15ПАВА9=16ПВ76005,ПБПБ=,А;ВА9:ВЫХОД ,ПО АLТ,С;3640000000000000,К;ВА8:17СЧ-1=15У0,1ИКLI=СР-2,15У0=1ИКLI,СЧ-2=15У0,16ПБ=,ВА4:ВИ13=14ПВRSR,ВА10:1ИКLI=17ПА1,17ИК-2=ПБ,ВА1:15ПАВА10=16ПВВА8,ПБВА7=,FАМ:16ПВFА=,15КЦFАМ=12ПБ,");
              break;
            /* Database procedures (OPEND, GETD, PUTD, etc.) */
            case 14:
              {
                if (extras[15 - 1] == utc)
                  putstr("Z1:РА3=СЧ5,");
                else
                  putstr("ВDОШ:ЗЧ1=16ПИ15,16ПВ76005=,11ПАВDТ=ПБТОШ,А;ВDТ:ОШВD= ,К;ВD:ВИ4=11ЗЧ33,11ПИ4=15ИАВDVЕС,СЧ=4ЗЧ3,4ПБ2=,С;ВDVЕС:0,0,2512141131,26211511,221411,27231411,201411,К;Z1:РА3=СЧ6,СД66=УИ4,СД54=ЛС74014,ЗЧ2=Э0702,ИК5=СЧСЧ1,ЗЧ1=4ПИ5,ВИ4=ЗЧ5,5СА2000=ВИ5,4ЗЧ16=5СА2000,ВИ5=4ЗЧ17,5СА2000=СЧ1,5ЗЧ1=2ПАВDОШ,ВИ2=4ЗЧ11,ВИ5=,");
                putstr("УИ1=1ПИ17,1ПИ13=15ПВRI,СЧ=1ЗЧLI,14ПИ16=ПБRО,");
              }
              break;
            /* Parameter count/type checking for formal parameters-routines */
            case 15:
              {
                putstr("ПВ:ВИ15=ВМ13,СД61=17ЛС,16ПБ=,ВП7:ВИ16=ВМ13,12СМ=СД117,17ЗЧ=12ИК,ПБ=,ВП6:17СЧ=УМ13,УИ16=16ПБ,ВП:17СИ11=11ПИ13,ВП1:12СЧ=У0ВП2,11СР3=У0ВП3,12СЧ=СР13,У1ВПШ=11СЧ3,СР");
                ГГ(two);
                putstr("=У0ВП4,СР13=У1ВПШ,17СА100=ВИ11,ВМ12=ВМ13,ВМ14=ВМ15,17ЗЧ=11ИА2,12ПА=12ИК,СЧ4=У1ВПШ,12СЧ=СД117,14ПВRSR=,12ИК=16ПВ,17СЧ=УМ15,УМ14=УМ13,УМ12=УИ11,17СЧ10=17СА-100,ПБВП5=,ВП4:11ИК2=СЧ,ВП5:13ЗЧ2=13СА1,12СА1=11СА2,ПБВП1=,ВП3:11СЧ2=ПБВП5,ВП2:11СЧ3=У1ВПШ,17СЧ=ПБRSR,ВПШ:17СЧ=14ПВRSR,11ПАВПТ=СЧ13,ПБТОШ=,А;ВПТ:ФПАРОШ,К;");
              }
              break;
            }
          i = i + 1;
        }
    }
}
unsigned getDate(void)
{
  unsigned rsl;
  int k;
  unsigned l;
  k = 00000377777600000;
  l = '3 1   ';
  /* the date from Э050 114 into l; rsl is slot 6, k 7, l 8 (Pascal: 3, 4, 5) */
  asm("Э050114=,2СБ7=2РБ10,СД120=2ЗЧ7,МР=СД70,2ЗЧ10=МР,2СМ10=СД140,17ЛС=2СМ7,СД60=17ЛС,ПБВЫХ=,");
  return rsl;
}
void printOct(unsigned v)               /* 16 octal digits */
{
  int k;
  for (k = 0; k < 16; k++) {
    putchar((v >> 45) & 7);
    v = v << 3;
  }
}
int inverse(int i)
{
  int rsl;
  int v31;
  double v32;
  double v33;
  v31 = e48;
  v33 = i;
  v32 = 1.0;
  /* i is slot 6, rsl 7, v31 8, v32 9, v33 10 (Pascal: result 3, i 4) */
  asm("2СЧ11=РА3,2АД12=2АС10,ЦС13=ПБВЫХ,");
  return rsl;
}
void alfAdd(unsigned *ret, int val)
{
  int i;
  i = mapai((*ret));
  (*ret) = mapia(val + i);
}
void putSep(void)
{
  och = leftInsn ? ieq : icomma;
  leftInsn = !leftInsn;
  curLab = O;
  putchar(och);
}
void putInsn(unsigned a31)
{
  ГГ(a31);
  putSep();
}
void modBase(void)
{
  if (modeX)
    putInsn(bputc);
}
void idxBase(void)
{
  if (modeX)
    ГГ(bp);
}
void basInsn(unsigned a31)
{
  idxBase();
  putInsn(a31);
}
void putIarg(unsigned a31, unsigned a32)
{
  { ГГ(a31); ГГ(a32); }
  putSep();
}
void putAlign(unsigned a31)
{
  ГГ(a31);
  if (leftInsn)
    ГГ('=,');
  else
    {
      putchar(icomma);
      leftInsn = T;
    }
  curLab = O;
}
void align(void)
{
  if (!leftInsn)
    {
      putchar(icomma);
      leftInsn = !leftInsn;
    }
}
void setAUInt(void)
{
  if (curAU != 1)
    {
      putInsn('РА7');
      curAU = 1;
    }
}
void metka(unsigned a31)
{
  align();
  ГГ(a31);
  putchar(icolon);
  setAUInt();
  curLab = a31;
}
void dump(register struct inst *K)
{
  unsigned T;
  struct inst *N;
 q:
  if (K == 0)
    return;
 qX: ;
  if (K->nxt != 0)
    {
      if (((((K->op == XTA)) && ((K->nxt->op == atx))) && ((K->nxt->m == '17'))) && ((K->nxt->a == O)))
        {
          K->op = xts;
          if (K->m == O)
            K->m = basReg;
          N = K->nxt;
          K->nxt = K->nxt->nxt;
        }
      else
        if (((((K->nxt->op == wtc)) || ((K->nxt->op == utc)))) && ((K->au != auANY)))
          {
            N = K->nxt;
           loop:
            while (N->nxt != 0)
              {
                T = N->nxt->op;
                if (((T == utc)) || ((T == wtc)))
                  N = N->nxt;
                else
                  goto loopX;
              }
           loopX: ;
            N->au = K->au;
          }
      dump(K->nxt);
    }
  /* 4017 */
  switch (K->au) {
  case auANY:

    break;
  case auINT:
    if (curAU != 1)
      {
        putInsn('РА3');
        curAU = 1;
      }
    break;
  case auSETINT:
    curAU = 1;
    break;
  case auFL:
    if (curAU != 2)
      {
        putInsn('РА');
        curAU = 2;
      }
    break;
  case auSETFL:
    curAU = 2;
    break;
  }
  /* 4050 */
  if (K->m == label)
    if (K->a != O)
      metka(K->a);
    else
      {
        T = tnl();
        align();
        putstr("10ПВУРЕГ=,");
        { ГГ(T); ГГ(':10СА-'); }
        putInsn(T);
      }
  else
    {
      if ((K->m != O))
        ГГ(K->m);
      /* There is a way to write the condition below without resorting to */
      /* disabling type checking, by using unions and bit sets; */
      /* it results in differences using const 0 in location 0 vs the constant pool. */
      if ((((((((K->a & mask) != 0)) && (((K->a & 07777400000000000) == 0))) && (((K->a & mask) != mask))) && ((K->op != utm))) && ((K->op != utc))) && ((K->op != wtc)))
        {
          ГГ(utc);
          if (K->a != O)
            putInsn(K->a);
          ГГ(K->op);
        }
      else
        {
          ГГ(K->op);
          if (K->a != O)
            ГГ(K->a);
        }
      putSep();
      if (((K->op == vjm)) || ((K->op == 'Э050')))
        align();
    }
}
void prErr(unsigned a31, int a32)
{
  if (silent)
    return;
  errMsg(a31, a32);
  /* error messages */
  { ГГ(/*=A1*/ '***ОШ.'); ГГ(a31); ГГ('='); }
  wrInt(a32);
  ГГ(' СТР.=');
  wrInt(lineNum);
  ГГ('.NLЕХ=');
  wrInt(nLex);
  { ГГ('.ИД='); ГГ(tok); ГГ('.СИМ='); ГГ(prev); }
  puts(".КОНТЕКСТ");
  asm("16ПВСТХТ=,");                    /* АДСИС: the source context */
  errSeen = T;
  errcnt = errcnt + 1;
  if (errcnt > maxerr)
    fatal(5);
}
void error(unsigned a31, int a32)
{
  silent = F;
  prErr(a31, a32);
  fatal(5);
}
void sysErr(int n)
{
  error('SУS', n);
}
void L4225(int a31)
{
  unsigned v31;
  struct ident *v32;
  curLab = O;
  switch (a31) {
  case 1:
    {
      ГГ(/*=A0*/ 'ПБЕ');
      if (pg.s.v2V != O)
        ГГ('F');
    }
    break;
  case 0:
    {
      v32 = (*pg.s.a22);
      align();
      if (level != '1')
        {
          a31 = mapai(level);
          extras[a31 - 1] = utc;
        }
      if (!pg.s.v2J)
        putchar(istar);
      ГГ(v32->orignm);
      putchar(icolon);
      v31 = МАРЯГА(v32->nm);
      if ((v31 == v32->orignm))
        {
          putstr("10ПВУРЕГ=,10СА-");
          ГГ(v32->orignm);
          putstr("(1)=14ПВСН,");
        }
      a31 = v32->vty == 0 ? 3 : 4;
      v31 = a31;                         /* v31 := ; after it */
      if (v32->args > 1)
        {
          v31 = mapia(-(a31 + v32->args));
          a31 = mapai(level);
        }
      if (v32->args == 0)
        {
          ГГ('14ПВZ');
          putAlign(level);
        }
      else if (v32->args == 1)
        {
          { ГГ('17ЗЧ'); ГГ(v31); ГГ('=14ПВZ'); ГГ(level); }
          putchar(icomma);
        }
      else
        {
          putstr("ВМ13=17СА");
          ГГ(v31);
          putstr(",РА3=17ПИ13,17ПИ");
          printi(a31);
          putstr("=ВМ16,ВМ");
          printi(a31 - 1);
          putstr("=13ЗЧ2,");
        }
      v31 = МАРЯГА(v32->nm);
      { ГГ('`'); ГГ(v31); ГГ('`17СА'); ГГ(v32->lbl); }
      curAU = 1;
    }
    break;
  }
  putSep();
}
void cmd(int a31, unsigned a32)
{
  unsigned v31;
  if (modeX)
    if ((a31 < 4))
      if ((a31 != 0))
        ГГ(bp);
    else if ((((a31 == 11)) || ((a31 == 10))) || ((a31 == 8)))
      putInsn(bputc);
  switch (a31) {
  case cLAB:
    {
      align();
      ГГ(a32);
      putchar(icolon);
      curLab = a32;
      return;
    }
    break;
  case cGOTO:
    {
      ГГ(uj);
     L4412:
      ГГ(a32);
    }
    break;
  case 2:
    {
      ГГ('У1');
      goto L4412;
    }
    break;
  case 3:
    {
      ГГ('У0');
      goto L4412;
    }
    break;
  case 4:
  case 5:
  case 6:
  case 7:
  case 9:
    error(in, a31);
    break;
  case 8:
    {
      ГГ('14ПВ');
     L4424:
      putAlign(a32);
      return;
    }
    break;
  case 10:
    {
      ГГ('12ПА');
      goto L4412;
    }
    break;
  case 11:
   L4431:
    {
      ГГ('15ПА');
      goto L4412;
    }
    break;
  case 12:
    {
      ГГ('16ПВ');
      goto L4424;
    }
    break;
  case 13:
    goto L4431;
    break;
  case cCOPY:
    {
      { ГГ('15ПА-'); ГГ(a32); }
      putSep();
      v31 = tnl();
      metka(v31);
      putstr("12ИА=15СЧ");
      ГГ(a32);
      putstr(",16ИА=15ЗЧ");
      ГГ(a32);
      putchar(icomma);
      if (modeX)
        {
          putstr("10ИА=15КЦ");
          ГГ(v31);
          putchar(icomma);
          return;
        }
      else
        {
          { ГГ('15КЦ'); ГГ(v31); }
        }
    }
    break;
  }
  putSep();
}
void P4511(int a31, unsigned a32, unsigned a33)
{
  if (a31 == 5)
    {
      align();
      modBase();
      { ГГ('15ПА'); ГГ(a32); }
      putstr("=ВИ15,СД");
      ГГ(a33);
      putstr("=13ЛС1,13ЗЧ1");
      putSep();
    }
  else if (a31 == 6)
    {
      { ГГ('12ПА-'); ГГ(a33); }
      putSep();
      modBase();
      { ГГ('15ПА'); ГГ(a32); }
      putSep();
      putAlign('14ПВГТ');
    }
  else
    { ГГ('Э;'); ГГ(a32); ГГ(icolon); ГГ(a33); ГГ(',К;'); }
}
void preDecl(unsigned a41, struct ident **a42)
{
  int v41;
  struct ident *v42;
  v42 = (struct ident *)malloc(9);
  /* predeclared objectsare made of same size 9 */
  v41 = mapai((a41 & '177'));
  {
    register struct ident *rp = v42;
    rp->nm = a41;
    rp->lev = 0;
    rp->nxt = idTable[v41];
    rp->bas = 0;
    rp->cl = 0;
    rp->sz = 1;
    rp->k = 0;
  }
  idTable[v41] = v42;
  (*a42) = v42;
}
void declConst(unsigned a41, unsigned a42)
{
  struct ident *v41;
  preDecl(a41, &v41);
  v41->cl = cConst;
  v41->vty = curId;
  v41->off = a42;
}
void declStFun(unsigned name, int *i)
{
  struct ident *p;
  p = (struct ident *)malloc(6);
  (*i) = mapai((name & '177'));
  {
    register struct ident *rp = p;
    rp->nm = name;
    rp->lev = 0;
    rp->nxt = idTable[(*i)];
    rp->cl = cFun;
    rp->sz = curId;
  }
  p->bas = ival;
  ival = ival + 1;
  idTable[(*i)] = p;
}
void init(void)
{
  int i;
  /* init */
  u4837z = 075;
  u4838z = 0313;
  i = 0;
  while (i <= 127)
    {
      idTable[i] = 0;
      idTabA[i] = 0;
      i = i + 1;
    }
  modeA = 1;
  modeB = modeA;
  lineNum = modeB;
  level = lineNum;
  modeC = level;
  leftInsn = modeC;
  needToken = leftInsn;
  modeM = needToken;
  noDisplay = modeM;
  modeR = noDisplay;
  modeP = modeR;
  modeT = modeP;
  curAU = modeT;
  fname = spaces;
  reqAU = 0;
  modeE = reqAU;
  dynMem = modeE;
  nWith = dynMem;
  lookup = nWith;
  nLex = lookup;
  extFcnt = nLex;
  two = extFcnt;
  errSeen = two;
  silent = errSeen;
  hasFiles = silent;
  hasExtFiles = hasFiles;
  defSection = hasExtFiles;
  skipping = defSection;
  modeF = skipping;
  modeG = modeF;
  modeV = modeG;
  modeS = modeV;
  funcHelper = modeS;
  gotoHelper = funcHelper;
  varHelper = gotoHelper;
  modeDe = varHelper;
  modeCH = modeDe;
  modeeL = modeCH;
  octal = modeeL;
  doOctal = octal;
  inInclude = doOctal;
  modeL = inInclude;
  unsMd = modeL;
  allowLong = unsMd;
  modeX = allowLong;
  basReg = modeX;
  XTA = xxta;
  endl = 0175;
  extCnt = -1;
  entrCnt = extCnt;
  modeK = 100;
  /* pasauto never sets modeI (option I) itself: КВСЕ reads a frame word
     that in ПУЛЬТ is not 0, so writeln calls РR */
  modeI = T;
  poolStart = (int)&pool[9 - 1];
  poolAddr = poolStart - 9;
  u47z = 0;
  tchain = u47z;
  curId = tchain;
  curRec = curId;
  labList = curRec;
  extFList = labList;
  errcnt = 0;
  maxerr = 10;
  nilOff = '11';
  pool[9 - 1] = 064000;                 /* ord(_NIL): Pascal-autocode's nil */
  pool[9 + 1 - 1] = 0;
  pool[9 + 2 - 1] = 1;
  poolIdx = 11;
  seqGOST = /*=A1*/ 'А';
  seqITM = МАРГА(seqGOST);
  tnlset(seqITM);
  i = 1;
  while (i <= 17)
    {
      extras[i - 1] = O;
      i = i + 1;
    }
  extras[15 - 1] = utc;
  i = 3;
  while (i <= 8)
    {
      pg.s.v2E = 1;
      while (pg.s.v2E <= i - 2)
        {
          rets[i - 3][pg.s.v2E - 1] = O;
          pg.s.v2E = pg.s.v2E + 1;
        }
      i = i + 1;
    }
  preDecl('ВООLЕА', &boolType);
  preDecl('INТЕGЕ', &intType);
  preDecl('СНАR', &charType);
  preDecl(O, &setType);
  {
    setType->bas = intType;
    setType->k = kSet;
  }
  preDecl('RЕАL', &realType);
  preDecl('00АLFА', &alfaType);
  preDecl('0УКNIL', &ptrType);
  ptrType->k = kPtr;
  curId = boolType;
  declConst('FАLSЕ', zero);
  declConst('ТRUЕ', one);
  preDecl('ТЕХТ', &textFile);
  textFile->bas = charType;
  textFile->k = kFile;
  textFile->sz = 30;
  textFile->pck = 8;
  preDecl('INРUТ', &inFile);
  inFile->cl = cVar;
  inFile->vty = textFile;
  inFile->off = '7';
  preDecl('ОUТРUТ', &outFile);
  outFile->cl = cVar;
  outFile->vty = textFile;
  outFile->off = '10';
  fwdProcList = intType;
  curId = 0;
  ival = 0;
  declStFun('РUТ', &i);
  /* 0 */
  declStFun('GЕТ', &i);
  /* 1 */
  declStFun('RЕWRIТ', &i);
  /* 2 */
  declStFun('RЕSЕТ', &i);
  /* 3 */
  declStFun('NЕW', &i);
  /* 4 */
  declStFun('UNРСК', &i);
  /* 5 */
  declStFun('РСК', &i);
  /* 6 */
  declStFun('ЕХIТ', &i);
  /* 7 */
  declStFun('РRINТО', &i);
  /* 8 */
  declStFun('НАLТ', &i);
  /* 9 */
  declStFun('МАРIА', &i);
  /* 10 */
  declStFun('МАРАI', &i);
  /* 11 */
  declStFun('ТNL', &i);
  /* 12 */
  declStFun('ГГ', &i);
  /* 13 */
  declStFun('МАРГА', &i);
  /* 14 */
  declStFun('МАРЯГА', &i);
  /* 15 */
  declStFun('СОDЕ', &i);
  /* 16 */
  declStFun('SЕТUР', &i);
  /* 17 */
  declStFun('RОLLUР', &i);
  /* 18 */
  declStFun('WRIТЕ', &i);
  /* 19 */
  declStFun('WRIТЕL', &i);
  /* 20 */
  declStFun('DISРОS', &i);
  /* 21 */
  declStFun('RЕАD', &i);
  /* 22 */
  declStFun('RЕАDLN', &i);
  /* 23 */
  declStFun('ОРЕND', &i);
  /* 24 */
  declStFun('РUТD', &i);
  /* 25 */
  declStFun('GЕТD', &i);
  /* 26 */
  declStFun('DЕLD', &i);
  /* 27 */
  declStFun('МОDD', &i);
  /* 28 */
  declStFun('NЕWD', &i);
  /* 29 */
  declStFun('ВIND', &i);
  /* 30 */
  declStFun('INS', &i);
  /* 31 */
  ival = 0;
  curId = realType;
  declStFun('SQRТ', &i);
  /* 0 */
  declStFun('SIN', &i);
  /* 1 */
  declStFun('СОS', &i);
  /* 2 */
  declStFun('АRСТАN', &i);
  /* 3 */
  declStFun('АRСSIN', &i);
  /* 4 */
  declStFun('LN', &i);
  /* 5 */
  declStFun('ЕХР', &i);
  /* 6 */
  declStFun('АВS', &i);
  /* 7 */
  curId = intType;
  declStFun('ТRUNС', &i);
  /* 8 */
  curId = boolType;
  declStFun('ОDD', &i);
  /* 9 */
  curId = intType;
  declStFun('ОRD', &i);
  /* 10 */
  curId = charType;
  declStFun('СНR', &i);
  /* 11 */
  declStFun('SUСС', &i);
  /* 12 */
  declStFun('РRЕD', &i);
  /* 13 */
  curId = boolType;
  declStFun('ЕОF', &i);
  /* 14 */
  curId = ptrType;
  declStFun('RЕF', &i);
  /* 15 */
  declStFun('РТR', &i);
  /* 16 */
  curId = intType;
  declStFun('SQR', &i);
  /* 17 */
  declStFun('RОUND', &i);
  /* 18 */
  declStFun('SЕL', &i);
  /* 19 */
  declStFun('САRD', &i);
  /* 20 */
  declStFun('МINЕL', &i);
  /* 21 */
  curId = boolType;
  declStFun('ЕОLN', &i);
  /* 22 */
  declStFun('SНIFТ', &i);
}
unsigned withSp(unsigned a31)
{
  unsigned rsl;
  int a[13];
  int i;
  unpck(&a[1], a31);
  a31 = spaces;
  unpck(&a[7], a31);
  i = 1;
  while (i <= 6)
    {
      if (a[i] != 0)
        {
          a31 = pck(&a[i]);
          rsl = a31;
          return rsl;
        }
      i = i + 1;
    }
  return rsl;
}
void orExp64(int *a31, int *a32)
{
  (*a32) = (*a31) | 06400000000000000;  /* 015 shifted out through Y */
}
void putConst(unsigned *offset, int force)
{
  int i;
  pool[poolIdx] = cv.i;                 /* pool[poolIdx+1]: the sentinel */
  if (!force)                           /* the same word already in the pool */
    {
      i = poolStart;
      asm("УИ5=,");
      i = cv.i;
      asm("ПОИСК:2СЧ10=5СР,У0НАШЛИ=5КЦПОИСК,НАШЛИ:ВИ5=2ЗЧ10,");
      i = i - poolAddr;
      if (i <= poolIdx) {
        (*offset) = mapia(i);
        return;
      }
    }
  poolIdx = poolIdx + 1;
  if (poolIdx >= 4096)
    sysErr(23);
  (*offset) = mapia(poolIdx);
}
void forceName(unsigned arg)
{
  int dum;
  int a[12];
  int i;
  unsigned res;
  unpck(&a[6 - 1], arg);
  i = 6;
  while (a[i - 1] == 0)
    i = i + 1;
  arg = spaces;
  unpck(&a[i - 6 - 1], arg);
  res = pck(&a[6 - 1]);
  cv.a = res;
  putConst(&curOff, T);
}
void putName(unsigned arg)
{
  int dum;
  int a[12];
  int i;
  unsigned res;
  unpck(&a[6 - 1], arg);
  i = 6;
  while (a[i - 1] == 0)
    i = i + 1;
  arg = spaces;
  unpck(&a[i - 6 - 1], arg);
  res = pck(&a[6 - 1]);
  cv.a = res;
  putConst(&curOff, F);
}
void mkCheck(register struct ident *typ, int inline)
{
  unsigned over;
  unsigned check;
  unsigned lo;
  unsigned span;
  if (typ->nm == O)
    {
      if (inline)
        {
          over = tnl();
          idxBase();
          putIarg(uj, over);
          align();
        }
      check = tnl();
      metka(check);
      basInsn(/*=A0*/ 'ЗЧ1');
      typ->nm = check;
      cv.i = typ->lo;
      putConst(&lo, F);
      cv.i = typ->hi - cv.i;
      putConst(&span, F);
      idxBase();
      putIarg(sub, lo);
      putInsn('15У1');
      idxBase();
      putIarg(rsub, span);
      putInsn('15У1');
      basInsn('СЧ1');
      putAlign('16ПБ');
      if ((inline))
        metka(over);
    }
}
void dumpNames(struct ident *obj)
{
  struct ident *p;
  if (obj->lstoff == O)
    {
      p = obj->bas;
      forceName(p->nm);
      obj->lstoff = curOff;
     loop:
      {
        p = p->nxtelt;
        if (p == 0)
          return;
        forceName(p->nm);
        goto loop;
      }
     loopX: ;
    }
}
void digraph(int x, int y)
{
  int c;
  c = ich;
  ich = getchar();
  if ((ich == x))
    {
      prev = y;
      ich = getchar();
    }
  else
    prev = c;
}
/* a scanner error; 1 for 2..4, where Pascal went on at getT's 6462 (the
   caller does) */
int L5462(int a41)
{
  prErr(/*=A1*/ 'SСАN', a41);
  if (a41 < 5)
    {
      switch (a41) {
      case 0:

        break;
      case 1:
        ival = 1;
        break;
      case 2:
      case 3:
      case 4:
        {
          while (ich != qu)
            ich = getchar();
          ich = getchar();
          return 1;
        }
        break;
      }
    }
  return 0;
}
/* An include file: openFile saves INPUT's state in АДСИС (its descriptor,
   zones, zone, byte mask, word pointer, current word, input@ in word 7 of
   the level-1 frame) and ich, finds the file in the archive's catalog and
   reads it as INPUT; closeFile puts all back and reads the zone again. */
int inCell(void)                        /* input@ */
{
  int rsl;
  asm("1СЧ7=,ПБВЫХ=,");
  return rsl;
}
void readZone(int nuz)                  /* zone nuz into page 34 */
{
  nuz = 00010340000000000 | nuz;
  asm("2Э0706=,");                      /* nuz is slot 6 */
}
void closeFile(void)
{
  int c;
  lineNum = savedNum;
  *(int *)075211 = stdin[0];
  *(int *)075212 = stdin[1];
  *(int *)074221 = stdin[2];
  *(int *)074220 = stdin[3];
  *(int *)075225 = stdin[4];
  *(int *)074217 = stdin[5];
  readZone((stdin[0] & 077777777) + stdin[2]);
  c = stdin[6];
  asm("1ЗЧ7=,");                        /* A is still c: input@ */
  ich = stdin[7];
}
void setFile(int a41, int a42)
{
  *(int *)075211 = 00010340000000000 | a41;
  *(int *)075212 = a42 - 1;
}
void openFile(void)
{
  int nuz;
  int *e;
  stdin[0] = *(int *)075211;
  stdin[1] = *(int *)075212;
  stdin[2] = *(int *)074221;
  stdin[3] = *(int *)074220;
  stdin[4] = *(int *)075225;
  stdin[5] = *(int *)074217;
  stdin[6] = inCell();
  stdin[7] = ich;
  savedNum = lineNum;
  lineNum = 1;
  readZone(0270037);                    /* НАБЛ's page: the archive at 57776 */
  nuz = *(int *)071776 & 0777777;
  readZone(nuz);                        /* its catalog: name, zone << 24 | length */
  for (e = (int *)070001; e < (int *)070401; e = e + 2)
    if (*e == fname) {
      setFile(((unsigned)e[1] >> 24) + nuz, e[1] & 077777777);
      asm("15ПВRI=,");                  /* reset(input) */
      ich = getchar();
      return;
    }
  fatal(4);
}
int escChar(void)                       /* 1: on at getT's 6462 (L5462) */
{
  int i;
  ich = getchar();
  if (ich > /*=A0*/ '3')
    return L5462(2);
  ival = ich;
  i = 1;
  while (i <= 2)
    {
      ich = getchar();
      if (ich > '7')
        return L5462(3);
      ival = ich + (ival * 8);
      i = i + 1;
    }
  ich = ival;                           /* input@ := */
  return 0;
}
void getId(void)
{
  unsigned t;
  int i;
  t = O;
  i = 1;
  while ((((ich >= 040 && ich <= 0114))) || ((ich < 10)))
    {
      if (i < 7)
        {
          i = i + 1;
          t = t << 8 | ich;
        }
      ich = getchar();
    }
  tok = t;
}
void skipSp(void)
{
  while (((ich == sp)) || ((ich > asg)))
    ich = getchar();
}
void skipComment(void)
{
  int c;
 L5704:
  c = ich;
  if (c == 0172)
    fatal(3);
  ich = getchar();
  if (((c == star)) && ((ich == cparen)))
    {
      ich = getchar();
      return;
    }
  else if (((c == oparen)) && ((ich == star)))
    {
      ich = getchar();
      skipComment();
    }
  else if (c == endl)
    {
      lineNum = lineNum + 1;
      nLex = 0;
    }
  goto L5704;
}
void intRange(int *res, int lim, int *bad)
{
  ich = getchar();
  (*res) = 0;
  (*bad) = T;
  if (ich <= '9')
    while (ich <= '9')
      {
        (*res) = (*res) * 10 + ich;
        ich = getchar();
        (*bad) = F;
      }
  if ((*res) > lim)
    (*bad) = T;
}
void plmin(int *v, int *bad)
{
  ich = getchar();
  if (((ich == minus)) || ((ich == plus)))
    {
      (*v) = ich == plus;
      ich = getchar();
      (*bad) = F;
    }
}
void doComment(void)
{
  int bad;
  /* P5776 */
  ich = getchar();
  if (ich == eq)
    {
      do {
        ich = getchar();
        bad = T;
        switch (ich) {
        case /*=A1*/ 'L':
          plmin(&modeL, &bad);
          break;
        case 'F':
          {
            plmin(&modeF, &bad);
            if (modeF)
              funcHelper = T;
          }
          break;
        case 'P':
          plmin(&modeP, &bad);
          break;
        case 'G':
          {
            plmin(&modeG, &bad);
            if (modeG)
              gotoHelper = T;
          }
          break;
        case 'T':
          plmin(&modeT, &bad);
          break;
        case 'V':
          {
            plmin(&modeV, &bad);
            if (modeV)
              varHelper = T;
          }
          break;
        case 'A':
          intRange(&modeA, 1, &bad);
          break;
        case 'S':
          {
            plmin(&modeS, &bad);
            if (modeS)
              varHelper = T;
          }
          break;
        case 'C':
          plmin(&modeC, &bad);
          break;
        case 'R':
          plmin(&modeR, &bad);
          break;
        case 'M':
          plmin(&modeM, &bad);
          break;
        case 'Ч':
          plmin(&modeCH, &bad);
          break;
        case 'X':
          plmin(&modeX, &bad);
          break;
        case 'B':
          intRange(&modeB, 4, &bad);
          break;
        case 'K':
          intRange(&modeK, 25, &bad);
          break;
        case 'Д':
          plmin(&modeDe, &bad);
          break;
        case 'Л':
          plmin(&modeeL, &bad);
          break;
        case 'I':
          plmin(&modeI, &bad);
          break;
        case 'E':
          plmin(&modeE, &bad);
          break;
        }
        if (bad)
          L5462(13);
      } while (!(ich != comma));
    }
  skipComment();                        /* getT goes on at 6161 */
}
void getT(void)
{
  int v31[13];
  int v3E;
  int l3v15z;
  struct ident *l3v16z;
  struct ident *l3v17z;
  int l3v18z;
  double l3v19z;
  double l3v20z;
  unsigned l3obj1z;
  int l3a21z[20];
  int l3v42z;
  int l3v43z;
  /* getT */
 L6161:
  skipSp();
  if (ich == '%')
    {
      while (((ich != endl)) && ((ich != 0172)))
        ich = getchar();
    }
  else
    if (ich == '$')
      {
        ich = getchar();
       a:
        if ((ich >= 040 && ich <= 0114))
          {
            getId();
            if (tok == end)
              {
                skipping = F;
              }
            else
              {
                l3obj1z = tok;
                skipSp();
                if (!(((ich >= 040 && ich <= 0114))))
                  goto aX;
                {
                  getId();
                  if ((l3obj1z == 'DЕF'))
                    {
                      skipping = F;
                      defSection = tok;
                    }
                  else if ((l3obj1z == 'ВЕG'))
                    {
                      skipping = tok != defSection;
                      ival = lineNum;
                    }
                  else if (((l3obj1z == 'INС')) && (!skipping))
                    {
                      if (inInclude)
                        fatal(2);
                      fname = withSp(tok);
                      openFile();
                      inInclude = T;
                    }
                  else
                    goto aX;
                }
              }
            goto L6161;
          }
       aX: ;
        fatal(6);
      }
    else
     block:
      {
        /* 6244 */
        if (ich == endl)
          {
            lineNum = lineNum + 1;
            nLex = 0;
            ich = getchar();
          }
        else
          {
            if (skipping)
              {
                if (ich == 0172)
                  fatal(1);
                else
                  {
                    if (ich == qu)
                      {
                        ich = getchar();
                        while (((ich != qu)) && ((ich != 0172)))
                          ich = getchar();
                        if (ich == qu)
                          ich = getchar();
                      }
                    else
                      if (ich == oparen)
                        {
                          ich = getchar();
                          if (ich == star)
                            skipComment();
                        }
                      else
                        {
                          ich = getchar();
                         q:
                          goto qX;
                         qX: ;
                        }
                  }
                goto blockX;
              }
            goto L6304;
            goto blockX;
          }
      }
     blockX: ;
  /* 6303 */
  goto L6161;
 L6304:
  nLex = nLex + 1;
  if ((ich >= 040 && ich <= 0114))
    {
      tokKind = tkIdent;
      getId();
      known = F;
      hash = mapai((tok & '000177'));
      switch (lookup) {
      case 0:
        {
          /* 6315 */
          curId = idTable[hash];
          while (curId != 0)
            {
              if (curId->lev == level)
                {
                  if (curId->nm != tok)
                    {
                      curId = curId->nxt;
                    }
                  else
                    {
                      known = T;
                      goto L6462;
                    }
                }
              else
                goto L6462;
            }
        }
        break;
      case 1:
       L6335:
        {
          /* 6335 */
          curId = idTable[hash];
          while (curId != 0)
            {
              if (curId->nm != tok)
                curId = curId->nxt;
              else
                goto L6462;
            }
        }
        break;
      case 2:
        {
          /* 6350 */
          if (nWith == 0)
            goto L6335;
          curId = idTabA[hash];
          curWith = -1;
          while (curId != 0)
            {
              if (curId->nm == tok)
                {
                  l3v16z = curId->nxtelt;
                  v3E = nWith;
                  while (v3E >= 1)
                    {
                      if (withs[v3E].ty == l3v16z)
                        {
                          tokKind = tkField;
                          if (v3E > curWith)
                            {
                              curWith = v3E;
                              l3v17z = curId;
                            }
                          v3E = 0;
                        }
                      v3E = v3E - 1;
                    }
                }
              curId = curId->nxt;
            }
          /* 6402 */
          if (curWith == -1)
            goto L6335;
          else
            curId = l3v17z;
        }
        break;
      case 3:
        {
          /* 6407 */
          curId = idTabA[hash];
          tokKind = tkField;
          while (curId != 0)
            {
              if (curId->nm != tok)
                {
                  curId = curId->nxt;
                }
              else
                if (curRec == curId->nxtelt)
                  goto L6462;
                else
                  curId = curId->nxt;
            }
        }
        break;
      }
      /* 6435 */
      goto L6462;
    }
  /* 6436 */
  if ((ich == '_'))
    {
      ich = getchar();
      tokKind = tkWord;
      if (!(((ich >= 040 && ich <= 0114))))
        {
          if (((ich == cparen)) || ((ich == oparen)))
            {
              tok = ich == oparen ? begin : end;
              ich = getchar();
            }
          else
            {
              tokKind = tk0;
              return;
            }
        }
      else
        getId();
     L6462:
      lookup = 1;
      prev = 254;
      return;
    }
  /* 6465 */
  if (ich <= '9')
    {
      tokKind = tkInt;
      v3E = 0;
      do {
        v3E = v3E + 1;
        if (v3E <= 17)
          l3a21z[v3E - 1] = ich;
        else
          {
            L5462(0);
            v3E = 1;
          }
        ich = getchar();
      } while (!(ich > '9'));
      ival = 0;
      if ((((ich == 'B')) || ((ich == 'C'))) || ((ich == 'T')))
        {
          l3v15z = 1;
          while (l3v15z <= v3E)
            {
              if (l3a21z[l3v15z - 1] > '7')
                L5462(5);
              l3v15z = l3v15z + 1;
            }
          /* 6521 */
          if (ich == 'T')
            {
              l3v15z = v3E;
              while (l3v15z >= 1)
                {
                  /* the digits from the top of the word: 4T is 04000000000000000 */
                  ival = (unsigned)ival >> 3 | (unsigned)l3a21z[l3v15z - 1] << 45;
                  l3v15z = l3v15z - 1;
                }
            }
          else
            {
              /* 6537 */
              l3v15z = 1;
              while (l3v15z <= v3E)
                {
                  ival = (unsigned)ival << 3 | l3a21z[l3v15z - 1];  /* all 48 bits */
                  l3v15z = l3v15z + 1;
                }
            }
          /* 6551 */
          octal = ich == 'B';
          ich = getchar();
        }
      else
        {
          /* 6557 */
          l3v15z = 1;
          while (l3v15z <= v3E)
            {
              if (ival <= max)
                {
                  ival = 10 * ival + (l3a21z[l3v15z - 1]);
                }
              else
                {
                  L5462(7);
                  ival = 0;
                }
              l3v15z = l3v15z + 1;
            }
          l3v43z = 0;
          if (ich == dot)
            {
              ich = getchar();
              if (ich == dot)
                {
                  ich = colon;                          /* input@ := */
                  goto L6462;
                }
              rval = ival;
              tokKind = tkReal;
              if (ich > '9')
                L5462((8));
              else
                {
                  do {
                    rval = 10.0 * rval + ich;
                    l3v43z = l3v43z - 1;
                    ich = getchar();
                  } while (!((ich > '9')));
                }
            }
          /* 6620 */
          if (ich == 'E')
            {
              if (l3v43z == 0)
                {
                  rval = ival;
                  tokKind = tkReal;
                }
              l3v18z = F;
              ich = getchar();
              switch (ich) {
              case '+':
                ich = getchar();
                break;
              case '-':
                {
                  l3v18z = T;
                  ich = getchar();
                }
                break;
              }
              l3v42z = 0;
              if (ich > '9')
                L5462(9);
              else
                {
                  do {
                    l3v42z = 10 * l3v42z + ich;
                    ich = getchar();
                  } while (!(ich > '9'));
                }
              /* 6655 */
              l3v43z = l3v18z ? (l3v43z - l3v42z) : (l3v43z + l3v42z);
            }
          /* 6662 */
          if (l3v43z != 0)
            {
              l3v20z = 1.0;
              l3v18z = l3v43z < 0;
              l3v43z = iabs(l3v43z);
              l3v19z = 10.0;
              if (l3v43z > 18)
                {
                  l3v43z = 1;
                  L5462(10);
                }
              do {
                if ((l3v43z & 1))
                  l3v20z = l3v20z * l3v19z;
                l3v43z = l3v43z / 2;
                if (l3v43z != 0)
                  l3v19z = l3v19z * l3v19z;
              } while (!(l3v43z == 0));
              rval = l3v18z ? rval / l3v20z : rval * l3v20z;
            }
        }
      goto L6462;
    }
  /* 6722 */
  if (ich == qu)
    {
      if (!allowLong)
        {
          tok = O;
          unpck(&v31[0], tok);
          v3E = 6;
         loop:
          {
            ich = getchar();
            if (ich == 0125) {
              if (escChar())
                goto L6462;
            }
            else
              {
                if (ich == qu)
                  {
                    ich = getchar();
                    if ((ich != qu))
                      goto loopX;
                  }
                if (modeA == 0)
                  ich = МАРГА(ich);
              }
            if (v3E == 12)
              {
                L5462(4);
                goto L6462;
              }
            v31[v3E] = ich;
            v3E = v3E + 1;
            goto loop;
          }
         loopX: ;
          /* 6755 */
          tok = pck(&v31[v3E - 6]);
          tokKind = v3E > 7 ? tkStr : tkChar;
          goto L6462;
        }
      else
        {
          /* 6767 */
          tokKind = tkStr;
          strLen = 0;
          known = F;
          l3v15z = 0;
          while (l3v15z <= 250)
            {
              l3obj1z = O;
              unpck(&v31[0], l3obj1z);
              v3E = 0;
              /* 7001 */
             oneword:
              while (v3E <= 5)
                {
                  ich = getchar();
                  if (((ich == endl)) && modeCH)
                    {
                      ich = getchar();
                      lineNum = lineNum + 1;
                    }
                  if ((ich == 0125)) {
                    if (escChar())
                      goto L6462;
                  }
                  else
                    {
                      if ((ich == qu))
                        {
                          ich = getchar();
                          if (ich != qu)
                            {
                              if (v3E != 0)
                                {
                                  known = T;
                                  goto owEnd;
                                }
                              goto L6462;
                            }
                        }
                      else
                        {
                          if (ich == endl)
                            lineNum = lineNum + 1;
                          if (modeA == 0)
                            ich = МАРГА(ich);
                        }
                    }
                  /* 7033 */
                  v31[v3E] = ich;
                  strLen = strLen + 1;
                  v3E = v3E + 1;
                }
             owEnd: ;
              /* 7040 */
              l3obj1z = pck(&v31[0]);
              cv.a = l3obj1z;
              putConst(&l3obj1z, T);
              if (allowLong)
                {
                  allowLong = F;
                  tok = l3obj1z;
                }
              if (known)
                goto L6462;
              l3v15z = l3v15z + 1;
            }
          L5462(1);
        }
    }
  /* 7060 */
  tokKind = tk0;
  if (ich == 253)
    {
      ich = getchar();
      prev = asg;
      return;
    }
  /* 7065 */
  if (((ich == dot || ich == oparen || ich == lt || ich == gt || ich == colon)))
    {
      switch (ich) {
      case ':':
        digraph(eq, asg);
        break;
      case '.':
        digraph(dot, colon);
        break;
      case '>':
        digraph(eq, 79);
        break;
      case '<':
        {
          digraph(eq, 78);
          if (((prev == lt)) && ((ich == gt)))
            {
              ich = getchar();
              prev = neq;
            }
        }
        break;
      case '(':
        {
          ich = getchar();
          if (ich == star) {
            doComment();
            goto L6161;
          }
          else
            prev = oparen;
        }
        break;
      }
    }
  else
    {
      /* 7130 */
      if (ich == 0172)
        {
          if (inInclude)
            {
              closeFile();
              inInclude = F;
              goto L6161;
            }
          else
            fatal(0);
        }
      else
        prev = ich;
      ich = getchar();
    }
}
int tokInSet(unsigned a31)
{
  int rsl;
  int v31;
  int v32;
  int v33;
  v31 = F;
  v33 = 0;
  while (v33 <= 4)
    {
      if (((a31 << v33 & 04000000000000000) != 0))
        switch (v33) {
        case 0:
          v32 = ((((tokKind == tk0)) && ((prev == semi)))) || (((((((((tok == then)) || ((tok == kelse))) || ((tok == until))) || ((tok == end))) || ((tok == kdo)))) && ((tokKind == tkWord))));
          break;
        case 1:
          v32 = (((((((((tok == begin)) || ((tok == functi))) || ((tok == proced))) || ((tok == type))) || ((tok == const))) || ((tok == label))) || ((tok == var)))) && ((tokKind == tkWord));
          break;
        case 2:
          v32 = (((((((((((((tok == begin)) || ((tok == go))) || ((tok == kif))) || ((tok == kgoto))) || ((tok == with))) || ((tok == kwhile))) || ((tok == repeat))) || ((tok == kfor))) || ((tok == select))) || ((tok == back))) || ((tok == branch)))) && ((tokKind == tkWord));
          break;
        case 3:
          v32 = ((tokKind == tk0)) && ((prev == comma));
          break;
        case 4:
          v32 = tokKind == tkIdent;
          break;
        case 5:
          v32 = ((tokKind == tk0)) && ((prev == semi));
          break;
        /* unreachable */
        }
      v31 = v31 || v32;
      rsl = v31;
      if (v31)
        return rsl;
      v33 = v33 + 1;
    }
  return rsl;
}
void skipTo(unsigned a31)
{
  while (!tokInSet(a31))
    getT();
}
int getConst(unsigned a31)
{
  int rsl;
  int v31;
  if (a31 == O)
    rsl = 0;
  else
    {
      v31 = mapai(a31);
      rsl = pool[v31 - 1];
    }
  return rsl;
}
void chain(struct typchain **v31, struct ident **v32, struct ident **v33, int *rsl)
{
  (*v31) = (struct typchain *)malloc(3);
  {
    (*v31)->nxt = tchain;
    (*v31)->t1 = (*v32);
    (*v31)->t2 = (*v33);
  }
  tchain = (*v31);
  (*rsl) = typeCheck((*v32), (*v33));
}
int typeCheck(register struct ident *t1, register struct ident *t2)
{
  int rsl;
  struct typchain *v31;
  struct ident *v32;
  struct ident *v33;
  /* typeCheck */
 align:
  if (((!modeC)) || ((t1 == t2)))
    {
     L7355:
      rsl = T;
      return rsl;
    }
  else
    if (t1->k == t2->k)
      switch (t1->k) {
      case kSc:
        {
          if (((((t1 == alfaType)) && ((t2 == charType)))) || ((((t1 == charType)) && ((t2 == alfaType)))))
            goto L7355;
        }
        break;
      case kRng:
        if ((((t1->lo == t2->lo)) && ((t1->hi == t2->hi))) && (typeCheck(t1->bas, t2->bas)))
          goto L7355;
        break;
      case kPtr:
        {
          if (((t1 == ptrType)) || ((t2 == ptrType)))
            goto L7355;
          else
            {
              v32 = t1->bas;
              v33 = t2->bas;
              if (tchain != 0)
                {
                  v31 = tchain;
                  while (v31 != 0)
                    {
                      if ((((v31->t1 == v32)) && ((v31->t2 == v33))) || (((v31->t2 == v32)) && ((v31->t1 == v33))))
                        goto L7355;
                      else
                        v31 = v31->nxt;
                    }
                  chain(&v31, &v32, &v33, &rsl);
                }
              else
                {
                  t1 = mark();
                  chain(&v31, &v32, &v33, &rsl);
                  tchain = 0;
                  release(t1);
                }
              return rsl;
            }
        }
        break;
      case kSet:
        goto L7355;
        break;
      case kArr:
        if ((typeCheck(t1->bas, t2->bas)) && (typeCheck(t1->rng, t2->rng)))
          goto L7355;
        break;
      case kAlias:
        sysErr(2);
        break;
      case kFile:
        if ((typeCheck(t1->bas, t2->bas)) && ((t1->pck == t2->pck)))
          goto L7355;
        break;
      case kRec:

        break;
      }
 alignX: ;
  rsl = F;
  return rsl;
}
void litConst(struct ident **ret, unsigned *off, int signed)
{
  struct ident *p;
  int c;
  p = (*ret);
  switch (tokKind) {
  case tkWord:
    {
      if (tok != 'NIL')
        goto L7666;
     L7531:
      (*ret) = ptrType;
      (*off) = nilOff;
    }
    break;
  case tkIdent:
    {
      if (curId == 0)
        goto L7666;
      if (((curId->cl != cConst)) || ((curId->bas != 0)))
        goto L7666;
      if (curId->vty->k != kSc)
        {
          if (curId->vty == ptrType)
            goto L7531;
          else
            goto L7666;
        }
      /* 7554 */
      (*ret) = curId->vty;
      (*off) = curId->off;
      cv.i = getConst((*off));
    }
    break;
  case tkField:
    goto L7666;
    break;
  case tkStr:
    {
      (*ret) = alfaType;
     L7567:
      cv.a = tok;
     L7570:
      putConst(off, F);
    }
    break;
  case tkInt:
    {
      (*ret) = intType;
      cv.i = ival;
      goto L7570;
    }
    break;
  case tkReal:
    {
      (*ret) = realType;
     L7601:
      cv.r = rval;
      goto L7570;
    }
    break;
  case tkChar:
    {
      (*ret) = charType;
      goto L7567;
    }
    break;
  case tk0:
    {
      if (!signed)
        goto L7666;
      if (((prev == '+')) || ((prev == '-')))
        c = prev;
      else
        goto L7666;
      getT();
      litConst(ret, off, F);
      if ((*ret) == 0)
        goto L7666;
      if (c == '-')
        {
          if ((*ret) == intType)
            {
              cv.i = -ival;
              goto L7570;
            }
          else
            {
              if ((*ret) == realType)
                {
                  rval = -rval;
                  goto L7601;
                }
              else
                goto L7666;
            }
        }
    }
    break;
  }
  if (((p == 0)) || (typeCheck(p, (*ret))))
    return;
 L7666:
  (*ret) = 0;
 q:

 qX: ;
}
void typeErr(int a41)
{
  error('ТИП', a41);
}
int bitWidth(register struct ident *a41)
{
  int rsl;
  int i;
  if (a41->sz != 1)
   L7703:
    {
      rsl = 0;
    }
  else
    if (a41->k == kRng)
      {
        i = a41->lo;
        if (i < 0)
          goto L7703;
        i = a41->hi;
        if (i >= 48)
          goto L7703;
        /* i := ВН(i): the highest one bit, 1 for bit 48 .. 48 for bit 1, 0 for 0 */
        if (i != 0) {
          int b;
          b = 0;
          while (i != 0) {
            b++;
            i = i >> 1;
          }
          i = 49 - b;
        }
        rsl = 49 - i;
      }
    else
      if (a41->k == kPtr)
        rsl = 15;
      else
        if (a41->k == kSc)
          {
            if (a41 == boolType)
              rsl = 1;
            else
              if (a41 == charType)
                rsl = 8;
              else
                goto L7703;
          }
        else
          goto L7703;
  return rsl;
}
void flistErr(int e)
{
  error('FLISТ', e);
}
void doFields(int *sz, struct ident *rec, struct ident *head)
{
  struct ident *v41;
  struct ident *v42;
  struct ident *v43;
  struct ident *v44;
  struct ident *v45;
  struct ident *l4v6z;
  struct ident *l4id7z;
  struct ident *l4v8z;
  int cursz;
  int l4v10z;
  unsigned l4v11z;
  unsigned l4v12z;
  int l4v13z;
  int l4v14z;
  /* doFields */
  l4v13z = T;
  v41 = 0;
  do {
    l4v8z = 0;
    lookup = 3;
    getT();
    if (tokKind == tkField)
      goto L7776;
    else
      goto L10065;
    do {
      lookup = 3;
      getT();
      if (tokKind != tkField)
        flistErr(0);
      /* no id */
     L7776:
      if (curId != 0)
        flistErr(1);
      /* id already defined in this record */
      v42 = (struct ident *)malloc(9);
      {
        register struct ident *rp = v42;
        rp->nm = tok;
        rp->lev = level;
        rp->nxt = idTabA[hash];
        rp->bas = head;
        rp->cl = cField;
        rp->sz = 0;
        rp->lo = rec;
      }
      idTabA[hash] = v42;
      if (l4v13z)
        {
          if (head == 0)
            rec->bas = v42;
          else
            head->nxt = v42;
          l4v13z = F;
        }
      if (l4v8z == 0)
        l4v8z = v42;
      else
        v41->vty = v42;
      v41 = v42;
      getT();
    } while (!(prev != comma));
    if (prev != colon)
      flistErr(2);
    /* need colon after a list of fields */
    parseType(1, O, &v43, 0);
    cursz = v43->sz;
    curRec = rec;
    while (l4v8z != 0)
      {
        l4v8z->fld6 = v43;
        l4v8z->hi = (*sz);
        (*sz) = (*sz) + cursz;
        l4v8z = l4v8z->vty;
      }
  } while (!(prev != semi));
  return;
 L10065:
  if (((tokKind != tkWord)) || ((tok != kcase)))
    flistErr(3);
  /* no case */
  lookup = 3;
  getT();
  if (tokKind != tkField)
    flistErr(4);
  /* after case should be a field or a type */
  l4v12z = tok;
  l4v10z = hash;
  l4id7z = curId;
  v42 = (struct ident *)malloc(9);
  {
    register struct ident *rp = v42;
    rp->nm = tok;
    rp->lev = level;
    rp->bas = head;
    rp->cl = cCase;
    rp->sz = 0;
    rp->lo = rec;
    rp->hi = (*sz);
  }
  if (l4v13z)
    {
      l4v13z = F;
      if (head == 0)
        rec->bas = v42;
      else
        head->nxt = v42;
    }
  else
    v42->vty = v42;
  getT();
  if (prev == colon)
    {
      if (l4id7z != 0)
        flistErr(11);
      /* selector id already used */
      v42->nxt = idTabA[l4v10z];
      idTabA[l4v10z] = v42;
      parseType(2, O, &v43, 0);
      l4v10z = 1;
    }
  else
    {
      l4id7z = idTable[l4v10z];
      l4v10z = 0;
      while (l4id7z != 0)
        {
          if (l4id7z->nm != l4v12z)
            l4id7z = l4id7z->nxt;
          else
            {
              if (l4id7z->cl != cType)
                flistErr(12);
              else
                {
                  if (l4id7z->k == kAlias)
                    l4id7z = l4id7z->bas;
                  if (l4id7z->k != kSc)
                    flistErr(13);
                }
              v43 = l4id7z;
              l4id7z = 0;
              l4v12z = O;
            }
        }
      /* 10202 */
      if (l4v12z != O)
        {
          flistErr(14);
          v43 = ptrType;
        }
    }
  /* 10206 */
  v42->fld6 = v43;
  (*sz) = (*sz) + l4v10z;
  if (((tokKind != tkWord)) || ((tok != of)))
    flistErr(6);
  /* need "of" */
  v41 = 0;
  l4v10z = (*sz);
  do {
    l4v6z = 0;
    cursz = l4v10z;
    getT();
    do {
      v44 = v43;
      litConst(&v44, &l4v11z, F);
      if (v44 == 0)
        flistErr(-1);
      /* bad or missing selector value */
      v45 = (struct ident *)malloc(7);
      {
        register struct ident *rp = v45;
        rp->nm = 0;
        rp->lev = l4v11z;
        rp->nxt = 0;
        rp->cl = c6;
        rp->sz = 0;
      }
      v45->bas = l4v6z == 0 ? v42 : l4v6z;
      l4v6z = v45;
      v44 = v41;
     loop:
      while (v44 != 0)
        {
          l4v12z = v44->lev;
          if (l4v11z > l4v12z)
            {
              v45->vty = v44;
              goto loopX;
            }
          else
            {
              if (l4v11z < l4v12z)
                {
                  l4id7z = v44;
                  v44 = v44->vty;
                }
              else
                flistErr(8);
            }
        }
     loopX: ;
      /* 10276 */
      if (v41 == v44)
        v41 = v45;
      else
        l4id7z->vty = v45;
      getT();
      if (((prev != comma)) && ((prev != colon)))
        flistErr(7);
      /* need comma or colon */
      l4v14z = prev == colon;
      getT();
    } while (!(l4v14z));
    if (prev != oparen)
      flistErr(10);
    /* need open paren */
    doFields(&cursz, rec, l4v6z);
    if (prev != cparen)
      flistErr(9);
    /* need close paren */
    if (cursz > (*sz))
      (*sz) = cursz;
    while (l4v6z != v42)
      {
        l4v6z->cs6 = cursz;
        l4v6z = l4v6z->bas;
      }
    getT();
  } while (!(prev != semi));
  v42->vty = v41;
}
void parseType(int restrict, unsigned tname, register struct ident **ret, int bckt)
{
  struct ident *baseType;
  struct ident *curType;
  struct ident *v33;
  int isPacked;
  unsigned v35;
  struct word v36;
  int cnt;
  int sz;
  /* parseType */
  getT();
  isPacked = F;
  switch (tokKind) {
  case tk0:
    {
      /* 10360 */
      if (prev == oparen)
        {
          baseType = 0;
          curType = (struct ident *)malloc(9);
          {
            register struct ident *rp = curType;
            rp->nm = tname;
            rp->cl = cType;
            rp->sz = 1;
            rp->k = kSc;
          }
          if (tname != O)
            {
              {
                curType->lev = level;
                curType->nxt = idTable[bckt];
              }
              idTable[bckt] = curType;
            }
          /* 10402 */
          cnt = 0;
          (*ret) = curType;
          do {
            lookup = 0;
            getT();
            if (tokKind != tkIdent)
              typeErr(1);
            if (known)
              typeErr(2);
            v33 = (struct ident *)malloc(8);
            cv.i = cnt;
            putConst(&v35, F);
            {
              register struct ident *rp = v33;
              rp->nm = tok;
              rp->lev = level;
              rp->nxt = idTable[hash];
              rp->bas = 0;
              rp->cl = cConst;
              rp->sz = curType;
              rp->k = v35;
            }
            idTable[hash] = v33;
            cnt = cnt + 1;
            if (baseType == 0)
              curType->bas = v33;
            else
              baseType->nxtelt = v33;
            baseType = v33;
            getT();
          } while (!(prev != comma));
          if (prev != cparen)
            typeErr(4);
          v33->nxtelt = 0;
          curType->max = cnt;
          curType->lstoff = O;
        }
      else
        {
          /* 10460 */
          if (prev == arrow)
            {
              parseType(1, O, &baseType, 0);
              (*ret) = (struct ident *)malloc(7);
              {
                (*ret)->nm = tname;
                (*ret)->lev = level;
                (*ret)->bas = baseType;
                (*ret)->cl = cType;
                (*ret)->sz = 1;
                (*ret)->k = kPtr;
              }
              goto L11126;
            }
          goto L10527;
        }
     L10503:
      getT();
      return;
     L10505:
      getT();
     L10507:
      (*ret) = curType;
      if (tname == O)
        {
          return;
          goto L10527;
        }
      v33 = (struct ident *)malloc(7);
      {
        register struct ident *rp = v33;
        rp->nm = tname;
        rp->lev = level;
        rp->nxt = idTable[bckt];
        rp->bas = curType;
        rp->cl = cType;
        rp->k = kAlias;
      }
      idTable[bckt] = v33;
      return;
     L10527:
      baseType = 0;
      litConst(&baseType, &v35, T);
      if (baseType == 0)
        typeErr(13);
      /* not a constant */
      cnt = cv.i;
      getT();
      if (prev != colon)
        typeErr(14);
      /* no : or .. */
      getT();
      litConst(&baseType, &v36.a, T);
      if (baseType == 0)
        typeErr(15);
      /* not a constant or of a wrong type */
      sz = cv.i;
      if (((((baseType != intType)) && ((baseType != charType))) && ((baseType->bas == 0))) || ((baseType->k != kSc)))
        typeErr(16);
      /* bad constant for a range type */
      curType = (struct ident *)malloc(9);
      {
        register struct ident *rp = curType;
        rp->nm = 0;
        rp->lev = level;
        rp->nxt = 0;
        rp->bas = baseType;
        rp->cl = cType;
        rp->sz = 1;
        rp->k = kRng;
        rp->lo = cnt;
        rp->hi = sz;
      }
      if (modeT)
        mkCheck(curType, F);
      goto L10505;
    }
    break;
  case tkIdent:
    {
      /* 10613 */
      if (curId == 0)
        {
          if (allowUndef && ((tname == O)))
            {
              (*ret) = (struct ident *)malloc(7);
              undefCnt = undefCnt + 1;
              {
                (*ret)->nm = tok;
                (*ret)->lev = level;
                (*ret)->nxt = idTable[hash];
                (*ret)->bas = 0;
                (*ret)->cl = cType;
                (*ret)->sz = 1;
                (*ret)->k = kPtr;
              }
              /* forward decl */
              idTable[hash] = (*ret);
              goto L10503;
            }
          else
            typeErr(19);
        }
      if (curId->cl != cType)
        goto L10527;
      if (curId->k == kAlias)
        curId = curId->bas;
      if (((restrict == 1)) && ((curId->k == kFile)))
        typeErr(20);
      if ((((restrict == 2)) && ((curId->k != kSc))) && ((curId->k != kRng)))
        typeErr(21);
      curType = curId;
      goto L10505;
    }
    break;
  case tkWord:
    {
      /* 10666 */
      if (restrict == 2)
        typeErr(22);
      if (tok == packed)
        {
          isPacked = T;
          getT();
          if (tokKind != tkWord)
            typeErr(40);
        }
      if (tok == record)
        {
          baseType = (struct ident *)malloc(7);
          cnt = 0;
          {
            baseType->nm = tname;
            baseType->cl = cType;
            baseType->k = kRec;
          }
          {
            baseType->lev = level;
            baseType->nxt = idTable[bckt];
          }
          idTable[bckt] = baseType;
          curRec = baseType;
          doFields(&cnt, baseType, 0);
          if (((tokKind != tkWord)) || ((tok != end)))
            typeErr(23);
          baseType->sz = cnt;
          (*ret) = baseType;
          goto L10503;
        }
      if (tok == array)
        {
          getT();
          if (prev != obrack)
            typeErr(24);
          curType = 0;
          do {
            parseType(2, O, &baseType, 0);
            v33 = (struct ident *)malloc(9);
            {
              register struct ident *rp = v33;
              rp->nm = tname;
              rp->nxt = curType;
              rp->cl = cType;
              rp->k = kArr;
              rp->lo = baseType;
            }
            if (curType == 0)
              {
                (*ret) = v33;
                if (tname != O)
                  {
                    {
                      v33->lev = level;
                      v33->nxt = idTable[bckt];
                    }
                    idTable[bckt] = v33;
                  }
              }
            else
              curType->bas = v33;
            curType = v33;
          } while (!(prev != comma));
          if (prev != cbrack)
            typeErr(25);
          getT();
          if (((tokKind != tkWord)) || ((tok != of)))
            typeErr(26);
          parseType(1, O, &baseType, 0);
          v33->bas = baseType;
          cnt = baseType->sz;
          goto L11022;
          do {
            curType = curType->nxt;
           L11022:
            v33 = curType->rng;
            if (v33->k == kRng)
              sz = v33->hi - v33->lo + 1;
            else
              typeErr(28);
            if (cnt == 1)
              curType->eszoff = O;
            else
              {
                v36.i = cnt;
                orExp64(&v36.i, &cv.i);
                putConst(&v36.a, F);
                curType->eszoff = v36.a;
              }
            cnt = cnt * sz;
            curType->sz = cnt;
          } while (!(curType == (*ret)));
          return;
        }
      /* 11060 */
      if (tok == file)
        {
          getT();
          if (((tokKind != tkWord)) || ((tok != of)))
            typeErr(29);
          parseType(1, O, &baseType, 0);
          sz = 22;
          cnt = isPacked ? bitWidth(baseType) : 0;
          if (((cnt != 0)) && ((cnt <= 24)))
            sz = (int)(48 / cnt) + sz;
          else
            cnt = 0;
          (*ret) = (struct ident *)malloc(8);
          {
            (*ret)->nm = 0;
            (*ret)->bas = baseType;
            (*ret)->cl = cType;
            (*ret)->sz = sz;
            (*ret)->k = kFile;
            (*ret)->lo = cnt;
          }
         L11126:
          if (tname != O)
            {
              {
                (*ret)->nm = tname;
                (*ret)->lev = level;
                (*ret)->nxt = idTable[bckt];
              }
              idTable[bckt] = (*ret);
            }
          return;
        }
      /* 11140 */
      if (tok == set)
        {
          getT();
          if (tok != of)
            typeErr(-1);
          parseType(2, O, &baseType, 0);
          if ((((((baseType->k != kRng)) || ((baseType->lo < 0))) || ((baseType->hi > 47)))) && (((((((baseType->lev != O)) || (!(typeCheck(baseType, boolType))))) && ((((baseType->lev == O)) || ((baseType->lo > 47))))) || ((baseType->k != kSc)))))
            prErr('ТИП', 0);
          curType = setType;
          goto L10507;
        }
      typeErr(33);
    }
    break;
  case tkInt:
  case tkStr:
  case tkReal:
  case tkChar:
    goto L10527;
    break;
  case tkField:
    sysErr(3);
    break;
  }
  sysErr(4);
}
void forPar(struct ident **ret, unsigned *a32)
{
  struct ident *v31;
  struct ident *v32;
  struct ident *v33;
  int v34;
  int v35;
  int v36;
  int v37;
  (*ret)->alist = 0;
  do {
    v33 = 0;
    lookup = 0;
    v35 = val;
    getT();
    if (tokKind == tkIdent)
      goto L11266;
    if (tokKind != tkWord)
      prErr(fp, 0);
    if (tok == var)
      v35 = ref;
    else
      if (tok == functi)
        v35 = fun;
      else
        if (tok != proced)
          prErr(fp, 1);
        else
          v35 = proc;
    do {
      lookup = 0;
      getT();
     L11266:
      (*ret)->args = (*ret)->args + 1;
      if (((tokKind != tkIdent)) || known)
        prErr(fp, 2);
      switch (v35) {
      case val:
        {
          v31 = (struct ident *)malloc(8);
          v31->cl = cConst;
        }
        break;
      case ref:
        {
          v31 = (struct ident *)malloc(8);
          v31->cl = cVar;
        }
        break;
      case fun:
      case proc:
        {
          v31 = (struct ident *)malloc(13);
          v31->cl = cFun;
        }
        break;
      }
      {
        v31->nm = tok;
        v31->lev = level;
        v31->nxt = idTable[hash];
      }
      idTable[hash] = v31;
      if ((*ret)->alist == 0)
        (*ret)->alist = v31;
      else
        v32->bas = v31;
      v32 = v31;
      if (v33 == 0)
        v33 = v31;
      getT();
    } while (!(prev != comma));
    v34 = 1;
    if (v35 == proc)
      v31 = 0;
    else
      {
        if (prev != colon)
          prErr(fp, 3);
        parseType(0, O, &v31, 0);
        v37 = v31->k;
        if (v35 == val)
          v34 = v31->sz;
        if (((((v35 == val)) && ((v34 != 1)))) || ((((v35 == fun)) && ((v37 > kSet)))))
          prErr(fp, 4);
      }
    /* 11404 */
    do {
      if (v35 < fun)
        {
          v33->vty = v31;
          v33->off = (*a32);
          v33->trace = modeV && ((v37 < kArr)) ? T : F;
        }
      else
        {
          v33->vty = v31;
          v33->lbl = (*a32);
        }
      alfAdd(a32, v34);
      v36 = v32 == v33;
      v33 = v33->bas;
    } while (!(v36));
  } while (!(prev != semi));
  if (prev != cparen)
    prErr(fp, 5);
  getT();
  v32->bas = (*ret);
}
void replace(struct inst *list, unsigned src, unsigned dst)
{
  struct inst *p;
  p = list;
  while (p != 0)
    {
      if (p->a == src)
        p->a = dst;
      p = p->nxt;
    }
}
void mkInst(struct inst **i)
{
  (*i) = (struct inst *)malloc(5);
  if ((*i) == 0)
    sysErr(0);
}
void addInst(struct expr *ret, struct inst **cur)
{
  mkInst(cur);
  {
    (*cur)->nxt = (*ret).in;
    (*cur)->au = reqAU;
  }
  (*ret).in = (*cur);
}
void form1(int n, register struct expr *ret)
{
  struct inst *v31;
  struct inst *cur;
  unsigned v33;
  /* form1 */
 a:
  addInst(ret, &cur);
 aX: ;
  switch (n) {
  case 0:
    {
      cur->a = zero;
     L11523:
      cur->op = XTA;
     L11525:
      cur->m = basReg;
    }
    break;
  case 1:
    {
      cur->a = one;
      goto L11523;
    }
    break;
  case 2:
    {
      cur->a = one;
      cur->au = auINT;
      cur->op = aex;
      goto L11525;
    }
    break;
  /* ineff */
  case 3:
    {
      {
        cur->m = (*ret).reg;
        cur->op = XTA;
        cur->a = (*ret).off;
      }
      (*ret).ek = ek3;
      if ((((((*ret).reg == O)) && (((*ret).off != O))) && ((cur->nxt->op != utc))) && ((cur->nxt->op != wtc)))
        cur->m = basReg;
    }
    break;
  case 4:
    {
      cur->a = /*=A0*/ 'ТR';
      cur->au = auSETINT;
      goto L11703;
    }
    break;
  case 5:
    {
      {
        register struct inst *rp = cur;
        rp->au = 1;
        rp->m = basReg;
        rp->op = mul;
        rp->a = curOff;
      }
      form1(fIMUL, ret);
    }
    break;
  case 6:
    {
      register struct inst *rp = cur;
      rp->au = 1;
      rp->m = 0;
      rp->op = avx;
      rp->a = 'ЧМ1';
    }
    break;
  case 7:
    {
      cur->m = (*ret).reg;
      cur->op = sub;
      cur->a = (*ret).off;
    }
    break;
  case 8:
    {
      cur->m = 0;
      cur->op = XTA;
      cur->a = 0;
    }
    break;
  case 9:
  case 14:
    sysErr(5);
    break;
  case 10:
    {
      cur->m = '17';
      cur->op = XTA;
      cur->a = (*ret).off;
    }
    break;
  case 11:
   L11631:
    {
      {
        cur->m = '15';
        cur->op = vtm;
        cur->a = 0;
      }
      addInst(ret, &cur);
      {
        cur->m = 0;
        cur->op = ita;
        cur->a = '15';
      }
    }
    break;
  case 12:
    {
      {
        cur->m = (*ret).reg;
        cur->op = utc;
        cur->a = (*ret).off;
      }
      addInst(ret, &cur);
      {
        cur->m = '15';
        cur->op = vtm;
        cur->a = 0;
      }
    }
    break;
  case 13:
    {
      cur->m = '11';
      cur->op = vtm;
      cur->a = 0;
    }
    break;
  case 15:
    {
      register struct inst *rp = cur;
      rp->au = 2;
      rp->m = 0;
      rp->op = 'РА';
      rp->a = '23';
    }
    break;
  case 16:
    {
      cur->op = aox;
      cur->a = 'Z64';
      cur->m = O;
    }
    break;
  /* inefficient */
  case 17:
    if (modeM)
      {
        {
          cur->au = 1;
          cur->a = 'ЦУ';
        }
       L11703:
        {
          cur->m = '16';
          cur->op = vjm;
        }
      }
    else
      {
        cur->m = 0;
        cur->op = yta;
        cur->a = '30';
      }
    break;
  case 18:
    {
      {
        cur->au = 4;
        cur->a = 'R';
      }
      goto L11703;
    }
    break;
  case 19:
    {
      cur->m = '17';
      cur->op = atx;
      cur->a = 0;
    }
    break;
  case 20:
    {
      cur->m = basReg;
      cur->op = aax;
      cur->a = one;
    }
    break;
  case 21:
    {
      v33 = add;
     L11735:
      {
        register struct inst *rp = cur;
        rp->au = 1;
        rp->m = 0;
        rp->op = v33;
        rp->a = one;
      }
    }
    break;
  case 22:
    {
      v33 = sub;
      goto L11735;
    }
    break;
  case 23:
    {
      if ((((*ret).reg != O)) || (((*ret).off != O)))
        {
          {
            cur->m = (*ret).reg;
            cur->op = utc;
            cur->a = (*ret).off;
          }
          addInst(ret, &cur);
        }
      else
        if ((((*ret).in->nxt != 0)) && (((*ret).in->nxt->op == wtc)))
          {
            v31 = (*ret).in;
            (*ret).in = v31->nxt;
            (*ret).in->op = XTA;
            (*ret).ek = ek3;
            v31 = (*ret).in;
            if (((v31->m == '17')) && ((v31->a == O)))
              {
                v31 = v31->nxt;
                if ((((v31->m == '17')) && ((v31->a == O))) && ((v31->op == atx)))
                  (*ret).in = v31->nxt;
              }
            return;
          }
      goto L11631;
    }
    break;
  case 24:
    {
      {
        register struct inst *rp = cur;
        rp->au = 2;
        rp->m = (*ret).ty->lev;
        rp->op = utc;
        rp->a = (*ret).ty->hi;
      }
      addInst(ret, &cur);
      {
        cur->m = '12';
        cur->op = vtm;
        cur->a = 0;
      }
      addInst(ret, &cur);
      {
        cur->m = '16';
        cur->op = vjm;
        cur->a = 'ВП7';
      }
    }
    break;
  case 25:
    {
      cur->m = level;
      cur->op = wtc;
      cur->a = pg.s.v2B;
    }
    break;
  case 26:
    {
      cur->m = 0;
      cur->op = 0;
      cur->a = 0;
    }
    break;
  case 27:
    {
      cur->op = xts;
      putConst(&cur->a, F);
      cur->m = basReg;
    }
    break;
  case 28:
    {
      cur->m = basReg;
      cur->op = aax;
      cur->a = curOff;
    }
    break;
  }
}
void addIЖ1(struct expr *ret, struct inst **cur)
{
  mkInst(cur);
  {
    (*cur)->nxt = (*ret).in;
    (*cur)->au = 0;
  }
  (*ret).in = (*cur);
}
void form2(int f, struct expr *ret, unsigned arg)
{
  struct inst *cur;
  unsigned v32;
  int curlev;
  int tolev;
  /* form2 */
  if ((f > 23))
    sysErr(4);
  if ((f != fFIXRT))
    addIЖ1(ret, &cur);
  switch (f) {
  case fLAB:
    {
      cur->m = label;
      cur->a = arg;
    }
    break;
  case fGOTO:
    {
      cur->op = uj;
     L12164:
      cur->m = basReg;
     L12166:
      cur->a = arg;
    }
    break;
  case fU1A:
    {
      cur->op = 'У1';
      goto L12164;
    }
    break;
  case fUZA:
    {
      cur->op = 'У0';
      goto L12164;
    }
    break;
  case fCMD:
    {
      register struct inst *rp = cur;
      rp->au = reqAU;
      rp->m = (*ret).reg;
      rp->op = arg;
      rp->a = (*ret).off;
    }
    break;
  case fVTM15:
   L12205:
    {
      cur->m = '15';
      cur->op = vtm;
      goto L12166;
    }
    break;
  case fBCALL:
   L12211:
    {
      if (modeX)
        {
          cur->m = bp;
          cur->op = utc;
          cur->a = O;
          addIЖ1(ret, &cur);
        }
      /* ineff */
      if (f == 8)
        goto L12205;
      else
        goto L12240;
    }
    break;
  case 6:
  case 13:
  case 18:
  case 21:
    sysErr(f);
    break;
  case fBVTM15:
    goto L12211;
    break;
  case fSTKOP:
    {
      cur->m = '17';
      cur->op = arg;
      cur->a = 0;
    }
    break;
  case fPUSH:
    {
      cur->m = '17';
      cur->op = atx;
      goto L12166;
    }
    break;
  case fCALL:
   L12240:
    {
      cur->m = '16';
     L12242:
      cur->op = vjm;
      goto L12166;
    }
    break;
  case fFIXRT:
    if (level == arg)
      return;
    else
      {
        curlev = mapai(level);
        tolev = mapai(arg);
        addIЖ1(ret, &cur);
        if (tolev + 1 == curlev)
          {
            cur->m = '13';
            cur->op = 'ПИ';
            cur->a = level;
          }
        else
          {
            arg = rets[curlev - 3][tolev - 1];
            if (arg == O)
              {
                arg = tnl();
                rets[curlev - 3][tolev - 1] = arg;
              }
            goto L12211;
          }
      }
    break;
  case fST11:
    {
      cur->m = '11';
      cur->op = atx;
      goto L12166;
    }
    break;
  case fVJM14:
    {
      cur->m = '14';
      goto L12242;
    }
    break;
  case fSETREG:
    {
      /* immediate */
      {
        cur->m = (*ret).reg;
        cur->op = utc;
        cur->a = (*ret).off;
      }
      addIЖ1(ret, &cur);
      {
        cur->m = arg;
        cur->op = vtm;
        cur->a = 0;
      }
      dump((*ret).in);
    }
    break;
  case fEQ:
    {
      cur->op = aex;
      cur->m = O;
      goto L12166;
    }
    break;
  case fMATH:
    {
      cur->m = 0;
      cur->op = 'Э050';
      cur->a = arg;
    }
    break;
  case fMVSTK:
    {
      cur->m = '17';
      cur->op = utm;
      cur->a = arg;
    }
    break;
  case fOVFL:
    {
      {
        register struct inst *rp = cur;
        rp->au = 1;
        rp->m = '15';
        rp->op = vtm;
        rp->a = 'ОV';
      }
      addIЖ1(ret, &cur);
      v32 = mapia(lineNum);
      {
        cur->m = '14';
        cur->op = vtm;
        cur->a = v32;
      }
     L12355:
      addIЖ1(ret, &cur);
      goto L12211;
    }
    break;
  case fCALL1:
    {
      {
        cur->m = (*ret).reg;
        cur->op = XTA;
        cur->a = (*ret).off;
      }
      (*ret).ek = ek3;
      goto L12355;
    }
    break;
  }
}
void P12422(unsigned a31, unsigned a32, int a33, struct expr *ret)
{
  struct inst *v31;
  unsigned v32;
  mkInst(&v31);
  v32 = mapia(a33);
  {
    register struct inst *rp = v31;
    rp->nxt = (*ret).in;
    rp->au = 0;
    rp->m = a31;
    rp->op = a32;
    rp->a = v32;
  }
  (*ret).in = v31;
}
void L12445(register struct expr *ret)
{
  int v31;
  v31 = 23;
  if (ret->ty->k == kFile)
    {
      if (ret->inv == 1)
        v31 = 3;
      else
        if (ret->reg == O)
          {
            if (ret->off == '7')
              v31 = 0;
            else
              if (ret->off == bp)
                {
                  v31 = 3;
                  ret->reg = O;
                  ret->off = 'Z64';
                }
          }
    }
  form1(v31, ret);
}
void store(struct expr *ret)
{
  if ((*ret).ek == ek2)
    {
      putInsn('17ЗЧ');
      form2(fSETREG, ret, '15');
      putInsn('17СЧ');
      putInsn('15ЗЧ');
      return;
    }
  form2(fCMD, ret, atx);
  dump((*ret).in);
}
void load(register struct expr *ret)
{
  unsigned v31;
  unsigned v32;
  int v33;
  if (ret->ty == boolType)
    switch (ret->ek) {
    case ekCONST:
      if (ret->inv == 0)
        form1(0, ret);
      else
        form1(1, ret);
      break;
    case ek1:
      {
        form1(fLD, ret);
        if (ret->inv != 0)
          form1(2, ret);
      }
      break;
    case ek2:
      if (ret->off != label)
        {
          v31 = tnl();
          form2(fUZA - ret->inv, ret, v31);
         L12556:
          v33 = 1;
         L12557:
          v32 = tnl();
          form1(v33, ret);
          form2(fGOTO, ret, v32);
          form2(fLAB, ret, v31);
          form1(1 - v33, ret);
          form2(fLAB, ret, v32);
        }
      else
        if (ret->inv != 0)
          form1(2, ret);
      break;
    case ek3:
      {
        v31 = ret->off;
        if (ret->inv == 0)
          goto L12556;
        else
          v33 = 0;
        goto L12557;
      }
      break;
    }
  else
    {
      /* 12624 */
      if (ret->ek != ek3)
        {
          form1(fLD, ret);
          ret->ek = ek3;
          return;
        }
    }
  (*ret).ek = ek3;
}
void L12635(struct expr *ret)
{
  load(ret);
  dump((*ret).in);
}
void append(struct inst *what, struct inst **where)
{
  struct inst *i;
  if ((*where) == 0)
    (*where) = what;
  else
    {
      i = (*where);
      while (i->nxt != 0)
        i = i->nxt;
      i->nxt = what;
    }
}
void appInst(struct expr *src, struct expr *dst)
{
  append((*src).in, &(*dst).in);
}
int bothSet(struct ident *a31, struct ident *a32)
{
  int rsl;
  rsl = ((a31->k == kSet)) && ((a32->k == kSet));
  return rsl;
}
void P12713(struct expr *a31, struct expr *a32, unsigned a33)
{
  load(a31);
  form1(fPSH, a31);
  load(a32);
  form2(fVJM14, a32, a33);
  append((*a31).in, &(*a32).in);
  (*a31).in = (*a32).in;
}
void apply(unsigned arg, int stack, register struct expr *e1, register struct expr *e2, int au)
{
  switch ((*e1).ek) {
  case ekCONST:
  case ek1:
    switch ((*e2).ek) {
    case ekCONST:
    case ek1:
     L12747:
      {
        form1(fLD, e1);
       L12752:
        append((*e1).in, &(*e2).in);
        reqAU = au;
        form2(fCMD, e2, arg);
        {
          e1->ek = 3;
          e1->in = (*e2).in;
          e1->inv = 0;
        }
      }
      break;
    case ek2:
      {
        form1(fLD, e2);
        if (stack)
          {
           L12775:
            append((*e2).in, &(*e1).in);
            reqAU = au;
            form2(fCMD, e1, arg);
            {
              e1->ek = 3;
              e1->inv = 0;
            }
          }
        else
         L13013:
          {
            form1(fPSH, e2);
            if ((*e1).ek != ek3)
              form1(fLD, e1);
            (*e1).off = O;
            (*e1).reg = '17';
            goto L12775;
          }
      }
      break;
    case ek3:
      if (stack)
        goto L12775;
      else
        goto L13013;
      break;
    }
    break;
  case ek2:
    switch ((*e2).ek) {
    case ekCONST:
    case ek1:
      goto L12747;
      break;
    case ek2:
     L13045:
      {
        form1(fLD, e2);
        goto L13013;
      }
      break;
    case ek3:
      goto L13013;
      break;
    }
    break;
  case ek3:
    switch ((*e2).ek) {
    case ekCONST:
    case ek1:
      goto L12752;
      break;
    case ek2:
      goto L13045;
      break;
    case ek3:
      goto L13013;
      break;
    }
    break;
  }
  reqAU = 0;
}
void toReal(register struct expr *a31)
{
  if ((*a31).ty == intType)
    {
      if ((*a31).ek == ekCONST)
        {
          rval = getConst((*a31).off);
          cv = rval;
          putConst(&(*a31).off, F);
        }
      else
        {
          if ((*a31).ek != ek3)
            form1(fLD, a31);
          form1(fTOREAL, a31);
        }
    }
}
int F13134(unsigned a31, int a32, struct expr *a33, struct expr *a34)
{
  int rsl;
  struct ident *v31;
  struct ident *v32;
  v31 = (*a33).ty;
  v32 = (*a34).ty;
  if (v31 == realType)
    {
      /* The roundabout if statement is needed to achieve the 100% binary matching */
      if (v32 == realType)
        goto L13155;
      if (v32 == intType)
        toReal(a34);
      else
       L13153:
        {
          rsl = T;
          return rsl;
        }
     L13155:
      ;
    }
  else
    if (v31 != intType)
      goto L13153;
    else
      if (v32 == realType)
        {
          toReal(a33);
          (*a33).ty = realType;
        }
      else
        goto L13153;
  apply(a31, a32, a33, a34, 3);
  rsl = F;
  return rsl;
}
void P13176(int a31, register struct expr *a32, register struct expr *a33)
{
  unsigned v31;
  int v32;
  struct expr v33;
  if (a31)
    {
      (*a32).inv = ((*a32).inv + 1 & 1);
      (*a33).inv = ((*a33).inv + 1 & 1);
    }
  switch ((*a32).ek) {
  case ekCONST:
    switch ((*a33).ek) {
    case ekCONST:
      if ((*a32).inv + (*a33).inv != 2)
        (*a32).inv = 0;
      break;
    case ek1:
    case ek2:
    case ek3:
      if ((*a32).inv == 0)
        (*a33).in = 0;
      else
        (*a32) = (*a33);
      break;
    }
    break;
  case ek1:
    switch ((*a33).ek) {
    case ekCONST:
     L13246:
      if ((*a33).inv == 0)
        {
          a32->ek = 0;
          a32->in = 0;
          a32->inv = 0;
        }
      break;
    case ek1:
    case ek2:
      {
        form1(fLD, a32);
       L13261:
        v32 = (*a32).inv == 0 ? 3 : 2;
        v31 = tnl();
        form2(v32, a32, v31);
        if ((*a33).ek == ek1)
          form1(fLD, a33);
        v32 = (*a33).inv == 0 ? 3 : 2;
        form2(v32, a33, v31);
        appInst(a32, a33);
        (*a32).in = (*a33).in;
        {
          a32->ek = 3;
          a32->off = v31;
          a32->inv = 0;
        }
      }
      break;
    case ek3:
     L13323:
      {
        v32 = (*a32).inv == 0 ? 3 : 2;
        if ((*a33).inv == 0)
          {
            if ((*a32).ek == ek1)
              form1(fLD, a32);
            form2(v32, a32, (*a33).off);
            (*a32).off = (*a33).off;
          }
        else
          {
            v31 = tnl();
            form2(fGOTO, a33, v31);
            form2(fLAB, a33, (*a33).off);
            if ((*a32).ek == ek1)
              form1(fLD, a32);
            form2(v32, a32, v31);
            (*a32).off = v31;
          }
        appInst(a33, a32);
        {
          a32->ek = 3;
          a32->inv = 0;
        }
      }
      break;
    }
    break;
  case ek2:
    switch ((*a33).ek) {
    case ekCONST:
      goto L13246;
      break;
    case ek1:
    case ek2:
      goto L13261;
      break;
    case ek3:
      goto L13323;
      break;
    }
    break;
  case ek3:
    switch ((*a33).ek) {
    case ekCONST:
      goto L13246;
      break;
    case ek1:
    case ek2:
      {
        v33 = (*a32);
        (*a32) = (*a33);
        (*a33) = v33;
        goto L13323;
      }
      break;
    case ek3:
      if ((*a33).inv == (*a32).inv)
        {
          if ((*a33).inv == 0)
            {
              replace((*a33).in, (*a33).off, (*a32).off);
             L13462:
              appInst(a32, a33);
              (*a32).in = (*a33).in;
            }
          else
            {
              v31 = tnl();
              form2(fGOTO, a32, v31);
              form2(fLAB, a32, (*a32).off);
              form2(fLAB, a33, v31);
              appInst(a32, a33);
              {
                a32->off = (*a33).off;
                a32->in = (*a33).in;
              }
            }
        }
      else
        {
          if ((*a32).inv == 0)
            {
              form2(fGOTO, a33, (*a32).off);
              form2(fLAB, a33, (*a33).off);
            }
          else
            {
              form2(fGOTO, a32, (*a33).off);
              form2(fLAB, a32, (*a32).off);
              (*a32).off = (*a33).off;
            }
          (*a32).inv = 0;
          goto L13462;
        }
      break;
    }
    break;
  }
  if (a31)
    (*a32).inv = ((*a32).inv + 1 & 1);
}
void L13566(unsigned *a31)
{
  if (curLab != O)
    (*a31) = curLab;
  else
    {
      (*a31) = tnl();
      cmd(cLAB, (*a31));
    }
}
void display(register struct ident *a31, int a32)
{
  struct ident *v31;
  unsigned v32;
  {
    if (noDisplay || (!varHelper))
      return;
    if (a31->k == kRng)
      a31 = a31->bas;
    v31 = a32 ? a31->vty : a31;
    if (v31 == alfaType)
      {
        v32 = '12ПА1';
       L13625:
        putInsn(v32);
        v32 = mapia(pg.s.v2S);
        putIarg('14ПА', v32);
        if (a32)
          putName(a31->nm);
        else
          curOff = 'ВСS';
        putIarg('15ПА', curOff);
        putAlign('16ПВЩП');
      }
    else
      if (v31 == intType)
        {
          v32 = '12ПА5';
          goto L13625;
        }
      else if (v31 == charType)
        {
          v32 = '12ПА4';
          goto L13625;
        }
      else if (v31 == boolType)
        {
          v32 = '12ПА3';
          goto L13625;
        }
      else if (v31 == realType)
        {
          v32 = '12ПА2';
          goto L13625;
        }
      else if (v31->k == kSet)
        {
          v32 = '12ПА6';
          goto L13625;
        }
      else if (v31->k == kSc)
        {
          putInsn('17ЗЧ');
          dumpNames(v31);
          putIarg('14ПА', v31->lbl);
          putInsn('ВИ14');
          v32 = '12ПА10';
          putInsn(v32);
          v32 = mapia(pg.s.v2S);
          putIarg('14ПА', v32);
          if (a32)
            putName(a31->nm);
          else
            curOff = 'ВСS';
          putIarg('15ПА', curOff);
          putAlign('16ПВЩП');
          putInsn('17СЧ');
        }
      else
        {
          v32 = '12ПА7';
          goto L13625;
        }
    /* 13732 */
    noDisplay = T;
  }
}
void P13734(register struct expr *a31, struct expr *a32)
{
  int v31;
  unsigned v32;
  struct inst *v33;
  struct inst *v34;
  v31 = modeC ? (*a31).ty->sz : 1;
  if ((v31 == 1))
    {
      if ((((*a31).ek == ek2)) && (((*a31).in->op == wtc)))
        {
          v33 = (*a31).in;
          while ((v33->op == wtc))
            {
              v34 = v33;
              v33 = v33->nxt;
            }
          append(v33, &(*a32).in);
          L12635(a32);
          v34->nxt = 0;
          (*a31).ek = ek1;
          if (pg.s.lhs->trace)
            display(pg.s.lhs, T);
          store(a31);
        }
      else
        {
          /* 14002 */
          L12635(a32);
          if (pg.s.lhs->trace)
            display(pg.s.lhs, T);
          store(a31);
        }
    }
  else
    {
      /* 14013 */
      v31 = v31 - 1;
      v32 = mapia(v31);
      form2(fSETREG, a32, '12');
      form2(fSETREG, a31, '16');
      cmd(cCOPY, v32);
    }
  /* 14030 */
}
void formDesc(register struct ident *proc, struct expr *v31)
{
  unsigned v41;
  unsigned v42;
  unsigned v43;
  unsigned v44;
  struct ident *v45;
  int l4v6z;
  if (proc->bas != 0)
    {
      form1(0, v31);
      {
        (*v31).in->m = proc->lev;
        (*v31).in->a = proc->hi;
      }
    }
  else
    {
      if (proc->desc == O)
        {
          if (two == O)
            {
              cv.i = 2;
              putConst(&two, F);
            }
          extras[14 - 1] = utc;
          extras[16 - 1] = utc;
          extras[13 - 1] = utc;
          /* ineff */
          v41 = tnl();
          v42 = tnl();
          cmd(cGOTO, v41);
          align();
          proc->desc = v42;
          v45 = proc->alist;
          metka(v42);
          v44 = tnl();
          modBase();
          ГГ('12ПА');
          putInsn(v44);
          ГГ('11ПА');
          if (proc->vty != 0)
            ГГ(1);
          putSep();
          putAlign('14ПВВП');
          ГГ('17СЧ');
          l4v6z = proc->args + 2;
          if (proc->vty != 0)
            l4v6z = l4v6z + 1;
          v42 = mapia(l4v6z);
          putInsn(v42);
          ГГ('17СА');
          if (proc->args > 1)
            ГГ(v42);
          putSep();
          modBase();
          { ГГ('16ПАВП'); ГГ(6); }
          putSep();
          modBase();
          { ГГ(uj); ГГ(proc->orignm); }
          align();
          { ГГ('С;'); ГГ(v44); }
          putchar(icolon);
          if (v45 != 0)
            {
              do {
                l4v6z = v45->cl;
                if (((l4v6z == 3)) && (!((v45->vty != 0))))
                  l4v6z = 4;
                printi(l4v6z);
                putchar(icomma);
                v45 = v45->bas;
              } while (!(proc == v45));
            }
          ГГ(/*=A0*/ ',К;');
          cmd(cLAB, v41);
        }
      /* 14202 */
      if (modeX)
        {
          form2(fGOTO, v31, O);
          (*v31).in->op = utc;
        }
      form2(fVTM15, v31, curId->off);
      form2(fCALL, v31, vjm);
    }
  /* 14225 */
}
void actPar(register struct ident *a31, struct inst **a32)
{
  struct expr v31;
  unsigned v37;
  int l3v8z;
  int isProc;
  int noParam;
  int l3v11z;
  int l3v12z;
  int v3D;
  int v3E;
  struct ident *l3v15z;
  struct ident *l3v16z;
  struct ident *l3v17z;
  struct inst *l3v18z;
  int l3v19z;
  /* actPar */
  noParam = a31->bas == 0;
  isProc = a31->vty == 0;
  v3E = 0;
  l3v11z = isProc ? 3 : 4;
  if (!noParam)
    l3v11z = l3v11z + 2;
  if ((noParam && ((a31->args >= 2))) || (!noParam))
    {
      v31.in = 0;
      v37 = mapia(l3v11z);
      form2(fMVSTK, &v31, v37);
      (*a32) = v31.in;
    }
  else
    (*a32) = 0;
  if (prev == oparen)
    {
      if (noParam)
        {
          l3v16z = a31->alist;
          if (l3v16z == 0)
            {
              l3v11z = 0;
              prErr(param, l3v11z);
              return;
            }
        }
      do {
        v3E = v3E + 1;
        l3v8z = T;
        if (noParam && ((a31 == l3v16z)))
          {
            prErr(param, 1);
            skipTo(07000000000000000);
            return;
          }
        lookup = 2;
        getT();
        v31.in = 0;
        if ((((tokKind == tkIdent)) && ((curId != 0))) && ((curId->cl == cFun)))
          {
            l3v17z = curId->vty;
            l3v19z = 3;
            if (l3v17z == 0)
              {
                if (curId->lev == O)
                  prErr(param, 2);
                else
                  {
                    formDesc(curId, &v31);
                    v3D = 4;
                    getT();
                  }
              }
            else
              {
                l3v15z = curId;
                if (!noParam)
                  {
                    unsMd = T;
                    factor(&v31);
                    if (v31.ek == ekCONST)
                      {
                       L14357:
                        if (l3v15z->lev == O)
                          prErr(param, 3);
                        else
                          {
                            formDesc(l3v15z, &v31);
                            v3D = 3;
                          }
                      }
                    else
                      {
                        /* 14367 */
                        unsMd = T;
                       L14370:
                        needToken = F;
                        doExpr(&v31);
                       L14374:
                        load(&v31);
                        l3v19z = 1;
                        l3v17z = v31.ty;
                      }
                  }
                else
                  {
                    /* 14402 */
                    if (l3v16z->cl == cFun)
                      {
                        getT();
                        goto L14357;
                      }
                    else
                      goto L14370;
                  }
              }
          }
        else
          {
            /* 14411 */
            needToken = F;
            doExpr(&v31);
            if (((v31.ek == ek1 || v31.ek == ek2)))
              {
                l3v19z = 2;
                l3v17z = v31.ty;
              }
            else
              goto L14374;
          }
        /* 14422 */
        if (noParam)
          {
            if ((l3v16z->cl != l3v19z))
              {
                if (((l3v16z->cl == cConst)) && ((l3v19z == 2)))
                  {
                    l3v19z = 1;
                    load(&v31);
                  }
                else
                  prErr(param, 4);
              }
            /* 14440 */
            if ((l3v17z != 0))
              {
                l3v15z = (l3v19z == 3) ? l3v16z->vty : l3v16z->vty;
                /* ??? */
                if (!(typeCheck(l3v17z, l3v16z->vty)))
                  prErr(param, 5);
              }
          }
        /* 14457 */
        if ((l3v19z == 2))
          {
            l3v18z = v31.in;
            L12445(&v31);
            if ((((l3v18z == 0)) && ((v31.in->op == ita))) && ((v3E > 1)))
              {
                v31.in->op = 'ВМ';
                l3v8z = F;
              }
          }
        /* 14474 */
        if (!noParam)
          {
            if (!((l3v19z == 3)))
              v3D = l3v19z;
            cv.i = v3D;
            form1(fXTS, &v31);
          }
        else
          l3v16z = l3v16z->bas;
        if (l3v8z && ((v3E != 1)))
          {
            l3v18z = v31.in;
            v31.in = (*a32);
            form1(fPSH, &v31);
            (*a32) = v31.in;
            v31.in = l3v18z;
          }
        append((*a32), &v31.in);
        (*a32) = v31.in;
      } while (!(prev != comma));
      if (((noParam && ((l3v16z != a31)))) || ((prev != cparen)))
        prErr(param, 6);
      else
        getT();
    }
  else
    {
      /* 14545 */
      if (noParam && (!((a31->alist == 0))))
        prErr(param, 7);
    }
  /* 14553 */
  v31.in = (*a32);
  v37 = МАРЯГА(a31->nm);
  if (a31->orignm == v37)
    form1(fPSH, &v31);
  if (noParam)
    {
      form2(5, &v31, a31->orignm);
      v31.in->au = auSETINT;
      v37 = a31->lev;
      if (a31->lbl == extern)
        {
          form1(fEMPTY, &v31);
          v31.in->m = label;
        }
    }
  else
    {
      /* 14607 */
      if (v3E == 0)
        {
          {
            v31.in->m = 0;
            v31.in->op = XTA;
            v31.in->a = 0;
          }
          v3D = l3v11z + 1;
          v37 = mapia(v3D);
          form2(fPUSH, &v31, v37);
        }
      else
        {
          form1(fEMPTY, &v31);
          v31.in->op = xts;
          form2(fPUSH, &v31, '1');
          v3D = -(2 * v3E + l3v11z);
          /* ineff */
          v37 = mapia(v3D);
          form2(fMVSTK, &v31, v37);
        }
      /* 14651 */
      v37 = mapia(lineNum);
      form2(fVTM15, &v31, v37);
      v31.ty = a31;
      form1(fCHKPARM, &v31);
      v37 = '1';
    }
  /* 14665 */
  form2(fFIXRT, &v31, v37);
  if (!isProc)
    {
      v31.off = mapia(l3v11z - 1);
      form1(10, &v31);
    }
  (*a32) = v31.in;
  if (isProc)
    dump((*a32));
}
int L14707(struct expr *ret)
{
  int rsl;
  lookup = 2;
  getT();
  rsl = T;
  if (((((tokKind == tkIdent)) && ((curId != 0))) && ((((((curId->cl == cConst)) && ((curId->bas != 0)))) || ((curId->cl == cVar))))) || ((tokKind == tkField)))
    LValue(ret);
  else
    rsl = F;
  return rsl;
}
void oshibka(int a31)
{
  prErr(/*=A1*/ 'ОШИБКА', a31);
}
void chkComma(void)
{
  if (prev != comma)
    oshibka(0);
}
void twoarg(int what, register struct expr *a32)
{
  struct expr v31;
  struct expr v37;
  struct expr v3D;
  int isConst;
  int l3v20z;
  int l3obj1z;
  int l3obj2z;
  int l3v23z;
  unsigned l3v24z;
  unsigned l3v25z;
  int cnstAmt;
  unsigned l3v27z;
  unsigned l3v28z;
  int l3v29z;
  int l3v30z;
  struct expr l3v31z;
  doExpr(&v31);
  chkComma();
  doExpr(&v37);
  isConst = v37.ek == ekCONST;
  if (isConst)
    l3v20z = getConst(v37.off);
  if (what != shft)
    {
      doExpr(&v3D);
      if (v3D.ek != ekCONST)
        oshibka(2);
      l3obj2z = getConst(v3D.off);
      if (((l3obj2z < 1)) || ((l3obj2z > 47)))
        oshibka(7);
      l3v24z = (07777777777777777 >> (48 - l3obj2z));
    }
  /* 15020 */
  if (what != ins)
    {
      load(&v31);
      if (v37.ek > ek1)
        oshibka(1);
      if (isConst)
        {
          if (l3v20z != 0)
            P12422(O, asn, 0100 + l3v20z, &v31);
        }
      else
        {
          form2(fCMD, &v37, wtc);
          P12422(O, asn, 0100, &v37);
          appInst(&v31, &v37);
          v31.in = v37.in;
        }
      if (what == sel)
        {
          cv.b = l3v24z;
          putConst(&l3v25z, F);
          l3v23z = mapai(l3v25z);
          if ((!isConst) || ((l3obj2z + l3v20z != 48)))
            P12422(bp, aax, l3v23z, &v31);
        }
      (*a32) = v31;
    }
  else
    {
      /* 15110 */
      cnstAmt = F;
      if (isConst)
        {
          l3obj1z = -l3v20z;
          if (v31.ek == ekCONST)
            {
              cnstAmt = T;
              l3v30z = getConst(v31.off);
              l3v30z = shift(l3v30z, l3obj1z);
              cv = l3v30z;
              putConst(&l3v28z, F);
              v31.off = l3v28z;
            }
          l3v24z = shift(l3v24z, l3obj1z);
          l3v24z = (07777777777777777 & ~l3v24z);
          cv = l3v24z;
          putConst(&l3v27z, F);
        }
      if ((cnstAmt && isConst) && (((*a32).in == 0)))
        {
          l3v31z = (*a32);
          L12635(a32);
          { ГГ(/*=A0*/ '10СР'); ГГ(l3v28z); }
          putSep();
          { ГГ('10ЛУ'); ГГ(l3v27z); }
          putSep();
          { ГГ('10СР'); ГГ(l3v28z); }
          putSep();
          store(&l3v31z);
        }
      else
        if (isConst && (((*a32).in == 0)))
          {
            l3v31z = (*a32);
            load(&v31);
            P12422(O, asn, 0100 - l3v20z, &v31);
            form1(fPSH, &v31);
            apply(aex, T, &v31, a32, 0);
            dump((*a32).in);
            { ГГ('10ЛУ'); ГГ(l3v27z); }
            putSep();
            putInsn('17СР');
            store(&l3v31z);
          }
        else
          if (isConst)
            {
              if (((v31.reg == O)) && ((v31.in == 0)))
                load(&v31);
              else
                {
                  load(&v31);
                  P12422(O, asn, 0100 - l3v20z, &v31);
                }
              form1(fPSH, &v31);
              dump(v31.in);
              l3v29z = (*a32).ek;
              form1(fUVTM15, a32);
              dump((*a32).in);
              if (l3v29z == ek2)
                {
                  putInsn('15СЧ');
                  putInsn('17СР-1');
                }
              else
                putInsn('15СР');
              { ГГ('10ЛУ'); ГГ(l3v27z); }
              putSep();
              putInsn('17СР');
              putInsn('15ЗЧ');
            }
          else
           sel:
            {
              load(&v31);
              cv.b = l3v24z;
              form1(fXTS, &v31);
              form1(fPSH, &v31);
              load(&v37);
              form1(fPSH, &v37);
              appInst(&v31, &v37);
              form1(fUVTM15, a32);
              appInst(&v37, a32);
              extras[17 - 1] = utc;
              dump((*a32).in);
              setAUInt();
              modBase();
              putAlign('16ПВIS');
              goto selX;
            }
           selX: ;
    }
}
/* factor's errors leave the factor being parsed (Pascal: _goto 16625 at
   its end), from routines nested in it too: longjmp to the jmp_buf that
   factor, which recurses, keeps for each call */
struct jbuf {
  int w[9];
} jbFact, jbStmt;
void factErr(int a41, struct expr *ret)
{
  if (a41 != 20)
    prErr(mnojit, a41);
  skipTo(07000000000000000);
  {
    register struct expr *rp = ret;
    rp->ek = 1;
    rp->off = 1;
    rp->reg = 1;
    rp->ty = intType;
    rp->in = 0;
    rp->inv = 0;
  }
  longjmp(jbFact.w, 1);
}
void stFerr(int err, struct expr *ret)
{
  prErr(stfun, err);
  if (err == 9)
    factErr(20, ret);
}
void stdCall(int *l3v10z, register struct expr *ret, struct ident **v31, int *v32, int *v33, unsigned *v34, int *v35)
{
  int checkMode;
  int stProc;
  unsigned asBitset;
  struct ident *v44;
  {
    /* stdCall */
    stProc = (*v31)->bas;
    if (prev != oparen)
      factErr(9, ret);
    /* open paren expected */
    if (!(((stProc == 19 || stProc == 23))))
      {
        if (((stProc >= 0 && stProc <= 13) || (stProc >= 16 && stProc <= 21)))
          doExpr(ret);
        else if (!L14707(ret))
          stFerr(9, ret);
        ret->inv = 0;
        v44 = ret->ty;
       sel:
        if (ret->ty->k == kRng)
          {
            ret->ty = ret->ty->bas;
            goto sel;
          }
        else if (ret->ty == realType)
          checkMode = 0;
        else if (ret->ty == intType)
          checkMode = 1;
        else if (ret->ty == charType)
          checkMode = 2;
        else if (((v44->k == kSc)) && ((ret->ty != alfaType)))
          checkMode = 3;
        else if (v44->k == kPtr)
          checkMode = 4;
        else if (v44->k == kFile)
          checkMode = 5;
        else if (v44->k == kSet)
          checkMode = 6;
        else
          checkMode = 7;
       selX: ;
        asBitset = (04000000000000000 >> stProc);
        if (((((((((checkMode != 0)) || (((asBitset & 07770056000000000) == 0)))) && ((((checkMode != 1)) || (((asBitset & 07765672000000000) == 0))))) && (((!((checkMode >= 2 && checkMode <= 4))) || (((asBitset & 02640000000000) == 0))))) && ((((checkMode != 5)) || (((asBitset & 0140200000000) == 0))))) && ((((checkMode != 6)) || (((asBitset & 02043400000000) == 0))))) && ((((checkMode != 7)) || ((stProc != 15)))))
          stFerr(2, ret);
        if ((asBitset & 020612000000000) != 0)
          (*v31)->vty = ret->ty;
        if ((asBitset & 07774617400000000) != 0)
          load(ret);
      }
    /* 15564 */
    switch (stProc) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
      {
        /* SQRT, SIN, COS, ARCTAN, ARCSIN, LN, EXP */
        if (checkMode == 1)
          form1(fTOREAL, ret);
        form2(fMATH, ret, stProc);
      }
      break;
    case 7:
      {
        /* ABS */
        form1(fEMPTY, ret);
        {
          ret->in->au = 3 - (2 * checkMode);
          ret->in->op = 'МВ';
        }
      }
      break;
    case 8:
      form1(fTRUNC, ret);
      break;
    /* TRUNC */
    case 9:
      {
        /* ODD */
        form1(20, ret);
        ret->ek = ek2;
        ret->off = label;
      }
      break;
    case 10:
      if (ret->ty == boolType)
        load(ret);
      break;
    case 11:
    case 16:
      {

      }
      break;
    /* CHR, PTR */
    case 12:
    case 13:
      form1(stProc + 9, ret);
      break;
    /* SUCC, PRED */
    case 14:
      if (ret->reg == O)
        {
          if (ret->off == '7')
            {
              cv.a = 0172;
              putConst(v34, F);
              form1(0, ret);
              {
                ret->in->m = 1;
                ret->in->a = 7;
              }
              form1(2, ret);
              ret->in->a = (*v34);
              ret->inv = 1;
              ret->ek = ek2;
            }
          else
            {
              {
                register struct expr *rp = ret;
                rp->ek = 0;
                rp->off = '13';
                rp->reg = 0;
                rp->in = 0;
                rp->inv = 1;
              }
            }
        }
      else
        {
          /* 15700 */
          if (ret->inv == 0)
            alfAdd(&ret->off, 2);
          else
            {
              form2(fCALL1, ret, ita);
              ret->ek = ek2;
              extras[9 - 1] = ret->ek;
              ret->off = label;
            }
        }
      break;
    case 15:
      {
        L12445(ret);
        ret->ek = ek3;
      }
      break;
    /* REF */
    case 17:
      {
        /* SQR */
        form1(fPSH, ret);
        if (checkMode == 1)
          form1(fORZ64, ret);
        form2(fSTKOP, ret, mul);
        ret->in->au = auFL - (2 * checkMode);
        if (checkMode == 1)
          form1(fIMUL, ret);
      }
      break;
    case 18:
      {
        /* ROUND */
        form2(fCALL, ret, add);
        ret->in->au = auSETINT;
        extras[12 - 1] = ret->in->au;
      }
      break;
    case 20:
      {
        /* CARD */
        form1(fEMPTY, ret);
        ret->in->op = 'ВЧ';
      }
      break;
    case 21:
      {
        /* MINEL */
        form1(fEMPTY, ret);
        ret->in->op = 'ВН';
        form1(1, ret);
        ret->in->op = sub;
      }
      break;
    case 22:
      {
        /* EOLN */
        cv.a = 0175;
        putConst(v34, F);
        if (ret->reg == O)
          {
            if (ret->off == '7')
              {
                form1(0, ret);
                {
                  ret->in->m = 1;
                  ret->in->a = 7;
                }
              }
            else
              stFerr(3, ret);
          }
        else
          {
            if (ret->inv == 1)
              {
                load(ret);
                form2(fCALL, ret, vtm);
                form1(0, ret);
                {
                  ret->in->au = 1;
                  ret->in->m = '15';
                }
              }
            else
              {
                if (ret->ty->pck == 0)
                  alfAdd(&ret->off, 1);
                form2(fCMD, ret, wtc);
                form1(fZERO, ret);
              }
          }
        /* 16064 */
        form1(2, ret);
        ret->in->a = (*v34);
        ret->inv = 1;
        ret->ek = ek2;
      }
      break;
    case 23:
      {
        /* SHIFT */
        twoarg(2, ret);
        (*v31)->vty = ret->ty;
      }
      break;
    case 19:
      twoarg(0, ret);
      break;
    /* SEL */
    }
    if (prev != cparen)
      stFerr(1, ret);
    else
      getT();
  }
}
void mkElem(int x, unsigned *bits)
{
  (*bits) = ((*bits) | (04000000000000000 >> x));
}
void mkRng(int x, int y, unsigned *bits)
{
  (*bits) = ((*bits) | (07777777777777777 >> x & ~(07777777777777777 >> y >> 1)));
}
void L16170(register struct expr *a51, int *l3v10z, struct inst **l4v13z, struct expr *ret, struct ident **v31, int *v32, int *v33, unsigned *v34, int *v35, struct expr *v41, unsigned *bits)
{
  doExpr(a51);
  if ((*a51).ty->k == kRng)
    (*a51).ty = (*a51).ty->bas;
  (*v31) = (*a51).ty;
  if (((((*v31)->k != kSc)) || (((*v31) == realType))) || (((*v31) == alfaType)))
    prErr(mnojit, 8);
}
void L16214(struct inst **l4v13z, struct expr *ret, int *v33, struct expr *v41)
{
  if ((*v33))
    {
      form1(fZERO, ret);
      (*l4v13z) = (*ret).in;
      form1(fPSH, ret);
      (*v33) = F;
    }
  load(v41);
  appInst(ret, v41);
}
void doSet(int *l3v10z, register struct expr *ret, struct ident **v31, int *v32, int *v33, unsigned *v34, int *v35)
{
  struct expr v41;
  struct expr l4v7z;
  struct inst *l4v13z;
  unsigned bits;
  int l4v15z;
  int l4v16z;
  /* doSet */
  {
    register struct expr *rp = ret;
    rp->ek = 0;
    rp->off = 0;
    rp->reg = 0;
    rp->ty = setType;
    rp->in = 0;
    rp->inv = 0;
  }
  lookup = 2;
  getT();
  if (prev != cbrack)
    {
      (*v33) = T;
      needToken = F;
      bits = 0;
      do {
        L16170(&v41, l3v10z, &l4v13z, ret, v31, v32, v33, v34, v35, &v41, &bits);
        if (prev == colon)
          {
            L16170(&l4v7z, l3v10z, &l4v13z, ret, v31, v32, v33, v34, v35, &v41, &bits);
            if (((v41.ek == ekCONST)) && ((l4v7z.ek == ekCONST)))
              {
                l4v15z = getConst(v41.off);
                l4v16z = getConst(l4v7z.off);
                if ((((((l4v15z < 0)) || ((l4v15z > 47))) || ((l4v16z < 0))) || ((l4v16z > 47))) || ((l4v15z > l4v16z)))
                  prErr(mnojit, 9);
                else
                  mkRng(l4v15z, l4v16z, &bits);
              }
            else
              {
                L16214(&l4v13z, ret, v33, &v41);
                form1(fPSH, &v41);
                load(&l4v7z);
                appInst(&v41, &l4v7z);
                form2(fCALL, &l4v7z, atx);
                (*ret).in = l4v7z.in;
              }
          }
        else
          {
            /* 16344 */
            if (v41.ek == ekCONST)
              {
                l4v15z = getConst(v41.off);
                if (((l4v15z < 0)) || ((l4v15z > 47)))
                  prErr(mnojit, 0);
                else
                  mkElem(l4v15z, &bits);
              }
            else
              {
                L16214(&l4v13z, ret, v33, &v41);
                form2(fCALL, &v41, XTA);
                (*ret).in = v41.in;
              }
          }
      } while (!(prev != comma));
      if (prev != cbrack)
        factErr(10, ret);
      /* no closing bracket */
      if (bits != 0)
        {
          cv.b = bits;
          putConst(v34, F);
        }
      if ((*v33))
        {
          if (bits != 0)
            (*ret).off = (*v34);
        }
      else
        {
          if (bits != 0)
            l4v13z->a = (*v34);
          form1(0, ret);
          (*ret).in->m = '17';
          (*ret).in->a = O;
          (*ret).ek = ek3;
        }
    }
}
void factBd(register struct expr *ret)
{
  struct ident *v31;
  int v32;
  int v33;
  unsigned v34;
  int v35;
  unsigned v36;
  int v37;
  int l3v8z;
  int l3v9z;
  int l3v10z;
  int l3v11z;
  /* factor */
  switch (tokKind) {
  case tkWord:
    {
      /* 16433 */
      if (tok != nil)
        {
          if (tok == not)
            goto L16503;
          else
            factErr(1, ret);
        }
      else
        {
         L16441:
          v31 = 0;
          litConst(&v31, &v34, F);
          if (v31 == 0)
            factErr(2, ret);
          /* not a constant */
          {
            register struct expr *rp = ret;
            rp->ek = 0;
            rp->off = v34;
            rp->reg = 0;
            rp->ty = v31;
            rp->in = 0;
            rp->inv = 0;
          }
          if (modeX)
            (*ret).reg = bp;
          if (((v31 == boolType)) && ((v34 != zero)))
            (*ret).inv = 1;
        }
    }
    break;
  case tk0:
    {
      if (prev == oparen)
        {
          doExpr(ret);
          if (prev != cparen)
            factErr(3, ret);
        }
      else
        if (prev == 83)
          {
           L16503:
            lookup = 2;
            getT();
            factor(ret);
            if ((*ret).ty != boolType)
              factErr(4, ret);
            /* not a bool */
            (*ret).inv = ((*ret).inv + 1 & 1);
            return;
          }
        else
          if (prev == obrack)
            doSet(&l3v10z, ret, &v31, &v32, &v33, &v34, &v35);
          else
            factErr(5, ret);
    }
    break;
  case tkInt:
  case tkStr:
  case tkReal:
  case tkChar:
    goto L16441;
    break;
  case tkField:
    goto L16534;
    break;
  case tkIdent:
    if (curId == 0)
      factErr(6, ret);
    else
      {
        if (curId->cl == cVar)
          {
           L16534:
            LValue(ret);
            return;
          }
        if (curId->cl == cConst)
          if (curId->bas == 0)
            goto L16441;
          else
            goto L16534;
        if (curId->cl != cFun)
          factErr(7, ret);
        /* id not a var, const or func */
        v31 = curId;
        getT();
        v33 = unsMd;
        unsMd = F;
        if (((prev != oparen)) && v33)
          {
            (*ret).ek = ekCONST;
            return;
          }
        else
          {
            if (v31->lev == O)
              stdCall(&l3v10z, ret, &v31, &v32, &v33, &v34, &v35);
            else
              {
                if (v31->vty == 0)
                  factErr(10, ret);
                actPar(v31, &(*ret).in);
                (*ret).ek = ek3;
                (*ret).inv = 0;
                if (v31->vty == boolType)
                  {
                    (*ret).ek = ek2;
                    (*ret).off = label;
                  }
              }
            (*ret).ty = v31->vty;
            return;
          }
      }
    break;
  }
  getT();
}
void factor(struct expr *ret)
{
  struct jbuf sv;
  sv = jbFact;
  if (setjmp(jbFact.w) == 0)
    factBd(ret);
  jbFact = sv;
}
void LvalErr(int a41)
{
  prErr(perem, a41);
  skipTo(07000000000000000);           /* LValue goes on at 17057 */
}
void L16637(struct inst **l3v16z, struct inst **v41)
{
  mkInst(v41);
  (*v41)->nxt = (*l3v16z);
  (*l3v16z) = (*v41);
  (*v41)->au = auANY;
}
void L16651(int a41, unsigned *l3v10z, struct inst **l3v16z, unsigned *v3D)
{
  struct inst *v41;
  /* L16651 */
  L16637(l3v16z, &v41);
  if (a41 == 1)
    {
      {
        v41->m = (*v3D);
        v41->op = wtc;
        v41->a = (*l3v10z);
      }
    }
  else
    if (a41 == 3)
      {
        {
          v41->m = (*v3D);
          v41->op = XTA;
          v41->a = (*l3v10z);
        }
        L16637(l3v16z, &v41);
        {
          v41->m = '16';
          v41->op = vjm;
          v41->a = vtm;
        }
        extras[8 - 1] = vtm;                 /* A after the constructor: its last element */
      }
    else
      {
        {
          v41->m = '17';
          v41->op = atx;
          v41->a = 0;
        }
        if ((a41 == 0))
          {
            L16637(l3v16z, &v41);
            {
              v41->m = '17';
              v41->op = wtc;
              v41->a = 0;
            }
          }
      }
}
void LValue(struct expr *ret)
{
  struct ident *v31;
  struct ident *v32;
  struct ident *v33;
  struct expr v34;
  unsigned l3v10z;
  int l3v11z;
  int l3v12z;
  unsigned v3D;
  struct inst *v3E;
  struct inst *l3v15z;
  struct inst *l3v16z;
  struct inst *l3v17z;
  struct inst *l3v18z;
  struct inst *l3v19z;
  int l3v20z;
  int l3obj1z;
  int l3obj2z;
  int l3v23z;
  int l3v24z;
  int l3v25z;
  /* LValue */
  l3v25z = T;
  if (tokKind == tkField)
    {
      v31 = withs[curWith].ty;
      l3v20z = withs[curWith].ek;
      l3v10z = withs[curWith].off;
      v3D = withs[curWith].reg;
      l3obj1z = withs[curWith].inv;
      if (withs[curWith].in == 0)
        l3v16z = 0;
      else
        {
          mkInst(&l3v16z);
          l3v17z = withs[curWith].in;
          l3v18z = l3v16z;
          goto L16753;
          do {
            mkInst(&l3v19z);
            l3v18z->nxt = l3v19z;
            l3v18z = l3v19z;
           L16753:
            l3v18z[0] = l3v17z[0];
            l3v17z = l3v17z->nxt;
          } while (!(l3v17z == 0));
        }
      /* 16765 */
      goto L17042;
    }
  else
    if (tokKind != tkIdent)
      {
        LvalErr(0);
        goto L17057;
      }
  /* not a var or a field */
  v31 = curId->vty;
  l3v20z = ek1;
  l3v10z = curId->off;
  v3D = curId->lev;
  l3v16z = 0;
  l3obj1z = 0;
  if (curId->bas != 0)
    {
      if (curId->cl == cConst)
        goto L17015;
     L17005:
      if (v31->k == kFile)
        l3obj1z = 1;
      else
        {
          L16651(1, &l3v10z, &l3v16z, &v3D);
          l3v10z = O;
          v3D = O;
        }
    }
  v33 = curId;
 L17015:
  getT();
  switch (v31->k) {
  case kPtr:
    {
      l3v25z = F;
      if (prev == arrow)
        {
          v31 = v31->bas;
          goto L17005;
        }
      else
        goto L17057;
    }
    break;
  case kRec:
    {
      l3v25z = F;
      if (prev != dot)
        goto L17057;
      else
        {
          lookup = 3;
          curRec = v31;
          getT();
          if (((tokKind != tkField)) || ((curId == 0)))
            {
              LvalErr(1);
              goto L17057;
            }
          /* not a field */
         L17042:
          l3v25z = F;
          alfAdd(&l3v10z, curId->hi);
          v31 = curId->fld6;
          goto L17015;
        }
    }
    break;
  case kSc:
  case kRng:
  case kSet:
    {
      if (pg.s.lhs->trace && l3v25z)
        noDisplay = F;
     L17057:
      {
        register struct expr *rp = ret;
        rp->ek = l3v20z;
        rp->off = l3v10z;
        rp->reg = v3D;
        rp->ty = v31;
        rp->in = l3v16z;
        rp->inv = l3obj1z;
      }
      if (((v31 == boolType)) && ((l3v20z == ek2)))
        {
          L16651(1, &l3v10z, &l3v16z, &v3D);
          (*ret).off = label;
          (*ret).in = l3v16z;
          l3v16z->op = XTA;
        }
      return;
     L17101:
      getT();
      goto L17057;
    }
    break;
  case kArr:
    {
      l3v25z = F;
      if (prev != obrack)
        goto L17057;
     L17107:
      v33 = v31->alist;
      v32 = v31->bas;
      doExpr(&v34);
      if (((((v34.ty->k != kRng)) && ((v34.ty != intType))) && ((v34.ty != charType))) && ((v34.ty->bas == 0)))
        {
          LvalErr(5);
          goto L17057;
        }
      /* ??? */
      l3v23z = v33->pck;
      l3obj2z = 0 - (l3v23z * v32->sz);
      alfAdd(&l3v10z, l3obj2z);
      l3v23z = v32->sz;
      if (v34.ek == ekCONST)
        {
          l3obj2z = getConst(v34.off);
          if (((l3obj2z < v33->lo)) || ((l3obj2z > v33->hi)))
            prErr(perem, 3);
          /* const index out of range */
          if (l3v23z != 1)
            l3obj2z = l3obj2z * l3v23z;
          alfAdd(&l3v10z, l3obj2z);
        }
      else
        {
          if (modeT && (!(typeCheck(v34.ty, v33))))
            {
              load(&v34);
              mkCheck(v33, T);
              form2(fOVFL, &v34, v33->nm);
            }
          if (l3v23z != 1)
            {
              curOff = v31->lbl;
              load(&v34);
              form1(5, &v34);
              if (v33->pck >= 0)
                {
                  v34.in->m = 0;
                  v34.in->op = yta;
                  v34.in->a = '30';
                }
            }
          if (l3v16z == 0)
            {
              if (v34.ek == ek3)
                {
                  {
                    v34.ek = 2;
                    v34.off = 0;
                    v34.reg = '17';
                  }
                  form2(fCMD, &v34, atx);
                  l3v20z = ek2;
                }
              else
                l3v20z = v34.ek;
              form2(fCMD, &v34, wtc);
              l3v16z = v34.in;
            }
          else
            {
              v3E = l3v16z->nxt;
              if ((v3E == 0))
                {
                 L17254:
                  if (v34.ek != ek3)
                    load(&v34);
                  append(v34.in, &l3v16z);
                  l3v16z->op = add;
                 L17266:
                  l3v16z->au = auINT;
                  L16651(0, &l3v10z, &l3v16z, &v3D);
                  l3v20z = ek2;
                }
              else
                {
                  l3v15z = v3E->nxt;
                  if (v3E->op == wtc)
                    {
                      if (l3v20z == ek1)
                        goto L17254;
                      else
                        {
                          l3v16z->op = XTA;
                          if (v34.ek != ek1)
                            {
                              L16651(2, &l3v10z, &l3v16z, &v3D);
                              if (v34.ek == ek2)
                                load(&v34);
                              {
                                v34.off = 0;
                                v34.reg = '17';
                              }
                            }
                          form2(fCMD, &v34, add);
                          append(l3v16z, &v34.in);
                          l3v16z = v34.in;
                          goto L17266;
                        }
                    }
                  else
                    {
                      /* 17330 */
                      if (v34.ek != ek1)
                        {
                          if (v34.ek == ek2)
                            load(&v34);
                          {
                            v34.off = v3E->a;
                            v34.reg = v3E->m;
                          }
                          mkInst(&l3v15z);
                          l3v15z[0] = v3E[0];
                        }
                      form2(fCMD, &v34, add);
                      v34.in->au = auINT;
                      v3E->nxt = v34.in;
                      append(l3v15z, &l3v16z);
                      l3v20z = ek2;
                    }
                }
            }
        }
      /* 17370 */
      v31 = v32;
      noDisplay = F;
      if (prev == cbrack)
        goto L17015;
      if (((prev == comma)) && ((v31->k == kArr)))
        goto L17107;
      LvalErr(2);
      goto L17057;
      /* not a comma, or var is not an array */
      goto L17015;
    }
    break;
  case kFile:
    {
      l3v25z = F;
      if (prev != arrow)
        goto L17057;
      if (v3D == O)
        {
          v3D = '1';
          v31 = charType;
          goto L17101;
        }
      if (l3obj1z == 1)
        {
          L16651(3, &l3v10z, &l3v16z, &v3D);
          l3v20z = ek2;
          l3v10z = O;
          l3obj1z = l3v10z;
          v3D = '15';
          v31 = v31->bas;
          goto L17015;
        }
      if (v31->pck == 0)
        alfAdd(&l3v10z, 1);
      v31 = v31->bas;
      goto L17005;
    }
    break;
  }
  LvalErr(13);
  goto L17057;
}
void termErr(int *op)
{
  prErr(termЖ1, (*op));
}
void LDreal(struct expr *a51)
{
  if ((*a51).ek != ek3)
    form1(fLD, a51);
  form1(fTOREAL, a51);
}
void doDIVI(struct expr *ret, struct expr *v35)
{
  /* doDIVI */
  LDreal(ret);
  LDreal(v35);
  apply(div, F, ret, v35, auFL);
}
void term(register struct expr *ret)
{
  int op;
  int v32;
  struct ident *v33;
  struct ident *v34;
  struct expr v35;
  int v3B;
  unsigned l3v12z;
  /* term */
  if (unsMd)
    unsMd = F;
  else
    factor(ret);
 L17511:
  if (prev == semi)
    return;
  if (tokKind == tk0)
    {
      if (prev == star)
        op = oMUL;
      else
        if (prev == slash)
          op = oDIVR;
        else
          if (prev == 81)
            op = oAND;
          else
            return;
    }
  else
    {
      /* 17530 */
      if (tokKind == tkWord)
        {
          if (tok == kdiv)
            op = oDIVI;
          else
            if (tok == mod)
              op = oMOD;
            else
              if (tok == and)
                op = oAND;
              else
                return;
        }
      else
        return;
    }
  /* 17546 */
  lookup = 2;
  getT();
  factor(&v35);
  if ((*ret).ty->k == kRng)
    (*ret).ty = (*ret).ty->bas;
  v33 = (*ret).ty;
  if (v35.ty->k == kRng)
    v35.ty = v35.ty->bas;
  v34 = v35.ty;
 opCase:
  switch (op) {
  case oMUL:
    {
      if (v33->k != kSet)
        {
          if (!((((v33 != v34)) || ((v33 != intType)))))
            {
              load(ret);
              if (!(((modeM || ((v35.reg != O))) || ((v35.in != 0)))))
                {
                  v32 = getConst(v35.off);
                  l3v12z = v32;
                  if (((v32 > 0)) && ((card(l3v12z) == 1)))
                    {
                      v32 = minel(l3v12z) + 17;
                      v35.off = mapia(v32);
                      apply(asn, T, ret, &v35, 1);
                      goto L17636;
                    }
                }
              form1(fORZ64, ret);
              apply(mul, T, ret, &v35, 1);
              form1(fIMUL, ret);
             L17636:
              (*ret).ty = intType;
            }
          else
            if (F13134(mul, T, ret, &v35))
              termErr(&op);
        }
      else
        goto L17676;
    }
    break;
  case oDIVR:
    if (((v33 == v34)) && ((v33 == intType)))
      {
        doDIVI(ret, &v35);
        (*ret).ty = realType;
      }
    else
      if (F13134(div, F, ret, &v35))
        termErr(&op);
    break;
  case oAND:
    if (((v33 == v34)) && ((v33 == boolType)))
      P13176(F, ret, &v35);
    else
     L17676:
      if (modeC && (!(bothSet(v33, v34))))
        termErr(&op);
      else
        apply(aax, T, ret, &v35, 0);
    break;
  case oDIVI:
    if (((v33 != v34)) || ((v33 != intType)))
      termErr(&op);
    else
      {
        if (!(((modeM || ((v35.reg != O))) || ((v35.in != 0)))))
          {
            v32 = getConst(v35.off);
            l3v12z = v32;
            if (v32 > 1)
              {
                if (card(l3v12z) == 1)
                  {
                    v32 = 111 - minel(l3v12z);
                    v35.off = mapia(v32);
                    apply(asn, T, ret, &v35, 1);
                    goto opCasX;
                  }
                else
                  {
                    cv.i = inverse(v32);
                    putConst(&v35.off, F);
                    apply(mul, T, ret, &v35, 1);
                    goto opCasX;
                  }
              }
          }
        doDIVI(ret, &v35);
        form1(fTRUNC, ret);
      }
    break;
  case oMOD:
    if (v33 == v34)
      {
        if (v33 == intType)
          {
            if (((!modeM) && ((v35.reg == O))) && ((v35.in == 0)))
              {
                v32 = getConst(v35.off);
                l3v12z = v32;
                if (((v32 > 1)) && ((card(l3v12z) == 1)))
                  {
                    v32 = 47 - minel(l3v12z);    /* x mod 2^k is x & 2^k-1 */
                    cv.i = ~(07777777777777777 << v32);
                    putConst(&curOff, F);
                    load(ret);
                    form1(28, ret);
                    goto opCasX;
                  }
              }
            P12713(ret, &v35, imod);
          }
        else
          if (v33->k == kSet)
            apply(aex, T, ret, &v35, 0);
          else
           q:
            {
              termErr(&op);
              goto qX;
            }
           qX: ;
      }
    else
      termErr(&op);
    break;
  }
 opCasX: ;
  goto L17511;
}
void sexpErr(int a41)
{
  prErr(/*=A1*/ 'SЕХРR', a41);
}
void sexpr(register struct expr *ret)
{
  int neg;
  unsigned v32;
  struct ident *v33;
  int op;
  struct expr v35;
  /* sexpr */
  neg = F;
  if (!unsMd)
    {
      if (prev == minus)
        {
          neg = T;
         L20076:
          lookup = 2;
          getT();
        }
      else
        if (prev == plus)
          goto L20076;
    }
  term(ret);
  if (neg)
    {
      if ((((*ret).ty != realType)) && (!(typeCheck((*ret).ty, intType))))
        sexpErr(0);
      if ((*ret).ek != ek3)
        form1(fLD, ret);
      form1(fNEG, ret);
      if ((*ret).ty == realType)
        (*ret).in->au = auFL;
    }
 L20131:
  if (tokKind == tk0)
    {
      if (prev == semi)
        return;
      else
        if (prev == plus)
          op = oADD;
        else
          if (prev == minus)
            op = oSUB;
          else
            if (prev == 80)
              op = oOR;
            else
              return;
    }
  else
    {
      /* 20150 */
      if (tokKind != tkWord)
        return;
      else
        if (tok == or)
          op = oOR;
        else
          return;
    }
  lookup = 2;
  getT();
  term(&v35);
  v33 = (*ret).ty;
  if (v33->k == kRng)
    {
      v33 = v33->bas;
      (*ret).ty = v33;
    }
  pg.s.obj2 = v35.ty;
  if (pg.s.obj2->k == kRng)
    pg.s.obj2 = pg.s.obj2->bas;
  switch (op) {
  case oADD:
    {
      v32 = add;
      neg = T;
      if (v33->k == kSet)
        goto L20266;
     L20206:
      if (((v33 == pg.s.obj2)) && ((v33 == intType)))
        apply(v32, neg, ret, &v35, 1);
      else
        if (F13134(v32, neg, ret, &v35))
          sexpErr(1);
    }
    break;
  case oSUB:
    if (v33->k != kSet)
      {
        v32 = sub;
        neg = F;
        goto L20206;
      }
    else
      if (bothSet(v33, pg.s.obj2))
        {
          load(&v35);
          form2(fEQ, &v35, utc);
          apply(aax, T, ret, &v35, 0);
        }
      else
        sexpErr(2);
    break;
  case oOR:
    if (((v33 == pg.s.obj2)) && ((v33 == boolType)))
      P13176(T, ret, &v35);
    else
     L20266:
      if (bothSet(v33, pg.s.obj2))
        apply(aox, T, ret, &v35, 0);
      else
        sexpErr(3);
    break;
  }
  goto L20131;
}
void doExpr(register struct expr *ret)
{
  int op;
  int v32;
  int v33;
  int v34;
  unsigned v35;
  unsigned v36;
  struct ident *v37;
  struct ident *l3v8z;
  struct expr l3v9z;
  if (needToken)
    {
      lookup = 2;
      getT();
    }
  else
    needToken = T;
  sexpr(ret);
 L20317:
  if (tokKind == tk0)
    {
      if (prev == semi)
        return;
      else
        if (prev == eq)
          op = 1;
        else
          if (prev == neq)
            op = 0;
          else
            if (prev == lt)
              op = 2;
            else
              if (prev == 78)
                op = 5;
              else
                if (prev == gt)
                  op = 4;
                else
                  if (prev == 79)
                    op = 3;
                  else
                    return;
    }
  else
    if (((tokKind == tkWord)) && ((tok == in)))
      op = 6;
    else
      return;
  lookup = 2;
  getT();
  if (((((op == 6)) && ((tokKind == tkIdent))) && ((curId != 0))) && ((curId->cl == cType)))
    {
      if (curId->k == kAlias)
        curId = curId->bas;
      if ((*ret).ty->k == kFile)
        prErr(eErr, 20);
      if (curId->k != kRng)
        prErr(eErr, 0);
      mkCheck(curId, T);
      load(ret);
      v35 = tnl();
      form2(8, ret, v35);
      (*ret).in->au = auINT;
      form2(5, ret, curId->nm);
      (*ret).ek = ek3;
      (*ret).ty = boolType;
      (*ret).off = v35;
      (*ret).inv = 0;
      getT();
    }
  else
    {
      sexpr(&l3v9z);
      if ((*ret).ty->k == kRng)
        (*ret).ty = (*ret).ty->bas;
      v37 = (*ret).ty;
      if (l3v9z.ty->k == kRng)
        l3v9z.ty = l3v9z.ty->bas;
      l3v8z = l3v9z.ty;
      v33 = ((v37 == realType)) || ((l3v8z == realType));
      if (op != 6)
        {
          if ((((v37 != intType)) && ((l3v8z != intType))) || (!v33))
            if (!(typeCheck(v37, l3v8z)))
              prErr(eErr, 1);
        }
      else
        if (((((((l3v8z->k != kSet)) || ((v37->k != kSc))) || ((v37 == alfaType))) || ((v37 == realType))) || ((op == 2))) || ((op == 4)))
          prErr(eErr, 2);
      if (v37 == boolType)
        switch (op) {
        case 0:
        case 1:
          {
            load(&l3v9z);
            form1(fPSH, &l3v9z);
            load(ret);
            form1(fPSH, ret);
            (*ret).in->op = aex;
            appInst(&l3v9z, ret);
            {
              ret->ek = 2;
              ret->inv = op;
            }
          }
          break;
        case 2:
        case 3:
          {
            (*ret).inv = ((*ret).inv + 1 & 1);
           L20547:
            P13176(F, ret, &l3v9z);
            if (((op == 3)) || ((op == 5)))
              (*ret).inv = ((*ret).inv + 1 & 1);
          }
          break;
        case 4:
        case 5:
          {
            l3v9z.inv = (l3v9z.inv + 1 & 1);
            goto L20547;
          }
          break;
        case 6:
          goto L20651;
          break;
        }
      else
        if (l3v8z->k <= kSet)
          {
            v32 = 3;
            switch (op) {
            case 0:
            case 1:
              {
                v36 = /*=A0*/ '14';
                v35 = aex;
                v34 = T;
                v32 = 1;
              }
              break;
            case 2:
            case 3:
              if (l3v8z->k == kSet)
                {
                  load(ret);
                  form2(fEQ, ret, utc);
                 L20621:
                  v34 = T;
                  v35 = aax;
                  op = 1;
                }
              else
                {
                  v35 = sub;
                 L20626:
                  v34 = F;
                  v36 = zero;
                  op = op - 2;
                }
              break;
            case 4:
            case 5:
              if (l3v8z->k == kSet)
                {
                  load(&l3v9z);
                  form2(fEQ, &l3v9z, utc);
                  goto L20621;
                }
              else
                {
                  v35 = rsub;
                  op = op - 2;
                  goto L20626;
                }
              break;
            case 6:
             L20651:
              {
                load(ret);
                form1(fPSH, ret);
                load(&l3v9z);
                appInst(ret, &l3v9z);
                (*ret).in = l3v9z.in;
                form2(fCALL, ret, wtc);
                (*ret).in->au = auSETINT;
              }
              break;
            }
            if (op == 6)
              op = 0;
            else
              if (v33)
                {
                  toReal(ret);
                  toReal(&l3v9z);
                  if (modeR)
                    {
                      P12713(ret, &l3v9z, v35);
                      (*ret).in->au = auSETINT;
                      (*ret).in->m = v36;
                      if (v35 == aex)
                        (*ret).off = label;
                    }
                  else
                    {
                      apply(v35, v34, ret, &l3v9z, v32);
                      if (v32 == 3)
                        form1(15, ret);
                    }
                }
              else
                {
                  apply(v35, v34, ret, &l3v9z, 1);
                }
            {
              ret->ek = 2;
              ret->ty = boolType;
              ret->inv = op;
            }
          }
        else
          prErr(eErr, 3);
    }
  goto L20317;
}
int doTarget(unsigned a41, unsigned *stName, unsigned *v32, int *v37, struct inst **v3B)
{
  int rsl;
  rsl = T;
  if (((tokKind == tkIdent)) || ((a41 == '1')))
    {
      (*v3B) = pg.s.stLabs;
      (*v37) = 1;
      while ((*v3B) != 0)
        {
          if ((*v3B)->au == auINT)
            (*v37) = (*v37) - 1;
          else
            if ((((*v3B)->au == auANY)) && (((*v3B)->a == tok)))
              {
                if ((*v37) != 1)
                  {
                    (*v32) = mapia((*v37));
                    cmd(cLEA, (*v32));
                    (*v37) = 10;
                  }
                if (a41 == kgoto)
                  cmd((*v37), (*v3B)->m);
                else
                  cmd((*v37), (*v3B)->op);
                if ((*v37) != 1)
                  putInsn('ПБFАМ');
                return rsl;
              }
            else
              ;
          /* 21037 */
          (*v3B) = (*v3B)->nxt;
        }
      /* 21041 */
      if (a41 == '1')
        {
          if ((*v37) != 1)
            {
              (*v32) = mapia((*v37));
              cmd(cLEA, (*v32));
              putstr("12ПВFАМ");
              putSep();
              align();
            }
          L4225(1);
        }
      else
        prErr((*stName), 2);
    }
  else
    rsl = F;
  return rsl;
}
void stPrErr(int a51, unsigned *stName)
{
  prErr((*stName), a51);
  longjmp(jbStmt.w, 1);                 /* doStmt's 23711 */
}
void P21077(int a51, int a52, struct inst **l3v10z, int *l4v11z, unsigned *v31, unsigned *v32, unsigned *v33, int *v34, unsigned *v35, int *v41, struct expr *e2)
{
  unsigned l5v1z;
  octal = F;
  if (prev == colon)
    {
      doExpr(e2);
      (*l4v11z) = F;
      if ((((((*e2).ty->k != kRng)) || (((*e2).ty->bas != intType)))) && (((*e2).ty != intType)))
        prErr(wri, 0);
      L12635(e2);
    }
  else
    {
      if (a52)
        return;
      l5v1z = mapia(a51);
      { ГГ('15ПА'); ГГ(l5v1z); }
      putSep();
      putInsn('ВИ15');
    }
  putInsn('17ЗЧ');
}
void L21145(unsigned a51, int *l4v11z, unsigned *l4v6z, int *l4v9z, unsigned *v44, unsigned *v45, int *hasArgs)
{
  if ((*l4v9z))
    {
      if (modeI && ((a51 == 'WL')))
        {
          putAlign('16ПВРR');
          return;
        }
      else
        {
          if (((a51 == 'WС')) && (*l4v11z))
            {
              putInsn('1ЗЧ10');
              putAlign('16ПВРО');
              return;
            }
          if (a51 == 'WJ')
            modBase();
          ГГ('16ПВО');
        }
    }
  else
    if (!(*hasArgs))
      {
        { ГГ((*v44)); ГГ((*l4v6z)); ГГ((*v45)); }
        putSep();
        { ГГ('16ПВ'); ГГ('F'); }
        extras[11 - 1] = utc;
      }
    else
      {
        if (((a51 == 'WС')) && (*l4v11z))
          {
            { ГГ((*v44)); ГГ(wtc); ГГ((*v45)); }
            putSep();
            putInsn(atx);
            { ГГ((*v44)); ГГ(utc); ГГ((*v45)); }
            putSep();
            putInsn('15ПА');
            ГГ('16ПВ');
            putAlign('РF');
            return;
          }
        { ГГ((*v44)); ГГ(utc); ГГ((*v45)); }
        putSep();
        putInsn('15ПА');
        if (a51 == 'WJ')
          modBase();
        ГГ('16ПВ');
      }
  putAlign(a51);
}
void P21247(int a51, unsigned a52, struct inst **l3v10z, int *l4v11z, unsigned *l4v6z, int *l4v9z, unsigned *v31, unsigned *v32, unsigned *v33, int *v34, unsigned *v35, int *v41, unsigned *v44, unsigned *v45, struct expr *e1, struct expr *e2, int *hasArgs)
{
  (*l4v11z) = T;
  if (a52 == 'WС')
    P21077(a51, T, l3v10z, l4v11z, v31, v32, v33, v34, v35, v41, e2);
  else
    P21077(a51, F, l3v10z, l4v11z, v31, v32, v33, v34, v35, v41, e2);
  L12635(e1);
  if (octal && ((a52 == 'WI')))
    {
      a52 = 'WJ';
      doOctal = T;
    }
  octal = F;
  L21145(a52, l4v11z, l4v6z, l4v9z, v44, v45, hasArgs);
}
void L21277(unsigned *stName)
{
  getT();
  if (((tokKind != tkIdent)) || ((curId == 0)))
    stPrErr(9, stName);
}
void P21311(struct expr *a51, struct ident *a52, struct inst **l3v10z, unsigned *stName, unsigned *v31, unsigned *v32, unsigned *v33, int *v34, unsigned *v35, int *v41)
{
  lookup = 2;
  getT();
  if (tokKind == tkIdent)
    {
      if (curId == 0)
        stPrErr(16, stName);
      else
        if (((((curId->cl == cConst)) && ((curId->bas != 0)))) || ((curId->cl == cVar)))
          {
           L21335:
            LValue(a51);
            if ((modeC && ((a52 != 0))) && (!(typeCheck((*a51).ty, a52))))
              stPrErr(12, stName);
          }
        else
          stPrErr(11, stName);
    }
  else
    goto L21335;
}
void standProc(struct inst **l3v10z, unsigned *stName, unsigned *v31, unsigned *v32, unsigned *v33, int *v34, unsigned *v35, int *v37, struct inst **v3B, register struct expr *e1, struct expr *e2, register struct ident **t1, register struct ident **t2)
{
  int v41;
  unsigned v42;
  unsigned v43;
  unsigned v44;
  unsigned v45;
  unsigned l4v6z;
  int flag;
  int savT;
  int l4v9z;
  int hasArgs;
  int l4v11z;
  /* standProc */
  v41 = (*t1)->bas;
  (*stName) = (*t1)->nm;
  hasArgs = prev == oparen;
  if ((!hasArgs) && (!(((v41 == 7 || v41 == 8 || v41 == 9 || v41 == 20 || v41 == 30)))))
    stPrErr(5, stName);
  switch (v41) {
  case 0:
    {
      /* PUT */
      L21277(stName);
      v43 = 'РF';
      if (curId == inFile)
        prErr((*stName), 10);
      else
        if (curId == outFile)
          {
            putAlign('16ПВРО');
           L21410:
            getT();
           L21412:
            if (prev != cparen)
              stPrErr(7, stName);
            getT();
            return;
          }
        else
         L21420:
          {
            if (((curId->cl != cVar)) || ((curId->vty->k != kFile)))
              stPrErr(8, stName);
            flag = curId->bas != 0;
            if ((modeDe && ((curId->nm == /*=A1*/ 'INР'))) && ((v43 == /*=A0*/ 'GF')))
              {
                ГГ('16ПВ');
                putAlign('76312');
              }
            else
              {
                ГГ(curId->lev);
                if (flag)
                  ГГ(XTA);
                else
                  ГГ(utc);
                putInsn(curId->off);
                if (!flag)
                  putInsn('15ПА');
                ГГ('16ПВ');
                if (flag)
                  {
                    extras[10 - 1] = utc;
                    ГГ('F');
                  }
                putAlign(v43);
              }
            goto L21410;
          }
    }
    break;
  case 1:
    {
      /* GET */
      L21277(stName);
      v43 = 'GF';
      if (curId == inFile)
        {
          putAlign('16ПВGI');
          goto L21410;
        }
      else
        if (curId == outFile)
          prErr((*stName), 14);
        else
          goto L21420;
    }
    break;
  case 2:
    {
      /* REWRITE */
      L21277(stName);
      v43 = 'RWF';
      if (curId != outFile)
        {
          if (curId == inFile)
            prErr((*stName), 15);
          else
            goto L21420;
        }
      putAlign('16ПВRО');
      goto L21410;
    }
    break;
  case 3:
    {
      /* RESET */
      L21277(stName);
      v43 = 'RF';
      if (curId == inFile)
        {
          putAlign('15ПВRI');
          goto L21410;
        }
      else
        if (curId == outFile)
          prErr((*stName), 17);
        else
          goto L21420;
    }
    break;
  case 4:
  case 21:
    {
      /* NEW, DISPOSE */
      P21311(e1, 0, l3v10z, stName, v31, v32, v33, v34, v35, &v41);
      flag = T;
      dynMem = dynMem + 1;
      if ((*e1).ty->k != kPtr)
        {
          (*v37) = 1;                       /* doStmt's 23710 */
          longjmp(jbStmt.w, 1);
        }
      (*t1) = (*e1).ty->bas;
      (*v37) = (*t1)->sz;
      if (prev == eq)
        {
          doExpr(e2);
          if (!(typeCheck((*e2).ty, intType)))
            prErr((*stName), 4);
          flag = F;
        }
      else
        {
          /* 21574 */
          if ((*t1)->k == kRec)
            {
              if (prev == semi)
                {
                  curRec = (*t1);
                  lookup = 3;
                  getT();
                  if (curId == 0)
                    prErr((*stName), 18);
                  else
                    {
                      (*v37) = curId->hi + 1;
                      getT();
                    }
                }
              else
                {
                  (*t1) = (*t1)->bas;
                  while (((prev == comma)) && (((*t1) != 0)))
                    {
                      (*t2) = 0;
                      getT();
                      litConst(t2, &v42, T);
                      if ((*t2) == 0)
                        {
                          (*v37) = 19;
                          longjmp(jbStmt.w, 1);                 /* doStmt's 23711 */
                        }
                      getT();
                      while ((((*t1) != 0)) && (((*t1)->cl != cCase)))
                        (*t1) = (*t1)->vty;
                      if ((*t1) != 0)
                        {
                          (*t2) = (*t1)->vty;
                          while ((((*t2) != 0)) && ((v42 != (*t2)->lev)))
                            (*t2) = (*t2)->vty;
                          if ((*t2) == 0)
                            {
                              (*v37) = (*t1)->hi + 1;
                              (*t1) = 0;
                            }
                          else
                            {
                              (*v37) = (*t2)->cs6;
                              (*t1) = (*t2)->nxt;
                            }
                        }
                    }
                }
            }
        }
      form2(fSETREG, e1, '14');
      v42 = mapia((*v37));
      if (flag)
        {
          ГГ('12ПА');
          putInsn(v42);
        }
      else
        {
          L12635(e2);
          putInsn('УИ12');
        }
      if (v41 == 4)
        putAlign('16ПВАL');
      else
        {
          putAlign('16ПВDS');
          extras[1 - 1] = utc;
        }
      goto L21412;
    }
    break;
  case 5:
    {
      flag = F;
      v42 = 'UN';
      goto L21731;
    }
    break;
  /* UNPCK */
  case 6:
    {
      flag = T;
      v42 = 'РА';
     L21731:
      (*t1) = charType;
      (*t2) = alfaType;
      savT = modeT;
      modeT = F;
      P21311(e1, (*t1), l3v10z, stName, v31, v32, v33, v34, v35, &v41);
      if (prev != comma)
        stPrErr(13, stName);
      P21311(e2, (*t2), l3v10z, stName, v31, v32, v33, v34, v35, &v41);
      if (flag)
        {
          form1(fUVTM15, e1);
          form2(fCALL, e1, v42);
          (*e1).ek = ek3;
          noDisplay = T;
          P13734(e2, e1);
        }
      else
        {
          form1(fUVTM15, e1);
          load(e2);
          appInst(e1, e2);
          form2(fCALL, e2, v42);
          dump((*e2).in);
        }
      modeT = savT;
      goto L21412;
    }
    break;
  case 7:
    {
      /* EXIT */
      if (modeF && ((pg.s.v2C != O)))
        {
          putInsn('12ПА2');
          putIarg('15ПА', pg.s.v2C);
          curOff = mapia(lineNum);
          putIarg('14ПА', curOff);
          putAlign('16ПВЖЬ');
        }
      v42 = tok;
      tok = O;
      flag = doTarget('1', stName, v32, v37, v3B);
      tok = v42;
    }
    break;
  case 8:
    putAlign('16ПВРR');
    break;
  /* PRINTO */
  case 9:
    {
      /* HALT */
      putAlign('16ПВПБ');
      extras[13 - 1] = vtm;
    }
    break;
  case 10:
    {
      /* MAPIA */
      v42 = 'IА';
      (*t1) = 0;
      (*t2) = alfaType;
     L22054:
      doExpr(e1);
      if ((((*t1) != 0)) && (!(typeCheck((*e1).ty, (*t1)))))
        stPrErr(12, stName);
      if (!((prev == comma)))
        stPrErr(13, stName);
      P21311(e2, (*t2), l3v10z, stName, v31, v32, v33, v34, v35, &v41);
      L12635(e1);
      ГГ('16ПВ');
      putAlign(v42);
      store(e2);
      goto L21412;
    }
    break;
  case 11:
    {
      /* MAPAI */
      v42 = 'АI';
      (*t1) = alfaType;
      (*t2) = intType;
      goto L22054;
    }
    break;
  case 12:
    {
      /* TNL */
      P21311(e1, alfaType, l3v10z, stName, v31, v32, v33, v34, v35, &v41);
      if ((*e1).ty == alfaType)
        {
          cmd(call16, 'ТNL');
          store(e1);
          goto L21412;
        }
      else
        {
          load(e1);
          putAlign('16ПВSL');
          goto L21412;
        }
    }
    break;
  case 13:
    {
      /* ГГ */
      v42 = 'ГГ';
      do {
        doExpr(e1);
        load(e1);
        form2(fVJM14, e1, v42);
        dump((*e1).in);
      } while (!((prev != comma)));
      goto L21412;
    }
    break;
  case 14:
    {
      v42 = 'ГА';
      (*t1) = charType;
      (*t2) = (*t1);
      goto L22054;
    }
    break;
  case 15:
    {
      v42 = 'ЯГА';
      (*t1) = alfaType;
      (*t2) = (*t1);
      goto L22054;
    }
    break;
  case 16:
    {
      /* CODE */
      if (ich == eq)
        {
          ich = getchar();
          if (leftInsn)
            ГГ('ИА=');
        }
      else
        align();
      do {
        goto L22177;
        do {
          ich = getchar();
         L22177:
          if (ich == endl)
            {
              lineNum = lineNum + 1;
              nLex = 0;
            }
          else
            {
              putchar(МАРГА(ich));
            }
        } while (!(((ich == comma || ich == eq || ich == semi || ich == 26 || ich == colon))));
        leftInsn = ich != eq;
        ich = getchar();
      } while (!((ich == cparen)));
      ich = getchar();
      curLab = O;
      getT();
    }
    break;
  case 17:
    {
      /* SETUP */
      P21311(e1, 0, l3v10z, stName, v31, v32, v33, v34, v35, &v41);
      putInsn('1ИАСА');
      putInsn(XTA);
      store(e1);
     L22235:
      if ((*e1).ty->k != kPtr)
        stPrErr(6, stName);
      goto L21412;
    }
    break;
  case 18:
    {
      /* ROLLUP */
      P21311(e1, 0, l3v10z, stName, v31, v32, v33, v34, v35, &v41);
      L12635(e1);
      putInsn('1ИАСА');
      putInsn(atx);
      goto L22235;
    }
    break;
  case 19:
   L22254:
    {
      /* WRITE */
      flag = T;
      l4v9z = flag;
      do {
        lookup = 2;
        allowLong = T;
        getT();
        allowLong = F;
        l4v6z = xts;
        if (tokKind == tkStr)
          {
            v42 = tok;
            getT();
            if (((prev != colon)) && l4v9z)
              {
                v43 = mapia(strLen);
                P4511(6, v42, v43);
              }
            else
              {
                P21077(strLen, F, l3v10z, &l4v11z, v31, v32, v33, v34, v35, &v41, e2);
                v43 = mapia(strLen);
                { ГГ('12ПА'); ГГ(v43); }
                putSep();
                if (modeX)
                  {
                    ГГ(bputc);
                    putSep();
                  }
                { ГГ('11ПА'); ГГ(v42); }
                putSep();
                l4v6z = XTA;
                L21145('WS', &l4v11z, &l4v6z, &l4v9z, &v44, &v45, &hasArgs);
              }
          }
        else
          {
            /* 22324 */
            needToken = F;
            doExpr(e1);
            if (flag && (((*e1).ty->k == kFile)))
              {
                if ((*e1).reg != O)
                  {
                    if (typeCheck((*e1).ty, textFile))
                      {
                        l4v9z = F;
                        v44 = (*e1).reg;
                        v45 = (*e1).off;
                        hasArgs = (*e1).inv == 0;
                      }
                    else
                      prErr(wri, 3);
                  }
                else
                  {
                    if ((*e1).off == '7')
                      prErr(wri, 1);
                  }
              }
            else
              {
                /* 22363 */
                if ((*e1).ty->k == kRng)
                  (*e1).ty = (*e1).ty->bas;
                if ((*e1).ty == charType)
                  P21247(1, 'WС', l3v10z, &l4v11z, &l4v6z, &l4v9z, v31, v32, v33, v34, v35, &v41, &v44, &v45, e1, e2, &hasArgs);
                else
                  if ((*e1).ty == alfaType)
                    P21247(6, 'WА', l3v10z, &l4v11z, &l4v6z, &l4v9z, v31, v32, v33, v34, v35, &v41, &v44, &v45, e1, e2, &hasArgs);
                  else
                    if ((*e1).ty == boolType)
                      P21247(6, 'WВ', l3v10z, &l4v11z, &l4v6z, &l4v9z, v31, v32, v33, v34, v35, &v41, &v44, &v45, e1, e2, &hasArgs);
                    else
                      if ((*e1).ty == intType)
                        P21247(10, 'WI', l3v10z, &l4v11z, &l4v6z, &l4v9z, v31, v32, v33, v34, v35, &v41, &v44, &v45, e1, e2, &hasArgs);
                      else
                        if ((*e1).ty == realType)
                          {
                            P21077(14, F, l3v10z, &l4v11z, v31, v32, v33, v34, v35, &v41, e2);
                            P21247(4, 'WR', l3v10z, &l4v11z, &l4v6z, &l4v9z, v31, v32, v33, v34, v35, &v41, &v44, &v45, e1, e2, &hasArgs);
                          }
                        else
                          if ((*e1).ty->k == kSc)
                            {
                              dumpNames((*e1).ty);
                              P21077(6, F, l3v10z, &l4v11z, v31, v32, v33, v34, v35, &v41, e2);
                              L12635(e1);
                              putInsn('УИ14');
                              { ГГ('14СА'); ГГ((*e1).ty->lbl); }
                              putSep();
                              modBase();
                              putInsn('14СЧ');
                              L21145('WА', &l4v11z, &l4v6z, &l4v9z, &v44, &v45, &hasArgs);
                            }
                          else
                            prErr(wri, 2);
              }
          }
        /* 22453 */
        curAU = 1;
        flag = F;
      } while (!(prev != comma));
      l4v6z = XTA;
      if (v41 == 20)
        L21145('WL', &l4v11z, &l4v6z, &l4v9z, &v44, &v45, &hasArgs);
      goto L21412;
    }
    break;
  case 20:
    {
      /* WRITELN */
      if (hasArgs)
        goto L22254;
      else
        if (modeI)
          putAlign('16ПВРR');
        else
          {
            ГГ('16ПВО');
            putAlign('WL');
          }
    }
    break;
  case 22:
  case 23:
    stPrErr(0, stName);
    break;
  /* READ, READLN */
  case 25:
  case 26:
  case 28:
    {
      /* PUTD, GETD, MODD */
      flag = T;
     L22500:
      v43 = mapia(v41 - 22);
      do {
        doExpr(e1);
        if ((*e1).ty->k >= kArr)
          prErr((*stName), 0);
        L12635(e1);
        putInsn('ИК5');
        putInsn('11ПА');
        putInsn('11ЗЧ10');
        if (flag)
          {
            if (prev != comma)
              stPrErr(1, stName);
            if (!L14707(e1))
              stPrErr(2, stName);
            cv.i = (*e1).ty->sz;
            putConst(&v42, F);
            L12445(e1);
            dump((*e1).in);
            putInsn('11ЗЧ13');
            if (prev == eq)
              {
                doExpr(e2);
                if ((*e2).ty != intType)
                  prErr((*stName), 3);
                L12635(e2);
              }
            else
              {
                ГГ(XTA);
                putInsn(v42);
              }
            putInsn('11ЗЧ15');
          }
        cmd(cLEA, v43);
        cmd(call16, 'ВD');
        curAU = 0;
        setAUInt();
      } while (!(prev != comma));
      extras[15 - 1] = wtc;
      extras[13 - 1] = extras[15 - 1];
      extras[14 - 1] = extras[13 - 1];
      goto L21412;
    }
    break;
  case 24:
  case 27:
    {
      flag = F;
      goto L22500;
    }
    break;
  /* OPEND, DELD */
  case 29:
    stPrErr(3, stName);
    break;
  /* NEWD */
  case 30:
    {
      /* BIND */
      modBase();
      ГГ('15ПА');
      if (hasArgs)
        {
          allowLong = T;
          getT();
          allowLong = F;
          if (tokKind == tkStr)
            {
              if (strLen > 60)
                prErr((*stName), 0);
              ГГ(tok);
              getT();
            }
          else
            prErr((*stName), 1);
        }
      putSep();
      putAlign('12ПВФ');
      if (hasArgs)
        goto L21412;
    }
    break;
  case 31:
    {
      /* INS */
      P21311(e1, 0, l3v10z, stName, v31, v32, v33, v34, v35, &v41);
      chkComma();
      twoarg(1, e1);
      goto L21412;
    }
    break;
  }
}
void condJump(register struct expr *a41, unsigned a42)
{
  switch ((*a41).ek) {
  case ekCONST:
    if ((*a41).inv == 0)
      cmd(cGOTO, a42);
    break;
  case ek2:
    goto L22750;
    break;
  case ek1:
    {
      form1(fLD, a41);
     L22750:
      dump((*a41).in);
      cmd(3 - (*a41).inv, a42);
    }
    break;
  case ek3:
    if ((*a41).inv == 0)
      {
        replace((*a41).in, (*a41).off, a42);
        dump((*a41).in);
      }
    else
      {
        dump((*a41).in);
        cmd(cGOTO, a42);
        cmd(cLAB, (*a41).off);
      }
    break;
  }
}
void doCase(struct inst **l3v10z, unsigned *stName, unsigned *v31, unsigned *v32, unsigned *v33, int *v34, unsigned *v35, int *v37, struct inst **v3B, register struct expr *e1, struct expr *e2, struct ident **t1, struct ident **t2)
{
  struct item *v41;
  struct item *v42;
  struct item *v43;
  struct item *v44;
  struct item *v45;
  int l4v6z;
  int l4v7z;
  l4v7z = lineNum;
  doExpr(e1);
  if ((((*e1).ty->k > kRng)) || (((*e1).ty == realType)))
    prErr(kcase, 0);
  /* bad case expr type */
  setAUInt();
  (*v31) = tnl();
  cmd(cGOTO, (*v31));
  (*v35) = tnl();
  v41 = 0;
  v43 = mark();
  if (tok != of)
    {
      (*v37) = 6;
      longjmp(jbStmt.w, 1);                 /* doStmt's 23711 */
    }
  (*t2) = 0;
  getT();
  do {
    if (((prev != semi)) && ((tokKind != tkWord)))
      {
        (*v33) = tnl();
        metka((*v33));
        do {
          curAU = 1;
          (*t1) = 0;
          litConst(t1, v32, T);
          if ((*t1) != 0)
            {
              if ((*t2) == 0)
                (*t2) = (*t1);
              else
                if ((*t1) != (*t2))
                  prErr(kcase, 1);
              /* case constants of different types */
              v42 = (struct item *)malloc(4);
              v42->off = getConst((*v32));
              (*v37) = v42->off;
              v42->f2 = (*v33);
              v42->f3 = (*v32);
              v44 = v41;
             loop:
              while (v44 != 0)
                {
                  if ((*v37) < v44->off)
                    goto loopX;
                  else
                    if ((*v37) == v44->off)
                      {
                        prErr(kcase, 2);
                        goto loopX;
                      }
                    else
                      {
                        v45 = v44;
                        v44 = v44->f0;
                      }
                }
             loopX: ;
              if (v44 == v41)
                {
                  v42->f0 = v41;
                  v41 = v42;
                }
              else
                {
                  v42->f0 = v44;
                  v45->f0 = v42;
                }
              getT();
            }
          else
            {
              (*v37) = 7;
              longjmp(jbStmt.w, 1);                 /* doStmt's 23711 */
            }
          l4v6z = prev != comma;
          if (!l4v6z)
            getT();
        } while (!(l4v6z));
        if (prev != colon)
          {
            (*v37) = 3;
            longjmp(jbStmt.w, 1);                 /* doStmt's 23711 */
          }
        lookup = 2;
        getT();
        doStmt();
        setAUInt();
        idxBase();
        ГГ(uj);
        putInsn((*v35));
      }
    /* 23205 */
    l4v6z = prev != semi;
    if (!l4v6z)
      {
        getT();
        if (((tokKind == tkWord)) && ((tok == end)))
          {
            (*v37) = 33;
            longjmp(jbStmt.w, 1);                 /* doStmt's 23711 */
          }
      }
  } while (!(l4v6z));
  if (tok != end)
    {
      (*v37) = 5;
      longjmp(jbStmt.w, 1);                 /* doStmt's 23711 */
    }
  else
    getT();
  (*t1) = (*e1).ty;
  if ((*t1)->k == kRng)
    (*t1) = (*t1)->bas;
  if (!(typeCheck((*t1), (*t2))))
    prErr(kcase, 4);
  metka((*v31));
  if (v41 == 0)
    {
     L23252:
      release(v43);
      return;
    }
  L12635(e1);
  (*v37) = 0;
  v44 = v41;
  while (v44 != 0)
    {
      if ((*v37) == v44->off)
        {
          (*v37) = (*v37) + 1;
          v44 = v44->f0;
        }
      else
        goto L23333;
    }
  align();
  (*v31) = tnl();
  if (modeS)
    {
      pg.s.v2S = l4v7z;
      noDisplay = F;
      display((*e1).ty, F);
    }
  putInsn('УИ15');
  modBase();
  ГГ('15ПБ');
  putInsn((*v31));
  metka((*v31));
  v44 = v41;
  while (v44 != 0)
    {
      { ГГ(uj); ГГ(v44->f2); ГГ('=,'); }
      v44 = v44->f0;
    }
 L23326:
  metka((*v35));
  setAUInt();
  goto L23252;
 L23333:
  v44 = v41;
  idxBase();
  putInsn('ЗЧ1');
  if (modeS)
    {
      pg.s.v2S = l4v7z;
      noDisplay = F;
      display((*e1).ty, F);
    }
  while (v44 != 0)
    {
      { ГГ(bp); ГГ(aex); }
      putInsn(v44->f3);
      { ГГ(bp); ГГ('У0'); }
      putInsn(v44->f2);
      v44 = v44->f0;
      if (v44 != 0)
        {
          idxBase();
          putInsn('СЧ1');
        }
    }
  goto L23326;
}
void stmtBd(void)
{
  unsigned v31;
  unsigned v32;
  unsigned v33;
  int v34;
  unsigned v35;
  unsigned stName;
  int v37;
  int flag;
  int l3v9z;
  struct inst *l3v10z;
  struct inst *v3B;
  struct ident *t1;
  struct ident *t2;
  struct expr e1;
  struct expr e2;
  struct expr e3;
  struct labels *l3v32z;
  /* doStmt */
  if (setjmp(jbStmt.w))                 /* stPrErr, from the routines in it */
    goto L23711;
  l3v10z = mark();
  silent = F;
  noDisplay = T;
  if (tokKind == tkInt)
    {
      l3v32z = labList;
      setAUInt();
      flag = T;
      if (pg.s.v2H != 0)
        prErr(to, 10);
      while (l3v32z != pg.s.v2Q)
        {
          if (l3v32z->num != ival)
            l3v32z = l3v32z->nxt;
          else
            {
              flag = F;
              if (l3v32z->def)
                {
                  cv.i = l3v32z->line;
                  prErr(to, 3);
                }
              else
                {
                  if (l3v32z->lab == O)
                    L13566(&l3v32z->lab);
                  else
                    cmd(cLAB, l3v32z->lab);
                  l3v32z->line = lineNum;
                  l3v32z->def = T;
                }
              l3v32z = pg.s.v2Q;
            }
        }
      /* 23446 */
      if (flag)
        prErr(to, 2);
      getT();
      if (prev != colon)
        prErr(/*=A1*/ 'НЕТ : ', 1);
      else
        {
          lookup = 2;
          getT();
        }
    }
  /* 23463 */
  if (prev == oparen)
    {
      getT();
      if (tokKind != tkIdent)
        {
          stName = 'НЕТ ИД';
          goto L23710;
        }
      mkInst(&v3B);
      L13566(&v31);
      v32 = tnl();
      {
        register struct inst *rp = v3B;
        rp->nxt = pg.s.stLabs;
        rp->au = 0;
        rp->m = v31;
        rp->op = v32;
        rp->a = tok;
      }
      pg.s.stLabs = v3B;
      getT();
      if (prev != cparen)
        {
          stName = 'НЕТ )';
          goto L23710;
        }
      lookup = 2;
      getT();
      doStmt();
      cmd(cLAB, v32);
      pg.s.stLabs = pg.s.stLabs->nxt;
      goto L25141;
    }
  /* 23525 */
  if (tokKind == tkIdent)
    goto L24662;
  if (tokKind == tkField)
    goto L24732;
  if (tokKind != tkWord)
    goto L25141;
  stName = tok;
  if (tok == begin)
    {
      v37 = lineNum;
      do {
        lookup = 2;
        getT();
        doStmt();
      } while (!(prev != semi));
      goto L23546;
     L23545:
      v37 = 1;
     L23546:
      if (((tokKind != tkWord)) || ((tok != end)))
        goto L23711;
     L23553:
      getT();
      goto L25141;
    }
  if (tok == kgoto)
   L23557:
    {
      getT();
      if (tokKind != tkInt)
        if (doTarget(kgoto, &stName, &v32, &v37, &v3B))
          goto L23553;
        else
          goto L23710;
      setAUInt();
      if (pg.s.v2H != 0)
        prErr(to, 10);
      l3v32z = labList;
      while (l3v32z != 0)
        {
          if (l3v32z->num == ival)
            goto L23611;
          else
            l3v32z = l3v32z->nxt;
        }
      prErr('ТО', 4);
     L23611:
      if (modeG)
        {
          curOff = mapia(ival);
          putIarg(/*=A0*/ '12ПА', curOff);
          curOff = mapia(lineNum);
          putIarg('14ПА', curOff);
          putAlign('16ПВZQ');
        }
      if (l3v32z->lab == O)
        {
          l3v32z->lab = tnl();
          l3v32z->line = lineNum;
        }
      if (level == l3v32z->lev)
        {
          cmd(cGOTO, l3v32z->lab);
        }
      else
        {
          ГГ(l3v32z->lev);
          putInsn('ПИ15');
          modBase();
          ГГ('16ПА');
          putInsn(l3v32z->lab);
          putInsn('ПБRС');
        }
      goto L23553;
    }
  /* 23656 */
  if (tok == go)
    {
      getT();
      if (tok == to)
        goto L23557;
      v37 = 0;
      goto L23711;
    }
  if (tok == kif)
    {
      setAUInt();
      doExpr(&e1);
      if (e1.ty != boolType)
        prErr(stName, 0);
      v31 = tnl();
      condJump(&e1, v31);
      if (((tokKind != tkWord)) || ((tok != then)))
        {
         L23710:
          v37 = 1;
         L23711:
          prErr(stName, v37);
          skipTo(07000000000000000);
          goto L25141;
        }
      lookup = 2;
      getT();
      doStmt();
      if (((tokKind == tkWord)) && ((tok == kelse)))
        {
          lookup = 2;
          getT();
          v32 = tnl();
          v37 = curAU;
          curAU = 1;
          cmd(cGOTO, v32);
          cmd(cLAB, v31);
          doStmt();
          cmd(cLAB, v32);
          if (v37 != curAU)
            {
              curAU = 2;
              setAUInt();
            }
        }
      else
        cmd(cLAB, v31);
      goto L25141;
    }
  /* 23755 */
  if (tok == kwhile)
    {
      setAUInt();
      doExpr(&e1);
      if (e1.ty != boolType)
        prErr(stName, 0);
      L13566(&v31);
      v32 = tnl();
      condJump(&e1, v32);
      if (((tokKind != tkWord)) || ((tok != kdo)))
        goto L23710;
      lookup = 2;
      getT();
      doStmt();
      setAUInt();
      cmd(cGOTO, v31);
      cmd(cLAB, v32);
      curAU = 1;
      goto L25141;
    }
  /* 24017 */
  if (tok == repeat)
    {
      L13566(&v31);
      setAUInt();
      do {
        lookup = 2;
        getT();
        doStmt();
      } while (!(prev != semi));
      if (((tokKind != tkWord)) || ((tok != until)))
        goto L23710;
      setAUInt();
      doExpr(&e1);
      if (e1.ty != boolType)
        prErr(stName, 0);
      condJump(&e1, v31);
      goto L25141;
    }
  /* 24054 */
  if (tok == kexit)
    {
      getT();
      if (doTarget(kexit, &stName, &v32, &v37, &v3B))
        goto L23553;
      else
        goto L23710;
    }
  if (tok == kfor)
    {
      getT();
      setAUInt();
      if (((tokKind != tkIdent)) || ((curId == 0)))
        goto L23710;
      if (((((curId->cl == cVar)) && ((curId->bas == 0)))) || ((((curId->cl == cConst)) && ((curId->bas != 0)))))
        {
          t1 = curId->vty;
          if (t1->k == kRng)
            t1 = t1->bas;
          if (((((t1->k == kSc)) && ((t1 != realType))) && ((t1 != alfaType))) && ((t1 != boolType)))
            {
              LValue(&e1);
              goto L24134;
            }
        }
      prErr(stName, 0);
      {
        e1.ek = 1;
        e1.ty = intType;
        e1.in = 0;
        e1.inv = 0;
      }
      getT();
     L24134:
      if (prev != asg)
        {
          {
            e2.ek = 0;
            e2.off = '13';
            e2.reg = 0;
            e2.ty = e1.ty;
            e2.in = 0;
            e2.inv = 0;
          }
          if (modeX)
            e2.reg = bp;
        }
      else
        {
          doExpr(&e2);
          if (e1.ty->k == kRng)
            e1.ty = e1.ty->bas;
          if (e2.ty->k == kRng)
            e2.ty = e2.ty->bas;
          if (!(typeCheck(e1.ty, e2.ty)))
            prErr(stName, 2);
        }
      /* 24171 */
      L12635(&e2);
      e2 = e1;
      store(&e2);
      if (tokKind != tkWord)
        prErr(stName, 3);
      if (tok == to)
        v33 = rsub;
      else
        if (tok == downto)
          v33 = sub;
        else
          {
            v37 = 4;
            goto L23711;
          }
      doExpr(&e2);
      if (e2.ty->k == kRng)
        e2.ty = e2.ty->bas;
      if (!(typeCheck(e1.ty, e2.ty)))
        prErr(stName, 5);
      L13566(&v31);
      v32 = tnl();
      e3 = e1;
      apply(v33, F, &e3, &e2, 1);
      {
        e3.ek = 2;
        e3.ty = boolType;
        e3.inv = 1;
      }
      condJump(&e3, v32);
      if (((tokKind != tkWord)) || ((tok != kdo)))
        {
          v37 = 6;
          goto L23711;
        }
      lookup = 2;
      getT();
      doStmt();
      setAUInt();
      e2 = e1;
      L12635(&e1);
      idxBase();
      if (v33 == rsub)
        ГГ(add);
      else
        ГГ(sub);
      putInsn(one);
      store(&e2);
      cmd(cGOTO, v31);
      cmd(cLAB, v32);
      goto L25141;
    }
  /* 24326 */
  if (tok == select)
    {
      setAUInt();
      flag = T;
      v32 = tnl();
      do {
        curAU = 1;
        doExpr(&e1);
        if (e1.ty != boolType)
          prErr(stName, 0);
        v31 = tnl();
        condJump(&e1, v31);
        if (prev != colon)
          {
            v37 = 2;
            goto L23711;
          }
        lookup = 2;
        getT();
        curAU = 1;
        doStmt();
        cmd(cGOTO, v32);
        flag = flag && ((curAU == 1));
        cmd(cLAB, v31);
      } while (!(prev != semi));
      cmd(cLAB, v32);
      if (!flag)
        {
          curAU = 0;
          setAUInt();
        }
      goto L23545;
    }
  /* 24403 */
  if (tok == kcase)
    {
      doCase(&l3v10z, &stName, &v31, &v32, &v33, &v34, &v35, &v37, &v3B, &e1, &e2, &t1, &t2);
      goto L25141;
    }
  if (tok == with)
    {
      v37 = nWith;
      e3.ek = pg.s.v2F;
      do {
        lookup = 2;
        getT();
        if (tokKind == tkIdent)
          {
            if (curId == 0)
              goto L23710;
            else
              if (((((curId->cl != cConst)) || ((curId->bas == 0)))) && (!((curId->cl == cVar))))
                prErr(stName, 0);
          }
        else
          if (tokKind != tkField)
            {
              v37 = 2;
              goto L23711;
            }
        LValue(&e1);
        if (e1.ty->k != kRec)
          prErr(stName, 3);
        else
          {
            nWith = nWith + 1;
            if (((e1.in != 0)) && ((e1.in->nxt != 0)))
              {
                form1(23, &e1);
                dump(e1.in);
                {
                  e1.ek = 1;
                  e1.off = pg.s.v2B;
                  e1.reg = level;
                  e1.in = 0;
                }
                store(&e1);
                {
                  e1.off = 0;
                  e1.reg = 0;
                  e1.in = 0;
                }
                form1(fWTC, &e1);
                pg.s.v2F = pg.s.v2F + 1;
                pg.s.v2B = mapia(pg.s.v2F);
              }
            /* 24505 */
            withs[nWith] = e1;
          }
      } while (!(prev != comma));
      if (((tokKind != tkWord)) || ((tok != kdo)))
        {
          v37 = 4;
          goto L23711;
        }
      lookup = 2;
      getT();
      doStmt();
      nWith = v37;
      if (pg.s.v2F > pg.s.v2G)
        pg.s.v2G = pg.s.v2F;
      pg.s.v2F = e3.ek;
      pg.s.v2B = mapia(pg.s.v2F);
      goto L25141;
    }
  /* 24536 */
  if (tok == branch)
    {
      extras[14 - 1] = tok;
      extras[13 - 1] = extras[14 - 1];
      pg.s.v2H = pg.s.v2H + 1;
      mkInst(&v3B);
      {
        v3B->nxt = pg.s.stLabs;
        v3B->au = 1;
      }
      pg.s.stLabs = v3B;
      doExpr(&e1);
      if (!(((e1.ty->k == kSc || e1.ty->k == kRng))))
        prErr(stName, 0);
      L12635(&e1);
      v31 = tnl();
      v32 = tnl();
      cmd(cLEA, v31);
      putAlign('16ПВЕА');
      if (((tokKind != tkWord)) || ((tok != of)))
        goto L23710;
      do {
        curAU = 1;
        lookup = 2;
        getT();
        doStmt();
        cmd(cGOTO, v32);
        cmd(cLAB, v31);
        flag = prev == semi;
        if (flag)
          {
            v31 = tnl();
            cmd(cLEA, v31);
            putAlign('16ПВNА');
          }
      } while (!(!flag));
      cmd(cLAB, v32);
      pg.s.v2H = pg.s.v2H - 1;
      putAlign('16ПВFА');
      curAU = 1;
      pg.s.stLabs = pg.s.stLabs->nxt;
      goto L23545;
    }
  /* 24641 */
  if (tok == back)
    {
      doExpr(&e1);
      if (!(((e1.ty->k == kSc || e1.ty->k == kRng))))
        prErr(stName, 0);
      L12635(&e1);
      putInsn('ПБВА');
    }
  goto L25141;
 L24662:
  stName = to;
  if (curId == 0)
    {
      v37 = 5;
      goto L23711;
    }
  if (curId->cl == cFun)
    {
      pg.s.lhs = dummyId;
      t1 = curId;
      getT();
      if (t1->lev == O)
        {
          standProc(&l3v10z, &stName, &v31, &v32, &v33, &v34, &v35, &v37, &v3B, &e1, &e2, &t1, &t2);
          goto L25141;
        }
      if (t1->vty != 0)
        {
          e1.ek = ek1;
          e1.off = '3';
          v37 = mapai(t1->lev);
          e1.reg = mapia(v37 + 1);
          e1.ty = t1->vty;
          e1.in = 0;
          e1.inv = 0;
        }
      else
        {
          actPar(t1, &v3B);
          goto L25141;
        }
    }
  else
    {
      if (curId->cl != cVar)
        if ((((curId->cl != cConst)) || ((curId->bas == 0))))
          {
            v37 = 6;
            goto L23711;
          }
     L24732:
      pg.s.v2S = lineNum;
      pg.s.lhs = curId;
      LValue(&e1);
    }
  /* 24737 */
  if (prev != asg)
    {
      stName = /*=A1*/ 'НЕТ :=';
      goto L23710;
    }
  lookup = 2;
  getT();
  needToken = F;
  if (((e1.ty->k == kRec)) && ((prev == obrack)))
    {
      load(&e1);
      e1.in->op = utc;
      form1(13, &e1);
      dump(e1.in);
      v31 = O;
     loop:
      {
        lookup = 2;
        getT();
       wh:
        if (prev != cbrack)
          {
            if (prev == comma)
              {
                alfAdd(&v31, 1);
                goto loop;
              }
            else
              {
                needToken = F;
                doExpr(&e2);
                load(&e2);
                form2(fST11, &e2, v31);
                dump(e2.in);
                goto wh;
              }
          }
       whX: ;
      }
     loopX: ;
      getT();
      goto L25141;
    }
  /* 25016 */
  if (prev == semi)
    {
      if (pg.s.lhs->trace)
        display(pg.s.lhs, T);
      store(&e1);
      needToken = T;
      goto L25141;
    }
  l3v9z = noDisplay;
  doExpr(&e2);
  noDisplay = l3v9z;
 loop2:
  if (typeCheck(e1.ty, e2.ty))
    {
      if (e1.ty->k == kFile)
        prErr(to, 0);
    }
  else
    if (e2.ty->k == kRng)
      {
        e2.ty = e2.ty->bas;
        goto loop2;
      }
    else
      if (((e1.ty == realType)) && ((e2.ty == intType)))
        {
          toReal(&e2);
          load(&e2);
        }
      else
        if (((e1.ty->k == kRng)) && ((e1.ty->bas == e2.ty)))
          {
            if (e2.ek == ekCONST)
              {
                v37 = getConst(e2.off);
                if (((v37 < e1.ty->lo)) || ((v37 > e1.ty->hi)))
                  prErr('ГР ДИА', 0);
              }
            else
              if (modeT)
                {
                  load(&e2);
                  form2(fOVFL, &e2, e1.ty->nm);
                }
          }
        else
          prErr(to, 1);
 loop2X: ;
  /* 25123 */
  if (((e1.ek == ek2)) && ((e1.ty == boolType)))
    {
      v3B = e1.in;
      e1.in = v3B->nxt;
      e1.off = v3B->a;
      e1.reg = v3B->m;
    }
  P13734(&e1, &e2);
 L25141:
  release(l3v10z);
}
void doStmt(void)                       /* a statement: stmtBd, with its jmp_buf */
{
  struct jbuf sv;
  sv = jbStmt;
  stmtBd();
  jbStmt = sv;
}
void hdrErr(int a41)
{
  prErr('ЗАГОЛ', a41);
  skipTo(03000000000000000);
}
void params(void)
{
  struct extFile *ef;
  int v42;
  v42 = 0;
  do {
    getT();
    if (tokKind != tkIdent)
      {
        hdrErr(3);
        return;
      }
    ef = extFList;
    if (((tok == 'INРUТ')) || ((tok == 'ОUТРUТ')))
      prErr(to, 9);
    while (ef != 0)
      {
        if (ef->nm == tok)
          prErr(to, 7);
        ef = ef->nxt;
      }
    ef = (struct extFile *)malloc(5);
    {
      register struct extFile *rp = ef;
      rp->nm = tok;
      rp->len = 0;
      rp->def = 0;
      rp->nxt = extFList;
    }
    extFList = ef;
    getT();
    if (prev == eq)
      {
        getT();
        if (tokKind != tkInt)
          hdrErr(4);
        if (ival >= 0100000 && ival <= 0671420)     /* ival _in nuzzzz */
          ef->nuz = ival;
        else
          prErr(to, 8);
        getT();
        if (tokKind != tkInt)
          hdrErr(4);
        if (ival >= 1 && ival <= 040)               /* ival _in len */
          ef->len = ival;
        else
          prErr(to, 8);
        getT();
      }
    else
      {
        v42 = v42 + 1;
        ef->nuz = v42;
      }
  } while (!(prev != comma));
  extFcnt = mapia(v42);
  if (prev != cparen)
    hdrErr(5);
  getT();
}
void dumpConst(int *an, int *ak)
{
  int *p, k, d[16];
  unsigned w;
  for (p = an; ; p++) {
    w = *p;
    k = 0;
    do {                                /* from the right */
      d[k] = w & 7;
      k++;
      w >>= 3;
    } while (w);
    do {                                /* put from the left */
      k--;
      putchar(d[k]);
    } while (k);
    putchar(icomma);
    if (p == ak)
      break;
  }
}
void header(void)
{
  struct ident *prog;
  int v32;
  unsigned v33;
  int v34;
  /* header */
  getT();
  prog = (struct ident *)malloc(13);
  if (modeX)
    basReg = bp;
  if (!modeC)
    {
      pg.s.v2D = 0;
      while (pg.s.v2D <= 47)
        {
          pool[9 + 1 + pg.s.v2D - 1] = pg.s.v2D;
          pg.s.v2D = pg.s.v2D + 1;
        }
      poolIdx = 9 + pg.s.v2D;
    }
  if ((tok != 'PROGRA'))
    hdrErr(0);
  else
    {
      getT();
      if ((tokKind != tkIdent))
        hdrErr(1);
      else
        {
          prog->nm = tok;
          getT();
          if (prev == oparen)
            params();
          if (prev != semi)
            hdrErr(2);
          else
            getT();
        }
    }
  prog->orignm = div;
  prog->lbl = utm;
  prog->alist = 0;
  prog->args = 0;
  v33 = zero;
  if (modeL)
    ГГ(/*=A0*/ 'ПВ;``К');
  else
    ГГ('В;` `К');
  putstr("Д=0000,ЗАГР=77040,LОАD,UNLОАD,СН,Ч=12,LI=4,ИА=74000,УРЕГ=ИА(3),Z0=УРЕГ(2),ПБИ15,ЕF,Н,Т,Е,ОС=Е(5),SL=ОС(2),Z64,РR=SL(10),МОD=РR(3),VR,СПТ,СПЛ,RF=VR(5),ЧМ1,ГТ=RF(5),RС=ГТ(6),СР=RС(4),АВ,ОВ,RWF,СТХТ=ОВ(5),WS,WС,WА,WВ,WI,WR,WL,ОWS,ОWС,ОWА,ОWВ,ОWI,ОWR,ОWL,ИК=ОWL(2),СЧ,ЗЧ,ЦУ=74136,ТR=74141,D=74145,N=74151,РА=74173,R=74202,АL=74206,GI=74222,RI=74251,РО=74257,RО=74313,МI=74323,UN=74337,РF=74715,GF=74760,СL=75075,ГА=75104,ЯГА=75115,ТNL=75165,ОV=75241,IА=75361,АI=75363,ГГ=75365,Ф=75675,RSR=75714,");
  if (modeX)
    putstr("DS=СН(3),Z1Z,Z2,Z3,Z4,Z5,Z6,Z7,ПА,ВИ,FРF,FGF,FRWF,FRF,FWS,FWС,FWА,FWВ,FWI,FWR,FWL,АС,ПБ,NА,ВА,ЕА,FА,ВD,Z8,ВП,ВП6,ВП7,ПВ,ОRF,");
  putstr("Н;КД,К;");
  programme(&v33, &prog);
  P3330();
  if (funcHelper || varHelper)
    putstr("К;ЩРWR:ИАZРR0=ЗЧ,ВИ16=ВМ7,17ЗЧ=7ПА-17,ZРR1:ИАZРR0=СЧ,СД75=ИАZРR0,ЗЧ=СЧ13,17ЗЧ=МР,16ПВОWI=,7КЦZРR1=17СЧ,УИ7=17СЧ,УИ16=16ПБ,ZРR0:ЗЧ=ЗЧ,ZРR2:ЗЧ=ЗЧ42,");
  if (gotoHelper)
    putstr("К;ZQ:ВИ16=16ПА4,ВМ16=ВМ12,ВМ16=ВМ14,17ЗЧ=1СЧ10,16ПАZQ1=16СР2,У0ZQ0=16ПВРR,ZQ0:17СЧ=16ПВОWI,12ПА-1=15ПАZQ1(1),14ПВГТ=,12ПА-6=15ПАZQ1,14ПВГТ=,17СЧ=16ПВОWI,17СЧ=УИ16,ПБРR=,ZQ1:1ИА40456=3ВИ7017,Э3612417=,ЗЧ=ЗЧ304,");
  if (funcHelper)
    {
      putstr("К;ЖЬ:ВИ16=ВМ7,ВМ6=ВМ12,ВМ15=17ЗЧ,15ПА4=ВИ15,ВМ14=17ЗЧ,1СЧ10=16ПАЖЛОК,16СР2=У0ЖЬ0,16ПВРR=,ЖЬ0:17СЧ=16ПВОWI,12ПА-1=15ПАВХОД(3),14ПВГТ=,17СЧ=УИ7,17СЧ=17ЗЧ,УИ12=15ПАВХОД,12СИ15=12ПА-6,14ПВГТ=,7ПИ15=12ПА-6,14ПВГТ=,7СЧ2=У0WЗВR,7ИК2=ВИ,УИ6=7СЧ1,У0ПАRМ=6СА1,ПАRМ:7СЧ3=У1ПАRМ1,ПАRМ3:17СЧ=17ЗЧ,У0WЗВR=7СЧ1,У0WЗВR=15ПАВХОД(3),12ПА-3=14ПВГТ,6ИА2=16ПА,ВИ16=,");
      putstr("ИАЖЛОК=ЗЧ,16ПАWЗВR=ВИ16,ИАВХОД(10)=ЗЧ,7СЧ1=ИАZРR0,ЗЧ=ИАВХОД(6),ЛУ=У1ПАRМ10,7СЧ1=ПБНАЧПЕR,ПАRМ1:15ПАВХОД(4)=12ПА-3,14ПВГТ=,СЧ12=ЗЧ1,ПАRМ5:ИК1=7СЧ3,ИАZРR0=ЗЧ,ИК1=6ИА3,14ПА=ИАZРR0,СЧ=СД77,МР=У0ПАRМ0,14ИК=14ПА,ПАRМ4:ВИ14=ИАЖЛОК,ЗЧ=16ПАВЗВТ,ВИ16=ИАВХОД(10),ЗЧ=ИАZРR0,СЧ=ИАВХОД(6),ЛУ=У1ПАRМ10,ИАZРR0=СЧ,");
      putstr("НАЧПЕR:УИ14=14ПБНАЧПЕR,10ПБЖIN=,10ПБЖRЕ=,10ПБЖВО=,10ПБЖСН=,10ПБЖАL=,10ПБЖРW=,ИАЖЛОК=СЧ,16ПВIА=,СД70=ИАЖЛОК,ЗЧ=15ПАЖЛОК,12ПА-5=14ПВГТ,СЧ13=17ЗЧ,ИАZРR2=СЧ,16ПАВЗВТ=ПБОWС,ЖIN:СЧ13=17ЗЧ,ИКЖЛОК=СЧ,ПБОWI=,ЖRЕ:15ПА4=ВИ15,17ЗЧ=17ЗЧ,ИКЖЛОК=СЧ,ПБОWR=,ЖВО:15ПА6=ВИ15,17ЗЧ=ИКЖЛОК,СЧ=ПБОWВ,");
      putstr("ЖСН:СЧ13=17ЗЧ,ИКЖЛОК=СЧ,ПБОWС=,ЖАL:ИКЖЛОК=15ПА,12ПА-6=ИАВХОД(10),СЧ=УИ14,ПБГТ=,ЖРW:ИКЖЛОК=СЧ,ПБЩРWR=,ПАRМ10:15ПА6=ВИ15,17ЗЧ=ИКЖЛОК,СЧ=ИАZРR0,ЦС=УИ14,14СЧ=ПБОWА,ПАRМ2:15ПАВХОД(5)=12ПА-2,14ПВГТ=,ПБПАRМ3=,");
      putstr("ВЗВТ:СЧ13=ЦС1,ЗЧ1=ИК1,7СЧ3=У0ПАRМ2,12ПА-3=15ПАВХОД(7),14ПВГТ=,ПБПАRМ5=,WЗВR:ЗЧ=17СЧ,17СЧ=УМ6,УИ7=17СЧ,УИ16=ПБРR,ПАRМ0:17СЧ=17ЗЧ,У0ПАRМ4=15ПАЖЛОК(1),12ПА-3=14ПАВЗВТ,ПБГТ=,ВХОД:2Э0432456=2Э1007417,2Э0435065=2Э3422017,2Э1232502=3Э0407417,Э3617417=,Э3611017=,Э3611417=,7КЦ77777=17КЦ77770,Э3606417=,ЗЧ=,ЖЛОК:ЗЧ=,1Э2214431=,ЗЧ=ЗЧ304,");
    }
  if (varHelper)
    {
      putstr("ЩП:ВМ16=ВМ12,ВМ15=16ПА4,ВМ16=ВМ14,17ЗЧ=16ПАРАВ,1СЧ10=16СР1,У0ЩП1=16ПВРR,ЩП1:17СЧ=16ПВОWI,12ПА-1=15ПАРАВ,14ПВГТ=,17СЧ=УИ15,12ПА-6=14ПВГТ,12ПА-3=15ПАРАВ,14ПВГТ=,16ПАВОЗВR=17СЧ,УИ14=,ПЕR:14ПБПЕR=,10ПБЩАL=,10ПБЩRЕ=,10ПБЩВО=,10ПБЩСН=,10ПБЩIN=,10ПБЩРW=,10ПБЩУК=,ЩSR:15ПА6=ВИ15,17ЗЧ=17СЧ-3,17ЦС-4=УИ14,14СЧ=ПБОWА,ЩАL:17ИА-2=15ПА,12ПА-6=14ПАВОЗВR,ПБГТ=,ЩRЕ:15ПА4=ВИ15,17ЗЧ=17ЗЧ,17СЧ-4=ПБОWR,ЩВО:15ПА6=ВИ15,17ЗЧ=17СЧ-3,ПБОWВ=,ЩСН:10СЧ13=17ЗЧ,17СЧ-3=ПБОWС,");
      putstr("ЩIN:10СЧ13=17ЗЧ,17СЧ-3=ПБОWI,ЩРW:17СЧ-2=ПБЩРWR,ЩУК:17СЧ-2=16ПВIА,СД70=ИАZРR0,ЗЧ=15ПАZРR0,12ПА-5=14ПВГТ,10СЧ13=17ЗЧ,10ИАZРR2=СЧ,16ПАВОЗВR=ПБОWС,ВОЗВR:16ПВРR=,17СЧ=УИ16,17СЧ=16ПБ,РАВ:Э3612417=,ЗЧ=ЗЧ304,ВСS:1ИА30440=4Э2022417,");
    }
  if (doOctal)
    putstr("К;ОWJ:10ИА=12ПВОСТL,ПБОWI=,WJ:10ИА=12ПВОСТL,ПБWI=,ОСТL:10ИА=14ПАЯЧ,14ЗЧ=10СЧ13,14ЗЧ1=СЧ,14ЗЧ3=,ПОВЬ:14СЧ=14ЛУ4,14ЗЧ2=ЛСZ64,14АУ1=МР30,14АС3=14ЗЧ3,14СЧ=14АВ2,СД103=10У0КН1,14ЗЧ=14СЧ1,СД77=17ЗЧ,СД76=17ЦС,14ЗЧ1=10ПБПОВЬ,КН1:14СЧ3=12ПБ,ЯЧ:ЗЧ=ЗЧ,ЗЧ=ЗЧ,ЗЧ=ЗЧ,ЗЧ=ЗЧ,ЗЧ=ЗЧ7,");
  if (((extCnt != -1)) || ((entrCnt != -1)))
    {
      putstr("Л;ИМЕНА:ДВНУТ,У;А1,С;77777,ВНЕШ:");
      v34 = 0;
      while (v34 <= extCnt)
        {
          ГГ('А;');
          ГГ(withSp(extSym[v34]));           /* an alfa: extSym is char in pasauto */
          ГГ(',С;0,');
          v34 = v34 + 1;
        }
      ГГ('С;0,');
      ГГ('ВНУТ:');
      v34 = 0;
      while (v34 <= entrCnt)
        {
          putstr("А;");
          ГГ(withSp(entryS[v34]));
          putstr(",Л;Д");
          ГГ(entryS[v34]);
          putchar(icomma);
          v34 = v34 + 1;
        }
      ГГ('С;0,');
    }
  /* 25543 */
  putstr("Х:Н;11,С;");
  dumpConst(&pool[9 - 1], &pool[poolIdx - 1]);
  ГГ('Н;1,С;');
  printOct(withSp(prog->nm));
  putchar(icomma);
  printOct(getDate());
  putchar(icomma);
  putstr("Н;5,Л;ДХ,Н;7,К;10ПВУРЕГ=");
  if (modeX)
    ГГ(uj);
  else
    ГГ(utc);
  if (((extCnt != -1)) || ((entrCnt != -1)))
    ГГ('ИМЕНА');
  putSep();
  putstr("10СА-10=10ПБАД,");
  P4511(7, utm, v33);
  if (prev != dot)
    hdrErr(6);
}
void blkErr(int a31)
{
  prErr(block, a31);
  skipTo(03000000000000000);
}
void formPMD(void)
{
  unsigned a;
  int i;
  struct ident *id;
  struct ident *typ;
  forceName((*pg.s.a22)->nm);
  P4511(5, curOff, '42');
  cv.i = lineNum;
  putConst(&a, T);
  i = 0;
  while (i <= 127)
    {
      id = idTable[i];
      while (((id != 0)) && ((id > (*pg.s.a22))))
        {
          register struct ident *wp0 = id;
          {
            if (((((wp0->cl == cVar)) && ((wp0->vty->sz == 1)))) || ((((wp0->cl == cConst)) && ((wp0->bas != 0)))))
              {
                forceName(wp0->nm);
                cv.i = mapai(wp0->off);
                putConst(&a, T);
                typ = wp0->vty;
                if (typ == realType)
                  cv.i = 0;
                else if (typ == alfaType)
                  cv.i = 1;
                else if (typ == charType)
                  cv.i = 2;
                else
                  cv.i = 3;
                putConst(&a, T);
              }
            id = wp0->nxt;
          }
        }
      i = i + 1;
    }
  cv.i = 0;
  putConst(&a, T);
}
void dumpInfo(void)
{
  int l3v1z;
  int l3v2z;
  int l3v3z;
  int l3v4z;
  struct ident *l3v5z;
  struct ident *l3v6z;
  int l3v7z;
  unsigned l3v8z;
  int l3v8a[30];
  l3v3z = (*pg.s.a22)->args;
  l3v2z = 0;
  if ((*pg.s.a22)->vty != 0)
    {
      l3v5z = (*pg.s.a22)->vty;
      if (l3v5z->k == kRng)
        l3v5z = l3v5z->bas;
      if (l3v5z == intType)
        l3v2z = 1;
      else if (l3v5z == realType)
        l3v2z = 2;
      else if (l3v5z == boolType)
        l3v2z = 3;
      else if (l3v5z == charType)
        l3v2z = 4;
      else if (l3v5z == alfaType)
        l3v2z = 5;
      else if (l3v5z->k == kSc)
        {
          dumpNames(l3v5z);
          l3v2z = mapai(l3v5z->lbl);
        }
      else if (l3v5z->k == kSet)
        l3v2z = 6;
      else
        l3v2z = 7;
    }
  /* 25776 */
  if (l3v3z > 0)
    {
      l3v5z = (*pg.s.a22)->alist;
      l3v4z = 1;
      while (l3v4z <= l3v3z)
        {
          l3v6z = l3v5z->vty;
          if (l3v6z->k == kRng)
            l3v6z = l3v6z->bas;
          if (l3v5z->cl == cFun)
            ;
          else if ((((((l3v6z == intType)) || ((l3v6z == realType))) || ((l3v6z == boolType))) || ((l3v6z == charType))) || ((l3v6z == alfaType)))
            ;
          else if (l3v6z->k == kSc)
            {
              dumpNames(l3v6z);
              l3v1z = mapai(l3v6z->lbl);
              l3v8a[l3v4z - 1] = l3v1z;
            }
          else
            ;
          l3v5z = l3v5z->bas;
          l3v4z = l3v4z + 1;
        }
    }
  /* 26043 */
  forceName((*pg.s.a22)->nm);
  pg.s.v2C = curOff;
  cv.i = l3v2z;
  putConst(&curOff, T);
  if ((((*pg.s.a22)->vty != 0)) || ((l3v3z > 0)))
    {
      l3v5z = (*pg.s.a22)->alist;
      l3v8z = (*pg.s.a22)->lev;
      l3v2z = mapai(l3v8z);
      l3v8z = mapia(l3v2z + 1);
      l3v8z = l3v8z;
      cv = l3v8z;
      putConst(&curOff, T);
    }
  l3v2z = 0;
  l3v4z = 1;
  while (l3v4z <= l3v3z)
    {
      l3v6z = l3v5z->vty;
      if (l3v6z->k == kRng)
        l3v6z = l3v6z->bas;
      l3v7z = l3v5z->cl;
      l3v1z = 0;
      if (l3v6z == intType)
        l3v2z = 1;
      else if (l3v6z == realType)
        l3v2z = 2;
      else if (l3v6z == boolType)
        l3v2z = 3;
      else if (l3v6z == charType)
        l3v2z = 4;
      else if (l3v6z == alfaType)
        l3v2z = 5;
      else if (l3v6z->k == kSet)
        l3v2z = 6;
      else if (l3v6z->k == kSc)
        l3v2z = l3v8a[l3v4z - 1];
      else
        l3v2z = 7;
      if (l3v7z == cVar)
        l3v1z = 04000000000000000;
      cv.i = l3v1z | l3v2z;              /* ЦС: l3v1z is 0 or 4T, l3v2z small */
      putConst(&curOff, T);
      l3v5z = l3v5z->bas;
      l3v4z = l3v4z + 1;
    }
  /* 26156 */
  cv.i = 0;
  putConst(&curOff, T);
  putInsn('12ПА0');
  ГГ('15ПА');
  putInsn(pg.s.v2C);
  curOff = mapia(lineNum);
  putIarg('14ПА', curOff);
  putAlign('16ПВЖЬ');
}
void trim(struct ident **table)
{
  pg.s.v2D = 0;
  while (pg.s.v2D <= 127)
    {
      pg.s.obj2 = table[pg.s.v2D];
      while (((pg.s.obj2 != 0)) && ((pg.s.obj2 >= pg.s.v2L)))
        pg.s.obj2 = pg.s.obj2->nxt;
      table[pg.s.v2D] = pg.s.obj2;
      pg.s.v2D = pg.s.v2D + 1;
    }
}
void pgbody(void)
{
  /* programme */
  if (tok == sp)
    {
      init();
      header();
      return;
    }
  pg.s.v2B = (*pg.s.a21);
  pg.s.v2J = modeC;
  if (!pg.s.v2J)
    ГГ('В;К;');
  allowUndef = T;
  undefCnt = 0;
  pg.s.v2V = O;
  pg.s.v2C = pg.s.v2V;
  pg.s.v2H = 0;
  pg.s.stLabs = 0;
  pg.s.v2M = fwdProcList;
  curAU = 1;
  pg.s.v2Q = labList;
  if (tokKind != tkWord)
    blkErr(1);
  if (tok == label)
    {
      do {
        getT();
        if (tokKind != tkInt)
          prErr(block, 24);
        else
          {
            pg.s.v2P = (struct labels *)malloc(6);
            pg.s.v2P->num = ival;
            pg.s.v2P->lev = level;
            pg.s.v2P->lab = O;
            pg.s.v2P->line = 0;
            pg.s.v2P->def = F;
            pg.s.v2P->nxt = labList;
            labList = pg.s.v2P;
            getT();
          }
        if (((prev != comma)) && ((prev != semi)))
          {
            prErr(block, 25);
            skipTo(03400000000000000);
          }
      } while (!(prev != comma));
      if (prev == semi)
        getT();
      if (tokKind != tkWord)
        blkErr(1);
    }
  if (tok == const)
    {
      lookup = 0;
      getT();
      if (tokKind != tkIdent)
        {
          prErr(block, 2);
          skipTo(03200000000000000);
        }
      while (tokKind == tkIdent)
        {
          if (known)
            prErr(block, 2);
          pg.s.obj2 = (struct ident *)malloc(8);
          {
            pg.s.obj2->nm = tok;
            pg.s.obj2->lev = level;
            pg.s.obj2->nxt = idTable[hash];
            pg.s.obj2->bas = 0;
            pg.s.obj2->cl = cConst;
            pg.s.obj2->sz = intType;
          }
          idTable[hash] = pg.s.obj2;
          getT();
          if (prev == eq)
            getT();
          else
            prErr(block, 3);
          pg.s.obj1 = 0;
          litConst(&pg.s.obj1, &pg.s.obj2->off, T);
          if (pg.s.obj1 == 0)
            prErr(block, 4);
          else
            {
              pg.s.obj2->vty = pg.s.obj1;
              getT();
            }
          pg.s.constOp = 0;
          if (prev == plus)
            pg.s.constOp = 1;
          else if (prev == minus)
            pg.s.constOp = 2;
          else if (prev == star)
            pg.s.constOp = 3;
          else if (prev == slash)
            pg.s.constOp = 4;
          if (pg.s.constOp > 0)
            {
              getT();
              pg.s.newConst = (struct ident *)malloc(8);
              {
                pg.s.newConst->nm = 0;
                pg.s.newConst->lev = level;
                pg.s.newConst->nxt = idTable[hash];
                pg.s.newConst->bas = 0;
                pg.s.newConst->cl = cConst;
                pg.s.newConst->sz = intType;
              }
              pg.s.obj1 = 0;
              litConst(&pg.s.obj1, &pg.s.newConst->off, F);
              if (pg.s.obj1 == 0)
                prErr(block, 6);
              else
                if (((pg.s.obj1 == pg.s.obj2->vty)) && ((pg.s.obj1 == intType)))
                  {
                    pg.s.constVal = getConst(pg.s.obj2->off);
                    switch (pg.s.constOp) {
                    case 0:
                      goto L26505;
                      break;
                    case 1:
                      cv.i = cv.i + pg.s.constVal;
                      break;
                    case 2:
                      cv.i = pg.s.constVal - cv.i;
                      break;
                    case 3:
                      cv.i = pg.s.constVal * cv.i;
                      break;
                    case 4:
                      {
                        if (cv.i == 0)
                          {
                            prErr(block, 8);
                            goto L26505;
                          }
                        cv.i = (int)(pg.s.constVal / cv.i);
                      }
                      break;
                    }
                    putConst(&pg.s.obj2->off, F);
                    getT();
                  }
                else
                 L26505:
                  prErr(block, 7);
            }
          /* 26507 */
          if (prev == semi)
            {
              lookup = 0;
              getT();
              if (!tokInSet(03200000000000000))
                {
                  prErr(block, 0);
                  skipTo(03200000000000000);
                }
            }
          else
            prErr(block, 5);
        }
    }
  /* 26523 */
  if (tok == type)
    {
      lookup = 0;
      getT();
      do {
        if (tokKind != tkIdent)
          blkErr(2);
        if (known)
          {
            if ((((curId->cl == cType)) && ((curId->k == kPtr))) && ((curId->bas == 0)))
              {
                pg.s.obj1 = curId;
                getT();
                if (prev != eq)
                  blkErr(3);
                getT();
                if (prev != arrow)
                  blkErr(30);
                undefCnt = undefCnt - 1;
                lookup = 0;
                getT();
                if ((((tokKind != tkIdent)) || (!known)) || ((curId->cl != cType)))
                  blkErr(31);
                if (curId->k == kAlias)
                  curId = curId->bas;
                if (curId->k > kRec)
                  blkErr(32);
                pg.s.obj1->bas = curId;
                getT();
                goto L26607;
              }
            else
              blkErr(2);
          }
        /* 26575 */
        pg.s.v26 = tok;
        pg.s.v2D = hash;
        getT();
        if (prev != eq)
          blkErr(3);
        parseType(0, pg.s.v26, &pg.s.obj1, pg.s.v2D);
       L26607:
        if (prev != semi)
          blkErr(6);
        lookup = 0;
        getT();
      } while (!(tokKind != tkIdent));
      if (tokKind != tkWord)
        blkErr(1);
    }
  /* 26620 */
  allowUndef = F;
  if (undefCnt != 0)
    blkErr(33);
  /* undefined ptr types remain */
  if (tok == var)
    {
      pg.s.obj2 = 0;
      do {
        lookup = 0;
        getT();
       L26631:
        if (((tokKind != tkIdent)) || known)
          blkErr(2);
        pg.s.obj1 = (struct ident *)malloc(8);
        {
          pg.s.obj1->nm = tok;
          pg.s.obj1->lev = level;
          pg.s.obj1->nxt = idTable[hash];
          pg.s.obj1->bas = 0;
          pg.s.obj1->cl = cVar;
          pg.s.obj1->sz = 0;
        }
        pg.s.obj1->trace = modeV ? T : F;
        /* obj1@.trace := modeV is shorter */
        idTable[hash] = pg.s.obj1;
        if (pg.s.obj2 == 0)
          pg.s.obj2 = pg.s.obj1;
        else
          pg.s.v25->vty = pg.s.obj1;
        pg.s.v25 = pg.s.obj1;
        getT();
      } while (!(prev != comma));
      if (prev != colon)
        blkErr(7);
      parseType(0, O, &pg.s.v23, 0);
      pg.s.v2D = pg.s.v23->sz;
      if (pg.s.v23->k == kFile)
        {
          pg.s.v27 = mapia(modeB);
          pg.s.v28 = mapia(pg.s.v23->pck);
          pg.s.v2E = pg.s.v23->bas->sz;
          cv.i = modeB * 256;
          pg.s.v2D = cv.i >= pg.s.v2E ? pg.s.v2D + cv.i - (cv.i % pg.s.v2E) : pg.s.v2D + pg.s.v2E;
          pg.s.v26 = mapia(pg.s.v2E);
          if (pg.s.v2V == O)
            {
              pg.s.v2V = tnl();
              cmd(cLAB, pg.s.v2V);
              putstr("ВМ14=17ЗЧ,");
            }
          else
            cmd(cLAB, pg.s.v2W);
          pg.s.v2W = tnl();
          pg.s.isFunc = ((level == '1')) && ((extFList != 0));
          if (pg.s.isFunc)
            {
              hasExtFiles = T;
              if (extFcnt != O)
                {
                  { ГГ('15ПА'); ГГ(extFcnt); }
                  putstr("=ВИ15,СР77765=У1Н,");
                }
            }
          while (pg.s.obj2 != 0)
            {
              pg.s.obj1 = pg.s.obj2->vty;
              pg.s.obj2->vty = pg.s.v23;
              pg.s.obj2->off = pg.s.v2B;
              pg.s.obj2->trace = F;
              { ГГ('13'); ГГ(utc); ГГ(pg.s.v2B); }
              putstr("=15ПА,12ПА");
              { ГГ(pg.s.v26); ГГ('=11ПА'); ГГ(pg.s.v28); ГГ(',14ПА'); ГГ(pg.s.v27); ГГ('=СЧ'); }
              if (pg.s.isFunc)
              {
               a:
                {
                  /* with curExtF@: Pascal-autocode reads the fields through curExtF each
                     time, and the body moves curExtF, so no pin */
                  {
                    curExtF = extFList;
                   b:
                    {
                      do {
                        if (curExtF->nm == pg.s.obj2->nm)
                          goto bX;
                        curExtF = curExtF->nxt;
                      } while (!(curExtF == 0));
                      hasFiles = T;
                      goto aX;
                    }
                   bX: ;
                    curExtF->def = T;
                    if (curExtF->len == 0)
                      {
                        pg.s.v2E = -10 - (3 * curExtF->nuz);
                        pg.s.v29 = mapia(pg.s.v2E);
                        pg.s.v2A = mapia(pg.s.v2E + 1);
                      }
                    else
                      {
                        cv.i = curExtF->nuz;
                        putConst(&pg.s.v29, F);
                        cv.i = curExtF->len;
                        putConst(&pg.s.v2A, F);
                      }
                    ГГ(pg.s.v29);
                    putstr(",15ЗЧ3=СЧ");
                    ГГ(pg.s.v2A);
                  }
                }
               aX: ;
              }
              else
                hasFiles = T;
              putstr(",15ЗЧ4=16ПВVR,");
              alfAdd(&pg.s.v2B, pg.s.v2D);
              pg.s.obj2 = pg.s.obj1;
            }
          /* 27053 */
          { ГГ(uj); ГГ(pg.s.v2W); }
          putSep();
          align();
        }
      else
        while (pg.s.obj2 != 0)
          {
            pg.s.obj1 = pg.s.obj2->vty;
            pg.s.obj2->off = pg.s.v2B;
            pg.s.obj2->trace = ((pg.s.v23->k < kArr)) && pg.s.obj2->trace ? T : F;
            alfAdd(&pg.s.v2B, pg.s.v2D);
            pg.s.obj2->vty = pg.s.v23;
            pg.s.obj2 = pg.s.obj1;
          }
      /* 27102 */
      if (prev != semi)
        blkErr(8);
      lookup = 0;
      getT();
      if (tokKind == tkIdent)
        goto L26631;
      if (tokKind != tkWord)
        blkErr(1);
    }
  /* 27114 */
 proc:
  while (tok == proced)
    {
      pg.s.isFunc = F;
     L27117:
      lookup = 0;
      getT();
      if (level == '7')
        prErr(block, 0);
      if (tokKind != tkIdent)
        blkErr(2);
      if (known)
        {
          if (curId->cl != cFun)
            {
              blkErr(20);
              fatal(5);
            }
          else
            if (curId->chain == 0)
              {
                blkErr(20);
                fatal(5);
              }
            else
              if (curId->lev != level)
                blkErr(21);
          pg.s.v28 = level;
          pg.s.v27 = curId->lbl;
          alfAdd(&level, 1);
          pg.s.obj1 = curId;
          if (fwdProcList == curId)
            {
              fwdProcList = curId->chain;
            }
          else
            {
              pg.s.v25 = fwdProcList;
              while (curId != pg.s.v25)
                {
                  pg.s.v24 = pg.s.v25;
                  pg.s.v25 = pg.s.v25->chain;
                }
              pg.s.v24->chain = curId->chain;
            }
          curId->chain = 0;
          getT();
          if (prev != plus)
            blkErr(22);
          getT();
          pg.s.obj2 = pg.s.obj1->alist;
          if (pg.s.obj2 == 0)
            goto L27375;
          while (pg.s.obj2 != pg.s.obj1)
            {
              pg.s.v2D = mapai((pg.s.obj2->nm & '177'));
              pg.s.obj2->nxt = idTable[pg.s.v2D];
              idTable[pg.s.v2D] = pg.s.obj2;
              pg.s.obj2 = pg.s.obj2->bas;
            }
          goto L27375;
        }
      pg.s.obj1 = (struct ident *)malloc(13);
      if (modeE)
        {
          pg.s.v26 = МАРЯГА(tok);
          entrCnt = entrCnt + 1;
          entryS[entrCnt] = pg.s.v26;
        }
      else
        pg.s.v26 = tnl();
      pg.s.v27 = tnl();
      {
        pg.s.obj1->nm = tok;
        pg.s.obj1->lev = level;
        pg.s.obj1->nxt = idTable[hash];
        pg.s.obj1->bas = 0;
        pg.s.obj1->cl = cFun;
        pg.s.obj1->sz = 0;
        pg.s.obj1->k = 0;
        pg.s.obj1->lo = 0;
        pg.s.obj1->hi = pg.s.v27;
        pg.s.obj1->orignm = pg.s.v26;
        pg.s.obj1->args = 0;
        pg.s.obj1->chain = 0;
      }
      idTable[hash] = pg.s.obj1;
      pg.s.v28 = level;
      alfAdd(&level, 1);
      pg.s.v27 = pg.s.isFunc ? '4' : '3';
      pg.s.v2L = mark();
      getT();
      if (prev == oparen)
        forPar(&pg.s.obj1, &pg.s.v27);
      pg.s.v25 = mark();
      if (pg.s.isFunc)
        {
          if (prev != colon)
            blkErr(15);
          getT();
          if (((tokKind != tkIdent)) || ((curId == 0)))
            blkErr(16);
          if (curId->cl != cType)
            blkErr(17);
         a2:
          switch (curId->k) {
          case kSc:
          case kRng:
          case kPtr:
          case kSet:
            pg.s.obj1->vty = curId;
            break;
          case kArr:
          case kRec:
          case kFile:
            blkErr(18);
            break;
          case kAlias:
            {
              curId = curId->bas;
              goto a2;
            }
            break;
          }
         a2X: ;
          getT();
        }
      /* 27333 */
      if (prev != semi)
        blkErr(9);
      pg.s.isFunc = F;
      getT();
      if (tok == extern)
        {
          extCnt = extCnt + 1;
          extSym[extCnt] = МАРЯГА(pg.s.obj1->nm);
          pg.s.obj1->lbl = extern;
          tok = mapia(2 * extCnt);
          getT();
          ГГ(pg.s.obj1->orignm);
          putstr(":15ПАВНЕШ(");
          ГГ(tok);
          putstr(")=ПБЗАГР,");
          goto L27420;
        }
      else
        if (prev == plus)
          {
            pg.s.obj1->lbl = pg.s.v27;
            pg.s.obj1->chain = fwdProcList;
            fwdProcList = pg.s.obj1;
            pg.s.obj1->setup = pg.s.v25;
          }
        else
          {
            goto L27404;
           L27375:
            pg.s.v26 = tnl();
            pg.s.obj1->lbl = pg.s.v26;
            pg.s.v2L = mark();
            pg.s.v25 = pg.s.v2L;
            pg.s.isFunc = T;
           L27404:
            programme(&pg.s.v27, &pg.s.obj1);
            pg.s.v2D = mapai(pg.s.v27);
            pg.s.v27 = mapia(pg.s.v2D - 2);
            P4511(7, pg.s.obj1->lbl, pg.s.v27);
           L27420:
            if (prev != semi)
              blkErr(10);
          }
      /* 27423 */
      level = pg.s.v28;
      getT();
      release(pg.s.v25);
      trim(idTable);
      trim(idTabA);
      if (pg.s.isFunc)
        {
          pg.s.obj2 = pg.s.obj1->alist;
          if (pg.s.obj2 != 0)
            while (pg.s.obj2 != pg.s.obj1)
              {
                pg.s.v2D = mapai((pg.s.obj2->nm & '177'));
                pg.s.v23 = idTable[pg.s.v2D];
                if (pg.s.v23 == pg.s.obj2)
                  idTable[pg.s.v2D] = pg.s.v23->nxt;
                else
                  {
                    while (pg.s.v23 != pg.s.obj2)
                      {
                        pg.s.v24 = pg.s.v23;
                        pg.s.v23 = pg.s.v23->nxt;
                      }
                    pg.s.v24->nxt = pg.s.v23->nxt;
                  }
                pg.s.obj2 = pg.s.obj2->bas;
              }
        }
      if (tokKind != tkWord)
        {
          blkErr(11);
          goto procX;
        }
    }
 procX: ;
  if (tok == functi)
    {
      pg.s.isFunc = T;
      goto L27117;
    }
  if (fwdProcList != pg.s.v2M)
    blkErr(23);
  /* undefined routines remain */
  if (tok != begin)
    blkErr(13);
  pg.s.v26 = tnl();
  if ((((pg.s.v26 & 00160377700000000) != 0)) && ((seqGOST != 75)))
    {
      seqGOST = seqGOST + 1;
      seqITM = МАРГА(seqGOST);
      tnlset(seqITM);
    }
  if (pg.s.v2V != O)
    P4511(7, pg.s.v2W, 'ОС');
  L4225(0);
  if (level == '1')
    {
      if (((dynMem != 0)) && ((modeK == 0)))
        blkErr(40);
      pg.s.isFunc = ((((dynMem == 0)) && ((modeK == 100)))) || ((modeK == 0));
      if (modeK == 100)
        modeK = 4;
      if (!pg.s.isFunc)
        {
          ГГ('12ПА');
          pg.s.v26 = mapia(modeK * 1024);
          putInsn(pg.s.v26);
          cmd(call16, 'СL');
        }
      if (hasFiles || hasExtFiles)
        cmd(call16, 'СПЛ');
      if (hasFiles)
        cmd(call16, 'СПТ');
    }
  /* 27560 */
  if (pg.s.v2V != O)
    {
      putInsn(XTA);
      cmd(call14, pg.s.v2V);
      P4511(5, pg.s.v2V, '61');
    }
  if (modeP)
    formPMD();
  if (modeF && ((level != '1')))
    dumpInfo();
  curLab = O;
  pg.s.v2F = mapai(pg.s.v2B);
  pg.s.v2G = pg.s.v2F;                  /* A after mapai(v2B, v2F) */
  do {
    do {
      lookup = 2;
      getT();
      doStmt();
    } while (!(prev != semi));
    pg.s.isFunc = ((tokKind == tkWord)) && ((tok == end));
    if (pg.s.isFunc)
      getT();
    else
      {
        prErr(block, 14);
        skipTo(06000000000000000);
        pg.s.isFunc = tokInSet(02000000000000000);
      }
  } while (!(pg.s.isFunc));
  if (modeF && ((pg.s.v2C != O)))
    {
      putInsn('12ПА1');
      putIarg('15ПА', pg.s.v2C);
      curOff = mapia(lineNum);
      putIarg('14ПА', curOff);
      putAlign('16ПВЖЬ');
    }
  L4225(1);
  align();
  if (!pg.s.v2J)
    ГГ('Е;К;');
  pg.s.isFunc = T;
  while (labList != pg.s.v2Q)
    {
      if (!labList->def)
        {
          if (pg.s.isFunc)
            {
              rewrite();
              putstr(/*=A1*/ "В БЛОКЕ ");
              ГГ((*pg.s.a22)->nm);
              putstr(" НЕТ ВХОЖД МЕТ");
              pg.s.isFunc = F;
            }
          ГГ(sp);
          wrInt(labList->num);
        }
      labList = labList->nxt;
    }
  if (!pg.s.isFunc)
    putchar('\n');
  (*pg.s.a21) = mapia(pg.s.v2G);
}
void programme(unsigned *a21, struct ident **a22)
{
  struct psave sv;
  int nest;
  unsigned a210;
  struct ident *a220;
  nest = level > '1';            /* for a C function: keep the caller's */
  if (nest)
    sv = pg.s;
  a210 = *a21;
  pg.s.a21 = &a210;
  a220 = *a22;
  pg.s.a22 = &a220;
  pgbody();
  if (nest)
    pg.s = sv;
  *a21 = a210;
  *a22 = a220;
}
int time(void)
{
  int rsl;
  asm("Э0634=,ПБВЫХ=,");                /* the time, returned in A */
  return rsl;
}
int main()
{
  ich = getchar();                /* input@ */
  elapsed = time();
  asm("ЗЧ75776=,");                     /* A is still elapsed */
  tok = sp;
  dummyId = (struct ident *)malloc(8);
  dummyId->trace = F;
  puts(" ПАСКАЛЬ-АВТОКОД 9.(17.05.88)");
  programme(&tok, &curId);
  if (errSeen)
    fatal(5);
  if (modeeL)
    {
      tok = 'ЛЕНТЯЙ';
      asm("ЗЧ75777=,");                  /* A is still tok */
      elapsed = time();
      asm("ЗЧ75775=,");                  /* A is still elapsed */
    }
  putstr(/*=A0*/ "Н;66005,Е;!\1400000000");
  tok = mapia(poolIdx + 1);
  asm("ПБZ0=,");                        /* A is still tok */
}
