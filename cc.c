/*=K9*/
/* cc.c: СИ in C, made from cc.pas by tools/p2c.py and tools/ccfix.py */

enum {
  spaces = '      ',
  sp = ' ',
  asg = '\200',
  T = 1,
  F = 0,
  O = '0',
  all1 = 07777777777777777,
  label = 'label',
  kfor = 'for',
  kwhile = 'while',
  kdo = 'do',
  kif = 'if',
  kelse = 'else',
  kgoto = 'goto',
  in = 'in',
  kcase = 'case',
  end = 'end',
  kregis = 'regist',
  kint = 'int',
  kchar = 'char',
  kvoid = 'void',
  kstruc = 'struct',
  ktyped = 'typede',
  kret = 'return',
  kbreak = 'break',
  kcont = 'contin',
  kswit = 'switch',
  kdefau = 'defaul',
  ksizeo = 'sizeof',
  kenum = 'enum',
  kasm = 'asm',
  kunion = 'union',
  kunsig = 'unsign',
  kfloat = 'float',
  kdoubl = 'double',
  obrace = '\160',
  cbrace = '\161',
  oEQ = '\243',
  oNE = '\244',
  oANDL = '\245',
  oORL = '\246',
  oINC = '\247',
  oDEC = '\250',
  oSHL = '\251',
  oSHR = '\252',
  oARROW = '\253',
  oASG = '\254',
  eofc = '\172',
  dquote = '\134',
  escc = '\125',
  excl = '\133',
  amp = '\121',
  bar = '\120',
  caret = '\115',
  tilde = '\123',
  percnt = '\126',
  termc = '\377',
  undsc = '_',
  hatch = '#',
  chn = 'n',
  chL = 'L',
  chA = 'A',
  chK = 'K',
  chP = 'P',
  qmark = '\136',
  icomma = /*=A0*/ ',',
  icolon = ':',
  ieq = '=',
  asn = 'СД',
  vm = 'ВМ',
  yta = 'МР',
  xts = 'СМ',
  mv = 'МВ',
  utm = 'СА',
  aox = 'ЛС',
  wtc = 'ИК',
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
  bp = '10',
  bputc = '10ИА',
  istar = '*',
  rtMk = '*R',
  auANY = 0,
  auINT = 1,
  auSETINT = 2,
  auFL = 3,
  auSETFL = 4,
  vaF = 64,
  cType = 0,
  cConst = 1,
  cVar = 2,
  cFun = 3,
  cField = 4,
  kSc = 0,
  kRng = 1,
  kPtr = 2,
  kSet = 3,
  kArr = 4,
  kRec = 5,
  kFile = 6,
  kAlias = 7,
  kFun = 8,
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
  block = /*=A1*/ 'БЛОК',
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
  qu = '\'',
  chE = 'E',
  chX = 'X',
  chB = 'B',
  chC = 'C',
  chD = 'D',
  chF = 'F',
  comma = ',',
  cparen = ')',
  obrack = '[',
  cbrack = ']',
  sLEX = 'ЛЕКС',
  sSIN = 'СИНТ',
  sOPIS = 'ОПИС',
  sVYR = 'ВЫР',
  sOPER = 'ОПЕР',
  sVYZ = 'ВЫЗОВ',
  oneЖ1 = /*=A0*/ '13',
  zero = '12',
  e48 = 04000000000000000,
  imod = 'MOD',
  fLD = 3,
  fTRUNC = 4,
  fNEG = 6,
  fAU23 = 15,
  fORZ64 = 16,
  fIMUL = 17,
  fTOREAL = 18,
  fPSH = 19,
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
  c2iM = 'ЛЧ',
  cLAB = 0,
  cGOTO = 1,
  call16 = 12,
  cCOPY = 14,
  mask = '070000',
  max = 1000000000000,
  ENDENUM
};
struct word {
  union {
    struct {
      unsigned a;
    };
    struct {
      int b;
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
    };
    struct {
      unsigned eoff;
      struct ident *ety;
      struct ident *nxtelt;
    };
    struct {
      struct ident *fld5;
      struct ident *fld6;
      struct ident *fld7;
      struct ident *fld8;
    };
    struct {
      struct ident *fty;
      struct ident *alist;
      unsigned lbl;
      unsigned orignm;
      int args;
      struct ident *chain;
      unsigned desc;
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
int ich, och;                 /* input@, output@ */
/* Pascal-autocode built-ins without a СИ counterpart */
int iabs(int x) { if (x < 0) return -x; return x; }
/* pck/unpck: six word-per-character elements <-> a word, first in the high byte */
unsigned pck(int *v) { unsigned w; w = v[0]; w = w << 8 | v[1]; w = w << 8 | v[2]; w = w << 8 | v[3]; w = w << 8 | v[4]; return w << 8 | v[5]; }
void unpck(int *v, int w) { int k; for (k = 5; k >= 0; k--) { v[k] = w & 0377; w = w >> 8; } }
int errcnt;
int maxerr;
int nLex;
int lineNum;
int hash;
int ival;
int poolIdx;
int strLen;
int poolStart;
int poolAddr;
int modeK;
int reqAU;
int curAU;
int modeP;
unsigned XTA;
unsigned tok;
unsigned level;
unsigned curOff;
unsigned curLab;
unsigned basReg;
unsigned brkLab;
unsigned contLab;
int contU;
int endl;
int seqGOST;
int seqITM;
int prev;
int asgOp;
int tokKind;
int lookup;
struct word cv;
int ppDone;
unsigned fileNm;
int sjUse;
int ljUse;
int rtUse;
double rval;
int ptrN;
struct ident *ptrB[48];
struct ident *ptrT[48];
int pinN;
int pinR;
int pinB;
struct ident *pinV[12];
struct ident *lastVar;
int lastInit;
struct ident *scopeM;
unsigned holdM;
unsigned holdA;
unsigned stM;
unsigned stA;
unsigned prevOp;
unsigned folOp;
int stLog;
int fnN;
int curFn;
unsigned fnL[300];
int fnF[300];
int pinMx;
int svU[6][4];
struct ident *regP[3];
int regPN;
int known;
int leftInsn;
int errSeen;
int modeC;
int modeL;
int modeM;
int silent;
int modeX;
struct ident *curId;
struct ident *fwdProcList;
struct ident *curRec;
struct ident *ptrType;
struct ident *setType;
struct ident *boolType;
struct ident *intType;
struct ident *realType;
struct ident *charType;
struct ident *alfaType;
struct ident *mainId;
struct inst *gInit;
int bytes;
int ivUns;
int litEnc;
int labN;
int labB;
unsigned labNm[32];
unsigned labA[32];
int labD[32];
unsigned exitLab;
int heapUse;
unsigned inv6;
unsigned c48;
unsigned cM48;
unsigned c377;
unsigned cHi;
unsigned rets[6][6];
unsigned extras[17];
struct ident *idTable[128];
struct ident *idTabA[128];
int pool[4096];
struct typchain *tchain;
int elapsed;
void wrInt(int i)
{
  printi(i);
}
void fatal(int i)
{
  rewrite();
  if (i == 0)
    putstr(/*=A1*/ "ВСТРЕТИЛСЯ КОНЕЦ ФАЙЛА");
  else
    printf("ОБНАРУЖЕНО %d ОШИБ.", errcnt);
  putchar('\n');
  asm("ПБ76002=,");                      /* back to ПУЛЬТ */
}
void wVyx(int i)
{
  ГГ(/*=A0*/ 'ВЫХ');
  if (i != 2)
    printi(i);
}
void wZ(int i, int k)
{
  int j;
  printf("Z\126\077:РА3=ВИ13,Z\126\077U:17ПИ13=ВМ16,ВМ\126\077", i * 10 + k, i * 10 + k, i);
  for (j = 1; j <= k + 3; j++)
    {
      if ((j & 1))
        putchar('=');
      else
        putchar(',');
      if (j <= k)
        printf("ВМ\126\077", i + j);
      else
        if (j == k + 1)
          printf("13ЗЧ\126\077", k + 2);
        else
          if (j == k + 2)
            printf("13ПИ\126\077", i);
          else
            ГГ('14ПБ');
    }
  if ((k & 1))
    ГГ('=,');
  else
    putchar(',');
}
void P3330(void)
{
  int i;
  int j;
  int k;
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
  /* Routine entry helpers Z20..Z73, for the levels and k in use: the */
  /* frame gets the caller's M13, the return address and the old Mi (restored */
  /* by ВЫХi, so that callers keep their display registers), then Mi := the */
  /* frame */
  for (i = 2; i <= 7; i++)
    for (k = 0; k <= 3; k++)
      if (svU[i - 2][k])
        wZ(i, k);
  /* the СИ runtime (doc/runtime.md): the archive file СИАДС, runs of words */
  /* (tools/mkrt.py), read into page 34 by СБОЙ's loader 76006 (77770 the */
  /* archive's name from НАБЛ, 77771 the file's, 77772 the address, 77774 0: */
  /* load), then copied into page 36 (through М11, М12, М15: М14 is Z1's */
  /* link) by Э75, which stores a word as an instruction (a word stored by ЗЧ */
  /* is a number, and dispak stops at its execution, АВОСТ 024, as the */
  /* machine did); RI reads page 34 again. Not found: 76006's message, and */
  /* back to ПУЛЬТ. ZRN and ZRA are read through ИА: in a large program */
  /* they lie past 07777, which a short address cannot reach */
  if (rtUse)
    {
      putstr("Z1:РА3=СЧ5,УИ1=1ПИ17,1ПИ13=3ПВZR,15ПВRI=,СЧ=1ЗЧLI,14ПИ16=ПБRО,ZR:ИА57770=СЧ,ЗЧ77770=ИАZRN,СЧ=ЗЧ77771,ИАZRA=СЧ,ЗЧ77772=СЧ,ЗЧ77773=ЗЧ77774,11ПВ76006=,ПБZRF=,15ПА70000=,ZR1:15СЧ=У0ZR3,УИ11=СД130,УИ12=15СА1,ZR2:15СЧ=11Э075,11СА1=15СА1,12КЦZR2=ПБZR1,ZR3:3ПБ=,ZRF:1ПИ15=16ПВ76005,ПБ76002=,С;ZRN:1422404011030417,ZRA:70000,К;");
    }
  else
    putstr("Z1:РА3=СЧ5,УИ1=1ПИ17,1ПИ13=15ПВRI,СЧ=1ЗЧLI,14ПИ16=ПБRО,");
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
void programme(unsigned *a21, struct ident **a22)
{
  struct ident *obj1;
  struct ident *obj2;
  struct expr e1;
  struct expr e2;
  unsigned v26;
  unsigned v27;
  unsigned v28;
  unsigned v2B;
  unsigned v2V;
  unsigned v2T;
  int v2D;
  int lb0;
  int lb1;
  int v2J;
  struct ident *v2L;
  struct ident *v25;
  int hiB;
  int dSeen;
  int protoD;
  int caseN;
  int swBase;
  unsigned swDef;
  unsigned caseL[200];
  int caseK[200];
  int gsN;
  unsigned gsD[32];
  unsigned gsS[32];
  struct ident *gsT[32];
  void flush(void);
  void cmd(int a31, unsigned a32);
  void doExpr(struct expr *e);
  void commaExpr(struct expr *e);
  void binop(int op, struct expr *e, struct expr *r);
  void mkSig(struct ident *rt, struct ident **s);
  void toInt(struct expr *e);
  void incdec(struct expr *e, int inc, int post);
  void unary(struct expr *e);
  void decl(void);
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
    asm("3СЧ11=РА3,3АД12=3АС10,ЦС13=ПБВЫХ3,");
    return rsl;
  }
  void alfAdd(unsigned *ret, int val)
  {
    int i;
    i = mapai((*ret));
    (*ret) = mapia(val + i);
  }
  /* the separator after an instruction: = after a left half, , after a
     right one; a constant in each branch, so that putchar needs no '\n' test
     at run time */
  void putSep(void)
  {
    prevOp = curLab = O;
    if (leftInsn) {
      leftInsn = 0;
      putchar(ieq);
    } else {
      leftInsn = 1;
      putchar(icomma);
    }
  }
  void putInsn(unsigned a31)
  {
    flush();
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
    flush();
    { ГГ(a31); ГГ(a32); }
    putSep();
  }
  void align(void)
  {
    if (!leftInsn)
      {
        putchar(icomma);
        leftInsn = !leftInsn;
      }
  }
  void putAlign(unsigned a31)
  {
    flush();
    ГГ(a31);
    putSep();
    align();
  }
  void flush(void)
  {
    unsigned a;
    if (holdA != O)
      {
        a = holdA;
        holdA = O;
        { ГГ(holdM); ГГ(vjm); }
        putAlign(a);
      }
  }
  void hold(unsigned m, unsigned a)
  {
    flush();
    holdM = m;
    holdA = a;
    curAU = 1;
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
    flush();
    prevOp = O;
    align();
    ГГ(a31);
    putchar(icolon);
    setAUInt();
    curLab = a31;
  }
  void dump(register struct inst *K)
  {
    unsigned T;
    unsigned fol;
    unsigned pv;
    struct inst *N;
    struct inst *P;
    int pl;
   q:
    if (K == 0)
      return;
   qX: ;
    fol = folOp;
    /* what follows K (O: not known) */
    flush();
    /* a push, then ВИ after ИА/ИК/ПА that leave A and the stack alone (not */
    /* through М17, in stack mode with address 0): ВМ */
    /* (ITS) pushes and loads at once, as ccom's ita -> its */
    if (K->op == ita)
      {
        P = K;
        N = K->nxt;
       skip:
        while (N != 0)
          if ((((((N->op == utc)) || ((N->op == wtc))) || ((N->op == vtm)))) && ((N->m != '17')))
            {
              P = N;
              N = N->nxt;
              /* 17 ИК would pop the push */
            }
          else
            goto skipX;
       skipX: ;
        if (N != 0)
          if ((((N->op == atx)) && ((N->m == '17'))) && ((N->a == O)))
            {
              K->op = vm;
              P->nxt = N->nxt;
            }
      }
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
        folOp = K->op;
        dump(K->nxt);
      }
    /* 4017 */
    folOp = O;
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
    if (K->m == c2iM)
      {
        /* The jump lands on a left-half load of the false value; on the */
        /* fall-through ИА (in the right half before it) moves the load to the */
        /* other constant: no ПБ, one label. */
        T = K->a;
        if (T == O)
          {
            T = tnl();
            if (basReg != O)
              ГГ(basReg);
            putIarg(K->op, T);
          }
        setAUInt();
        if (leftInsn)
          putInsn(utc);
        if (K->op == '1')
          putIarg(utc, '-1');
        else
          putIarg(utc, '1');
        metka(T);
        if (basReg != O)
          ГГ(basReg);
        if (K->op == '1')
          putIarg(XTA, oneЖ1);
        else
          putIarg(XTA, zero);
      }
    else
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
          /* a load of the cell just stored (as ccom): A holds it. Before a branch */
          /* (or an unknown next instruction) only if the omega the store kept is the */
          /* logical one the load would set */
          pv = prevOp;
          if ((((((K->op == XTA)) && ((prevOp == atx))) && ((stA != O))) && ((K->m == stM))) && ((K->a == stA)))
            if (stLog || (((((fol != O)) && ((fol != uza))) && ((fol != u1a)))))
              return;
          if (((K->op == uj)) && ((K->a != O)))
            setAUInt();
          /* a jump (?:) in integer mode */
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
              pl = 0;
            }
          else
            {
              ГГ(K->op);
              if (K->a != O)
                ГГ(K->a);
              pl = 1;
            }
          putSep();
          if (pl)
            {
              prevOp = K->op;
              if (K->op == atx)
                {
                  stA = O;
                  /* not after an ИА/ИК, nor to the stack */
                  if (((((K->m != '17')) && ((pv != O))) && ((pv != utc))) && ((pv != wtc)))
                    {
                      stM = K->m;
                      stA = K->a;
                      stLog = (((((((pv == XTA)) || ((pv == xts))) || ((pv == aax))) || ((pv == aex))) || ((pv == aox))) || ((pv == asn))) || ((pv == ita));
                    }
                }
            }
          if (((K->op == vjm)) || ((K->op == 'Э050')))
            align();
        }
  }
  void prErr(unsigned a31, int a32)
  {
    if (silent)
      return;
    rewrite();
    /* drop the autocode, keep the messages */
    /* error messages */
    { ГГ(/*=A1*/ '***ОШ.'); ГГ(a31); ГГ('='); }
    wrInt(a32);
    ГГ(' СТР.=');
    wrInt(lineNum);
    if (fileNm != O)
      { ГГ('.ФАЙЛ='); ГГ(fileNm); }
    ГГ('.NLЕХ=');
    wrInt(nLex);
    { ГГ('.ИД='); ГГ(tok); ГГ('.СИМ='); ГГ(prev); }
    puts(".КОНТЕКСТ");
    asm("16ПВСТХТ=,");                    /* АДСИС: the source context */
    errSeen = T;
    errcnt = errcnt + 1;
    if (errcnt > maxerr)
      fatal(1);
  }
  void error(unsigned a31, int a32)
  {
    silent = F;
    prErr(a31, a32);
    fatal(1);
  }
  void sysErr(int n)
  {
    error('SУS', n);
  }
  unsigned pfx(unsigned c, unsigned a)
  {
    unsigned rsl;
    struct word x;
    struct word y;
    struct word z;
    int k;
    x.a = a;
    y.a = a;
    z.a = c;
    k = 0;
    while (y.i != 0)
      {
        y.i = (unsigned)y.i >> 8;
        k = k + 8;
      }
    z.i = (unsigned)z.i << k;
    x.i = x.i | z.i;
    rsl = x.a;
    return rsl;
  }
  unsigned exitL(void)
  {
    unsigned rsl;
    if (level == /*=A0*/ '1')
      {
        if (v2V != O)
          rsl = 'ЕF';
        else
          rsl = 'Е';
      }
    else
      rsl = pfx('X', fnL[curFn - 1]);
    /* ВЫХi or ВЫХiSk, chosen at the end */
    return rsl;
  }
  void L4225(int a31)
  {
    unsigned v31;
    struct ident *v32;
    int na;
    if (a31 == 1)
      {
        /* the exit sets РА3 itself */
        curAU = 1;
        if (!modeX)
          {
            cmd(cGOTO, exitL());
            return;
          }
        if (prevOp == uj)
          return;
        flush();
        /* modeX: an absolute ПБ, as before */
        { ГГ(uj); ГГ(exitL()); }
        putSep();
        prevOp = uj;
        return;
      }
    flush();
    prevOp = O;
    curLab = O;
    switch (a31) {
    case 0:
      {
        v32 = (*a22);
        align();
        if (level != '1')
          {
            a31 = mapai(level);
            extras[a31 - 1] = utc;
          }
        if (!v2J)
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
        a31 = 6;
        /* [0..2] links, [3..5] saved registers, then the parameters */
        v31 = a31;
        na = v32->args;
        /* the named ones, if it has ... */
        if (na >= vaF)
          na = na - vaF;
        if (na > 1)
          v31 = mapia(-(a31 + na));
        /* the level-1 body takes no parameters and enters through Z1; a C function */
        /* through Z<label>, which the end makes Zik or, once its arguments have */
        /* set the frame, ZikU, the second word of Zik */
        if (level == '1')
          v31 = 'Z1';
        else
          {
            fnN = fnN + 1;
            curFn = fnN;
            fnL[fnN - 1] = v32->orignm;
            a31 = mapai(level);
            fnF[fnN - 1] = a31 * 8;
            if (na == 1)
              {
                { ГГ('17ЗЧ'); ГГ(v31); }
                putSep();
              }
            else
              if (na > 1)
                {
                  fnF[fnN - 1] = fnF[fnN - 1] + 4;
                  ГГ('ВМ13');
                  putSep();
                  { ГГ('17СА'); ГГ(v31); }
                  putSep();
                  ГГ('РА3');
                  putSep();
                }
            v31 = pfx('Z', v32->orignm);
          }
        ГГ('14ПВ');
        putAlign(v31);
        v31 = МАРЯГА(v32->nm);
        { ГГ('`'); ГГ(v31); ГГ('`17СА'); ГГ(v32->lbl); }
        curAU = 1;
        a31 = pinB + 1;
        /* the register formals (funDef) */
        while (a31 <= pinN)
          {
            putSep();
            { ГГ(level); ГГ(XTA); ГГ(pinV[a31 - 1]->off); }
            v31 = mapia(pinV[a31 - 1]->bas);
            putSep();
            { ГГ('УИ'); ГГ(v31); }
            a31 = a31 + 1;
          }
      }
      break;
    }
    putSep();
  }
  void cmd(int a31, unsigned a32)
  {
    unsigned v31;
    /* R ПВ f; ПБ T: R ПА T; ПБ f, but not under modeX (base-relative code */
    /* for separate compilation), where T needs the base in M10 and f may not */
    if ((((a31 == cGOTO)) && ((holdA != O))) && (!modeX))
      {
        { ГГ(holdM); ГГ(vtm); ГГ(a32); }
        putSep();
        a32 = holdA;
        holdA = O;
        /* curAU is 1 after hold */
      }
    else
      {
        if (((a31 == cGOTO)) && ((prevOp == uj)))
          return;
        /* after a jump: unreachable */
        flush();
      }
    if (a31 == cLAB)
      prevOp = O;
    if (modeX)
      if ((a31 < 4))
        if ((a31 != 0))
          ГГ(bp);
      else if ((((a31 == 11)) || ((a31 == 10))) || ((a31 == 8)))
        putInsn(bputc);
    switch (a31) {
    case cLAB:
      {
        setAUInt();
        /* falling in, as jumping in: integer mode */
        align();
        ГГ(a32);
        putchar(icolon);
        curLab = a32;
        return;
      }
      break;
    case cGOTO:
      {
        setAUInt();
        /* every jump leaves in integer mode */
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
    if (a31 == cGOTO)
      prevOp = uj;
  }
  void P4511(int a31, unsigned a32, unsigned a33)
  {
    flush();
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
        hold('14', 'ГТ');
      }
    else
      { ГГ('Э;'); ГГ(a32); ГГ(icolon); ГГ(a33); ГГ(',К;'); }
  }
  void init(void)
  {
    int i;
    int j;
    struct ident *p;
    void preDecl(unsigned a41, struct ident **a42)
    {
      int v41;
      struct ident *v42;
      v42 = (struct ident *)malloc(9);
      /* predeclared objects are made of same size 9 */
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
    void rtFun(unsigned name, unsigned lab, int n, struct ident *t)
    {
      struct ident *p;
      p = (struct ident *)malloc(11);
      i = mapai((name & '177'));
      {
        register struct ident *rp = p;
        rp->nm = name;
        rp->lev = '1';
        rp->nxt = idTable[i];
        rp->bas = 0;
        rp->cl = cFun;
        rp->sz = t;
        rp->k = 0;
        rp->lo = rtMk;
        rp->hi = lab;
        rp->args = n;
        rp->chain = 0;
      }
      idTable[i] = p;
    }
    void declStFun(unsigned name)
    {
      struct ident *p;
      p = (struct ident *)malloc(6);
      i = mapai((name & '177'));
      {
        register struct ident *rp = p;
        rp->nm = name;
        rp->lev = 0;
        rp->nxt = idTable[i];
        rp->cl = cFun;
        rp->sz = curId;
      }
      p->bas = ival;
      ival = ival + 1;
      idTable[i] = p;
    }
    /* init */
    i = 0;
    while (i <= 127)
      {
        idTable[i] = 0;
        idTabA[i] = 0;
        i = i + 1;
      }
    lineNum = 1;
    level = lineNum;
    leftInsn = T;
    modeM = T;
    curAU = 1;
    reqAU = 0;
    lookup = 0;
    nLex = 0;
    ppDone = F;
    fileNm = O;
    errSeen = F;
    silent = F;
    modeX = F;
    modeC = F;
    modeL = F;
    litEnc = 1;
    labN = 0;
    labB = 0;
    ptrN = 0;
    holdA = O;
    prevOp = O;
    fnN = 0;
    curFn = 0;
    pinMx = 0;
    folOp = O;
    exitLab = O;
    heapUse = F;
    sjUse = F;
    ljUse = F;
    rtUse = F;
    pinN = 0;
    pinR = 0;
    pinB = 0;
    basReg = O;
    brkLab = O;
    contLab = O;
    contU = 0;
    XTA = xxta;
    endl = 0175;
    modeK = 100;
    modeP = -1;
    poolStart = (int)&pool[9 - 1];
    poolAddr = poolStart - 9;
    tchain = 0;
    curRec = 0;
    gInit = 0;
    mainId = 0;
    bytes = F;
    alfaType = 0;
    realType = 0;
    setType = 0;
    errcnt = 0;
    maxerr = 10;
    pool[9 - 1] = 064000;                 /* Pascal's NIL, for the generated code */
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
    for (i = 2; i <= 7; i++)
      for (j = 0; j <= 3; j++)
        svU[i - 2][j] = 0;
    i = 3;
    while (i <= 8)
      {
        j = 1;
        while (j <= i - 2)
          {
            rets[i - 3][j - 1] = O;
            j = j + 1;
          }
        i = i + 1;
      }
    preDecl(O, &boolType);
    preDecl(O, &intType);
    preDecl(O, &alfaType);
    /* unsigned: a whole word */
    preDecl(O, &realType);
    /* float and double */
    preDecl(O, &charType);
    preDecl(O, &ptrType);
    ptrType->k = kPtr;
    fwdProcList = intType;
    /* sentinel: no prototype pending */
    curId = 0;
    ival = 0;
    declStFun('putcha');
    /* 0 */
    declStFun('printi');
    /* 1 */
    declStFun('puts');
    /* 2 */
    declStFun('putstr');
    /* 3, statements */
    declStFun('ГГ');
    /* 4 */
    declStFun('rewrit');
    /* 5 */
    declStFun('releas');
    /* 6 */
    declStFun('exit');
    /* 7 */
    declStFun('getcha');
    /* 8, values */
    declStFun('malloc');
    /* 9 */
    declStFun('mark');
    /* 10 */
    declStFun('tnl');
    /* 11 */
    declStFun('МАРГА');
    /* 12 */
    declStFun('МАРЯГА');
    /* 13 */
    declStFun('mapia');
    /* 14 */
    declStFun('mapai');
    /* 15 */
    declStFun('tnlset');
    /* 16, a statement: SL, the label prefix */
    declStFun('setjmp');
    /* 17, a value: SJ */
    declStFun('longjm');
    /* 18, a statement: LJ */
    declStFun('va_sta');
    /* 19, va_start(ap, last), a statement */
    declStFun('va_arg');
    /* 20, va_arg(ap, T), a value */
    declStFun('va_end');
    /* 21, a statement that does nothing */
    p = (struct ident *)malloc(7);
    /* va_list: a pointer */
    i = mapai(('va_lis' & '177'));
    {
      register struct ident *rp = p;
      rp->nm = 'va_lis';
      rp->lev = 0;
      rp->nxt = idTable[i];
      rp->bas = ptrType;
      rp->cl = cType;
      rp->sz = 1;
      rp->k = kAlias;
    }
    idTable[i] = p;
    /* the СИ runtime's functions (siads.itm): file-level functions whose labels */
    /* are its vector entries, with rtMk for lbl; FILE is an int, EOF -1 */
    rtFun('printf', /*=A0*/ 'РRNТF', 1 + vaF, intType);
    rtFun(/*=A1*/ 'fprint', /*=A0*/ 'FРRNТ', 2 + vaF, intType);
    rtFun(/*=A1*/ 'fopen', /*=A0*/ 'FОРЕN', 2, ptrType);
    rtFun(/*=A1*/ 'fclose', /*=A0*/ 'FСLОS', 1, intType);
    rtFun(/*=A1*/ 'getc', /*=A0*/ 'GЕТС', 1, intType);
    rtFun(/*=A1*/ 'fgetc', /*=A0*/ 'GЕТС', 1, intType);
    rtFun(/*=A1*/ 'putc', /*=A0*/ 'РUТС', 2, intType);
    rtFun(/*=A1*/ 'fputc', /*=A0*/ 'РUТС', 2, intType);
    p = (struct ident *)malloc(7);
    i = mapai((/*=A1*/ 'FILE' & '177'));
    {
      register struct ident *rp = p;
      rp->nm = 'FILE';
      rp->lev = 0;
      rp->nxt = idTable[i];
      rp->bas = intType;
      rp->cl = cType;
      rp->sz = 1;
      rp->k = kAlias;
    }
    idTable[i] = p;
    poolIdx = poolIdx + 1;
    /* EOF: an enum constant */
    pool[poolIdx - 1] = -1;
    p = (struct ident *)malloc(6);
    i = mapai(('EOF' & '177'));
    {
      register struct ident *rp = p;
      rp->nm = 'EOF';
      rp->lev = 0;
      rp->nxt = idTable[i];
      rp->bas = 0;
      rp->cl = cConst;
    }
    p->eoff = mapia(poolIdx);
    idTable[i] = p;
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
        asm("ПОИСК:3СЧ10=5СР,У0НАШЛИ=5КЦПОИСК,НАШЛИ:ВИ5=3ЗЧ10,");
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
  int encCh(int c)
  {
    int rsl;
    if (litEnc == 0)
      c = МАРГА(c);
    rsl = c;
    return rsl;
  }
  int litCh(void)
  {
    int rsl;
    int n;
    int k;
    if (ich != escc)
      {
        rsl = encCh(ich);
        ich = getchar();
        return rsl;
      }
    ich = getchar();
    if (ich == chn)
      {
        rsl = endl;
        ich = getchar();
        return rsl;
      }
    if (ich > /*=A0*/ '7')
      {
        rsl = encCh(ich);
        ich = getchar();
        return rsl;
      }
    n = 0;
    k = 0;
    while (((ich <= '7')) && ((k < 3)))
      {
        n = n * 8 + ich;
        k = k + 1;
        ich = getchar();
      }
    if (((k == 1)) && ((n == 0)))
      n = 255;
    /* \0: the terminator */
    if (n > 255)
      prErr(sLEX, 3);
    rsl = n;
    return rsl;
  }
  void realLit(void)
  {
    int ex;
    int n;
    int neg;
    double p;
    double f;
    if (((ich != dot)) && ((ich != chE)))
      return;
    tokKind = tkReal;
    rval = ival;
    ex = 0;
    if (ich == dot)
      {
        ich = getchar();
        while (ich <= '9')
          {
            rval = 10.0 * rval + ich;
            ex = ex - 1;
            ich = getchar();
          }
      }
    if (ich == chE)
      {
        ich = getchar();
        neg = 0;
        if (ich == minus)
          {
            neg = 1;
            ich = getchar();
          }
        else
          if (ich == plus)
            ich = getchar();
        if (ich > '9')
          prErr(sLEX, 9);
        n = 0;
        while (ich <= '9')
          {
            n = 10 * n + ich;
            ich = getchar();
          }
        if (neg)
          ex = ex - n;
        else
          ex = ex + n;
      }
    if (ex != 0)
      {
        p = 1.0;
        f = 10.0;
        neg = ex < 0;
        ex = iabs(ex);
        if (ex > 19)
          {
            prErr(sLEX, 7);
            ex = 1;
          }
        do {
          if ((ex & 1))
            p = p * f;
          ex = ex / 2;
          if (ex != 0)
            f = f * f;
        } while (!(ex == 0));
        if (neg)
          rval = rval / p;
        else
          rval = rval * p;
      }
  }
  void skipB(void)
  {
    while (((ich == sp)) || ((ich > asg)))
      ich = getchar();
  }
  void second(void)
  {
    if (errSeen || ppDone)
      {
        prErr(sLEX, 10);
        fatal(1);
      }
    rewrite();
    asm("6ПА66000=10ПА56000,Э07074152=,6СЧ1706=6У11706,");   /* into the driver */
    prErr(sLEX, 10);
    fatal(1);
  }
  void getT(void)
  {
    int v31[13];
    int i;
    int k;
    int lk;
    int d;
    int b;
    int m;
    int c;
    unsigned w;
    int first;
    void scanErr(int n)
    {
      prErr(sLEX, n);
    }
    int hexDig(void)
    {
      int rsl;
      if (ich <= '9')
        rsl = ich;
      else
        if (ich == chA)
          rsl = 10;
        else
          if (ich == chB)
            rsl = 11;
          else
            if (ich == chC)
              rsl = 12;
            else
              if (ich == chD)
                rsl = 13;
              else
                if (ich == chE)
                  rsl = 14;
                else
                  if (ich == chF)
                    rsl = 15;
                  else
                    rsl = -1;
      return rsl;
    }
    /* a name: letters, digits and _, the first 6 kept; a _ before ( or ) is
       not the name's but the start of _( or _), whose code it leaves as the
       next character. _ (0132) is above the letters (040-0114), and what
       usually ends a name (space, ( ) = ;) below them, so only an end above
       0114 costs the test for _; a letter takes the two tests of the Pascal
       loop, and the goto spares it a jump */
    void getId(void)
    {
      unsigned t = O;
      int i = 1;
      for (;;) {
        if (ich >= 040) {
          if (ich <= 0114)
            goto add;
          if (ich != undsc)
            break;
          ich = getchar();
          if (ich == oparen) {
            ich = obrace;
            break;
          }
          if (ich == cparen) {
            ich = cbrace;
            break;
          }
          if (i < 7) {
            i++;
            t = (t << 8) | undsc;
          }
          continue;
        }
        if (ich >= 10)
          break;
      add:
        if (i < 7) {
          i++;
          t = (t << 8) | ich;
        }
        ich = getchar();
      }
      tok = t;
    }
    void skipCm(void)
    {
      int c;
      if (ich == eq)
        {
          ich = getchar();
          if (ich == chL)
            modeL = T;
          else
            if (ich == chA)
              {
                ich = getchar();
                if (ich > '1')
                  scanErr(8);
                else
                  litEnc = ich;
              }
            else
              if (ich == chK)
                {
                  /* /*=Kn* /: a heap of n K words */
                  ich = getchar();
                  modeK = 0;
                  while (ich <= '9')
                    {
                      modeK = modeK * 10 + ich;
                      ich = getchar();
                    }
                  if (((modeK == 0)) || ((modeK > 25)))
                    {
                      scanErr(8);
                      modeK = 100;
                    }
                }
              else
                if (ich == chP)
                  {
                    /* /*=Pn* /: tables over n entries packed */
                    ich = getchar();
                    modeP = 0;
                    while (ich <= '9')
                      {
                        modeP = modeP * 10 + ich;
                        ich = getchar();
                      }
                  }
        }
     L1:
      c = ich;
      if (c == eofc)
        fatal(0);
      ich = getchar();
      if (c == endl)
        {
          lineNum = lineNum + 1;
          nLex = 0;
        }
      else
        if (((c == star)) && ((ich == slash)))
          {
            ich = getchar();
            return;
          }
      goto L1;
    }
    void lineMk(void)
    {
      ich = getchar();
      if (ich > '9')
        second();
      ppDone = T;
      m = 0;
      fileNm = O;
      while (ich <= '9')
        {
          m = m * 10 + ich;
          ich = getchar();
        }
      lineNum = m - 1;
      /* its line end adds one */
      skipB();
      if ((ich >= 040 && ich <= 0114))
        {
          getId();
          fileNm = tok;
        }
    }
    /* getT */
    lk = lookup;
    /* lookup applies to this token only */
    lookup = 1;
   L1:
    skipB();
   L4:
    if (ich == endl)
      {
        lineNum = lineNum + 1;
        nLex = 0;
        ich = getchar();
       L5:
        skipB();
        /* a directive or a marker */
        if (ich == hatch)
          lineMk();
        /* starts its line */
        goto L4;
      }
    tokKind = tk0;
    if (ich == slash)
      {
        ich = getchar();
        if (ich == star)
          {
            ich = getchar();
            skipCm();
            goto L5;
          }
        prev = slash;
        c = slash;
        goto L2;
      }
    nLex = nLex + 1;
    if ((ich >= 040 && ich <= 0114))
      {
        getId();
        tokKind = tkWord;
        if (((((((((((((((((((((((((tok == kint)) || ((tok == kchar))) || ((tok == kvoid))) || ((tok == kstruc))) || ((tok == ktyped))) || ((tok == kif))) || ((tok == kelse))) || ((tok == kwhile))) || ((tok == kdo))) || ((tok == kfor))) || ((tok == kret))) || ((tok == kbreak))) || ((tok == kcont))) || ((tok == kswit))) || ((tok == kcase))) || ((tok == kdefau))) || ((tok == ksizeo))) || ((tok == kenum))) || ((tok == kgoto))) || ((tok == kasm))) || ((tok == kunion))) || ((tok == kunsig))) ||
            ((tok == kfloat))) || ((tok == kdoubl)))
          goto L3;
        tokKind = tkIdent;
        known = F;
        hash = mapai((tok & '000177'));
        /* a tag lives in idTable's mirror bucket, as ccom's (hash ^ 0100): no */
        /* ordinary name can meet it there, nor it one */
        if (lk == 4)
          {
            if (hash >= 64)
              hash = hash - 64;
            else
              hash = hash + 64;
            lk = 1;
          }
        switch (lk) {
        case 0:
          {
            /* definition: the current level only */
            curId = idTable[hash];
            while (curId != 0)
              {
                if (((curId->lev == level)) && ((curId >= scopeM)))
                  {
                    if (curId->nm != tok)
                      curId = curId->nxt;
                    else
                      {
                        known = T;
                        goto L3;
                      }
                  }
                else
                  goto L3;
              }
          }
          break;
        case 1:
        case 2:
          {
            curId = idTable[hash];
            while (curId != 0)
              {
                if (curId->nm != tok)
                  curId = curId->nxt;
                else
                  goto L3;
              }
          }
          break;
        case 3:
          {
            /* a field of curRec */
            curId = idTabA[hash];
            tokKind = tkField;
            while (curId != 0)
              {
                if (curId->nm != tok)
                  curId = curId->nxt;
                else
                  if (curRec == curId->nxtelt)
                    goto L3;
                  else
                    curId = curId->nxt;
              }
          }
          break;
        }
       L3:
        lookup = 1;
        prev = 254;
        return;
      }
    if (ich <= '9')
      {
        tokKind = tkInt;
        ivUns = 0;
        ival = 0;
        if (ich == '0')
          {
            /* octal, or 0x: hex; up to a whole word */
            i = 0;
            k = 0;
            /* the high and the low 24 bits */
            b = 8;
            ich = getchar();
            d = hexDig();
            if (ich == chX)
              {
                b = 16;
                ich = getchar();
                d = hexDig();
                if (d < 0)
                  scanErr(9);
              }
            m = 16777216 / b;
            while (((d >= 0)) && ((((d < 10)) || ((b == 16)))))
              {
                if (d >= b)
                  scanErr(9);
                if (i < 16777216)
                  i = i * b + (k / m);
                /* else too large already */
                k = ((k % m)) * b + d;
                ich = getchar();
                d = hexDig();
              }
            if (i >= 16777216)
              {
                scanErr(7);
                i = 0;
              }
            ivUns = i >= 131072;
            /* as ccom: bits 42-48 */
            v31[0] = i / 65536;
            v31[1] = (i / 256) % 256;
            v31[2] = i % 256;
            v31[3] = k / 65536;
            v31[4] = (k / 256) % 256;
            v31[5] = k % 256;
            cv.a = pck(&v31[0]);
            ival = cv.i;
            if (b == 8)
              realLit();
            /* 0.5: the digits were 0 */
            goto L3;
          }
        i = 10;
        do {
          if (ival > max)
            {
              scanErr(7);
              ival = 0;
            }
          ival = i * ival + ich;
          ich = getchar();
        } while (!(ich > '9'));
        realLit();
        goto L3;
      }
    if (ich == qu)
      {
        /* 'c', or up to 6 characters packed as a word like an alfa: right- */
        /* justified, with leading zero bytes; such a constant is an int */
        ich = getchar();
        i = 0;
        while ((((ich != qu)) && ((ich != endl))) && ((ich != eofc)))
          {
            c = litCh();
            if (i < 6)
              v31[i] = c;
            i = i + 1;
          }
        if ((((ich != qu)) || ((i == 0))) || ((i > 6)))
          scanErr(2);
        if (ich == qu)
          ich = getchar();
        if (i > 6)
          i = 6;
        if (i <= 1)
          {
            ival = v31[0];
            tokKind = tkChar;
          }
        else
          {
            while (i < 6)
              {
                for (k = 5; k >= 1; k--)
                  v31[k] = v31[k - 1];
                v31[0] = 0;
                i = i + 1;
              }
            cv.a = pck(&v31[0]);
            ival = cv.i;
            tokKind = tkInt;
            ivUns = 0;
          }
        goto L3;
      }
    if (ich == dquote)
      {
        /* packed 6 characters a word, then the terminator; tok = the first word */
        ich = getchar();
        tokKind = tkStr;
        strLen = 0;
        known = F;
        first = T;
        i = 0;
       loop:
        {
          if (ich == eofc)
            fatal(0);
          if (ich == dquote)
            {
              c = termc;
              known = T;
              ich = getchar();
            }
          else
            {
              c = litCh();
              strLen = strLen + 1;
            }
          v31[i] = c;
          i = i + 1;
          if (((i == 6)) || known)
            {
              while (i < 6)
                {
                  v31[i] = 0;
                  i = i + 1;
                }
              cv.a = pck(&v31[0]);
              putConst(&w, T);
              if (first)
                tok = w;
              first = F;
              i = 0;
            }
          if (!known)
            goto loop;
        }
       loopX: ;
        goto L3;
      }
    c = ich;
    prev = c;
    if (c == eofc)
      return;
    ich = getchar();
   L2:
    switch (c * 256 + ich) {
    case 2581:
    case 2837:
    case 6421:
    case 3093:
    case 22037:
    case 20757:
    case 20501:
    case 19733:
      {
        asgOp = c;
        prev = oASG;
      }
      break;
    case 7445:
      prev = 78;
      break;
    /* <= */
    case 7701:
      prev = 79;
      break;
    /* >= */
    case 7453:
    case 7710:
      {
        /* << >>, <<= >>= */
        if (c == lt)
          prev = oSHL;
        else
          prev = oSHR;
        ich = getchar();
        if (ich == eq)
          {
            asgOp = prev;
            prev = oASG;
            ich = getchar();
          }
        return;
      }
      break;
    case 5397:
      prev = oEQ;
      break;
    /* == */
    case 23317:
      prev = oneЖ1;
      break;
    /* != */
    case 2846:
      prev = oARROW;
      break;
    /* -> */
    case 2827:
      prev = oDEC;
      break;
    /* -- */
    case 2570:
      prev = oINC;
      break;
    /* ++ */
    case 20560:
      prev = oORL;
      break;
    /* || */
    case 20817:
      prev = oANDL;
      break;
    /* && */
    case 23058:
      prev = obrace;
      break;
    /* _( */
    case 23059:
      prev = cbrace;
      break;
    /* _) */
    }
    if (prev == c)
      {
        if (c == undsc)
          scanErr(1);
        return;
      }
    /* one character */
    ich = getchar();
  }
  void skipSt(void)
  {
    do {
      getT();
    } while (!(((tokKind == tk0)) && (((((prev == semi)) || ((prev == cbrace))) || ((prev == eofc))))));
    if (prev == semi)
      getT();
  }
  void need(int c)
  {
    if (((tokKind == tk0)) && ((prev == c)))
      getT();
    else
      prErr(sSIN, c);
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
  int constant(int *v)
  {
    int rsl;
    struct expr e;
    doExpr(&e);
    if (((e.ek == ekCONST)) && ((e.ty == boolType)))
      {
        (*v) = e.inv;
        rsl = T;
      }
    else
      if (((e.ek == ekCONST)) && ((e.in == 0)))
        {
          (*v) = getConst(e.off);
          rsl = T;
        }
      else
        {
          (*v) = 0;
          rsl = F;
        }
    return rsl;
  }
  int typeCheck(register struct ident *t1, register struct ident *t2)
  {
    int rsl;
    struct typchain *v31;
    struct ident *v32;
    struct ident *v33;
    void chain(void)
    {
      v31 = (struct typchain *)malloc(3);
      {
        v31->nxt = tchain;
        v31->t1 = v32;
        v31->t2 = v33;
      }
      tchain = v31;
      rsl = typeCheck(v32, v33);
    }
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
                    chain();
                  }
                else
                  {
                    t1 = mark();
                    chain();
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
  struct ident *mkPtr(struct ident *t)
  {
    struct ident *rsl;
    struct ident *p;
    int i;
    i = 1;
    while (i <= ptrN)
      {
        if (ptrB[i - 1] == t)
          {
            rsl = ptrT[i - 1];
            return rsl;
          }
        i = i + 1;
      }
    p = (struct ident *)malloc(7);
    {
      register struct ident *rp = p;
      rp->nm = 0;
      rp->lev = level;
      rp->nxt = 0;
      rp->bas = t;
      rp->cl = cType;
      rp->sz = 1;
      rp->k = kPtr;
    }
    rsl = p;
    return rsl;
  }
  void sharePtr(struct ident *t)
  {
    struct ident *p;
    if (((level == '1')) && ((ptrN < 48)))
      {
        p = mkPtr(t);
        ptrN = ptrN + 1;
        ptrB[ptrN - 1] = t;
        ptrT[ptrN - 1] = p;
      }
  }
  struct ident *mkArr(struct ident *elt, int n)
  {
    struct ident *rsl;
    struct ident *r;
    struct ident *a;
    struct word w;
    r = (struct ident *)malloc(9);
    {
      register struct ident *rp = r;
      rp->nm = 0;
      rp->lev = level;
      rp->nxt = 0;
      rp->bas = intType;
      rp->cl = cType;
      rp->sz = 1;
      rp->k = kRng;
      rp->lo = 0;
      rp->hi = n - 1;
    }
    a = (struct ident *)malloc(9);
    {
      register struct ident *rp = a;
      rp->nm = 0;
      rp->lev = level;
      rp->nxt = 0;
      rp->bas = elt;
      rp->cl = cType;
      rp->sz = 1;
      rp->k = kArr;
      rp->lo = r;
    }
    if (elt->sz == 1)
      a->eszoff = O;
    else
      {
        w.i = elt->sz;
        orExp64(&w.i, &cv.i);
        putConst(&w.a, F);
        a->eszoff = w.a;
      }
    a->sz = elt->sz * n;
    if (elt == charType)
      a->sz = ((n + 5)) / 6;
    /* packed, six a word */
    rsl = a;
    return rsl;
  }
  int isSpec(void)
  {
    int rsl;
    rsl = ((((tokKind == tkWord)) && (((((((((((tok == kint)) || ((tok == kchar))) || ((tok == kvoid))) || ((tok == kstruc))) || ((tok == kenum))) || ((tok == kunion))) || ((tok == kunsig))) || ((tok == kfloat))) || ((tok == kdoubl)))))) || (((((tokKind == tkIdent)) && ((curId != 0))) && ((curId->cl == cType))));
    return rsl;
  }
  struct ident *mkFunT(struct ident *sig)
  {
    struct ident *rsl;
    struct ident *t;
    t = (struct ident *)malloc(7);
    {
      register struct ident *rp = t;
      rp->nm = 0;
      rp->lev = level;
      rp->nxt = 0;
      rp->bas = sig;
      rp->cl = cType;
      rp->sz = 1;
      rp->k = kFun;
    }
    rsl = t;
    return rsl;
  }
  int isFunP(struct ident *t)
  {
    int rsl;
    rsl = 0;
    if (t != 0)
      if (t->k == kPtr)
        if (t->bas != 0)
          rsl = t->bas->k == kFun;
    return rsl;
  }
  void declr(struct ident *base, unsigned *nm, struct ident **t, int *h, struct ident **old)
  {
    int d[8];
    int n;
    int np;
    int par;
    struct ident *sig;
    (*t) = base;
    while (((tokKind == tk0)) && ((prev == star)))
      {
        (*t) = mkPtr((*t));
        lookup = 0;
        getT();
      }
    np = 0;
    par = ((tokKind == tk0)) && ((prev == oparen));
    if (par)
      {
        lookup = 0;
        getT();
        while (((tokKind == tk0)) && ((prev == star)))
          {
            np = np + 1;
            lookup = 0;
            getT();
          }
      }
    (*nm) = O;
    (*h) = 0;
    (*old) = 0;
    if (tokKind == tkIdent)
      {
        (*nm) = tok;
        (*h) = hash;
        if (known)
          (*old) = curId;
        getT();
      }
    n = 0;
    while (((tokKind == tk0)) && ((prev == obrack)))
      {
        getT();
        if (n == 8)
          prErr(sOPIS, 4);
        else
          if (((tokKind == tk0)) && ((prev == cbrack)))
            {
              n = n + 1;
              d[n - 1] = 0;
            }
          else
            {
              n = n + 1;
              if (!(constant(&d[n - 1])))
                prErr(sOPIS, 4);
            }
        need(cbrack);
      }
    if (par)
      {
        need(cparen);
        /* (name)(...) is the function name itself */
        if ((((np > 0)) && ((tokKind == tk0))) && ((prev == oparen)))
          {
            mkSig((*t), &sig);
            (*t) = mkFunT(sig);
          }
        while (np > 0)
          {
            (*t) = mkPtr((*t));
            np = np - 1;
          }
      }
    while (n > 0)
      {
        (*t) = mkArr((*t), d[n - 1]);
        n = n - 1;
      }
  }
  void spec(struct ident **t)
  {
    struct ident *r;
    struct ident *f;
    struct ident *ft;
    struct ident *ft2;
    struct ident *old;
    struct ident *g;
    struct ident *bt;
    unsigned nm;
    unsigned fn;
    int sz;
    int h;
    int bs;
    int i;
    int bl;
    int bw;
    int k;
    int more;
    int un;
    int brace;
    void readTg(void)
    {
      lookup = 4;
      getT();
      nm = O;
      h = 0;
      r = 0;
      if (tokKind == tkIdent)
        {
          nm = tok;
          h = hash;
          r = curId;
          lookup = 0;
          getT();
        }
      brace = ((tokKind == tk0)) && ((prev == obrace));
      if ((!brace) && ((nm == O)))
        prErr(sOPIS, 5);
      if (brace && ((r != 0)))
        if (((r->lev != level)) || (!((r >= scopeM))))
          r = 0;
    }
    /* spec */
    if (tokKind == tkIdent)
      {
        if (isSpec())
          (*t) = curId->bas;
        else
          {
            prErr(sOPIS, 6);
            (*t) = intType;
          }
      }
    else
      if (tok == kint)
        (*t) = intType;
      else
        if (((tok == kfloat)) || ((tok == kdoubl)))
          (*t) = realType;
        else
          if (tok == kunsig)
            {
              /* unsigned [int] */
              (*t) = alfaType;
              lookup = 0;
              getT();
              if (((tokKind != tkWord)) || ((tok != kint)))
                return;
            }
          else
            if (tok == kchar)
              (*t) = charType;
            else
              if (tok == kvoid)
                (*t) = 0;
              else
                if (tok == kenum)
                  {
                    /* enum [tag] [_( name [= c], ... _)]: int */
                    readTg();
                    (*t) = intType;
                    if (!brace)
                      {
                        if (r != 0)
                          {
                            if (r->k == kRec)
                              (*t) = r;
                          }
                        else
                          if (nm != O)
                            prErr(sOPIS, 6);
                        return;
                      }
                    if (r != 0)
                      prErr(sOPIS, 1);
                    else
                      if (nm != O)
                        {
                          /* the tag is another name of int */
                          r = (struct ident *)malloc(7);
                          {
                            register struct ident *rp = r;
                            rp->nm = nm;
                            rp->lev = level;
                            rp->nxt = idTable[h];
                            rp->bas = intType;
                            rp->cl = cType;
                            rp->sz = 1;
                            rp->k = kAlias;
                          }
                          idTable[h] = r;
                        }
                    sz = 0;
                    lookup = 0;
                    getT();
                    while (tokKind == tkIdent)
                      {
                        if (known)
                          prErr(sOPIS, 1);
                        nm = tok;
                        h = hash;
                        getT();
                        if (((tokKind == tk0)) && ((prev == eq)))
                          {
                            getT();
                            if (!constant(&sz))
                              prErr(sOPIS, 11);
                          }
                        r = (struct ident *)malloc(6);
                        /* 6 words: eoff is the first */
                        {
                          register struct ident *rp = r;
                          rp->nm = nm;
                          rp->lev = level;
                          rp->nxt = idTable[h];
                          rp->bas = 0;
                          rp->cl = cConst;
                        }
                        idTable[h] = r;
                        cv.i = sz;
                        putConst(&nm, 0);
                        r->eoff = nm;
                        sz = sz + 1;
                        if (((tokKind == tk0)) && ((prev == comma)))
                          {
                            lookup = 0;
                            getT();
                          }
                      }
                    if (((tokKind != tk0)) || ((prev != cbrace)))
                      prErr(sSIN, cbrace);
                  }
                else
                  {
                    /* struct|union [tag] [_( fields _)] */
                    un = tok == kunion;
                    readTg();
                    if (brace)
                      {
                        /* a tag used before in this scope (sz = -1) is completed in place */
                        if (r != 0)
                          if (((r->k != kRec)) || ((r->sz != -1)))
                            {
                              prErr(sOPIS, 1);
                              r = 0;
                              nm = O;
                            }
                        if (r == 0)
                          {
                            r = (struct ident *)malloc(7);
                            if (nm == O)
                              {
                                register struct ident *rp = r;
                                rp->nm = nm;
                                rp->lev = level;
                                rp->nxt = 0;
                                rp->bas = 0;
                                rp->cl = cType;
                                rp->sz = 0;
                                rp->k = kRec;
                              }
                            else
                              {
                                {
                                  register struct ident *rp = r;
                                  rp->nm = nm;
                                  rp->lev = level;
                                  rp->nxt = idTable[h];
                                  rp->bas = 0;
                                  rp->cl = cType;
                                  rp->sz = 0;
                                  rp->k = kRec;
                                }
                                idTable[h] = r;
                              }
                            sharePtr(r);
                          }
                        sz = 0;
                        bl = 0;
                        /* bits left in the word of bit fields */
                        getT();
                        while (((tokKind != tk0)) || ((((prev != cbrace)) && ((prev != eofc)))))
                          {
                            spec(&ft);
                            do {
                              if (((tokKind == tk0)) && ((prev == colon)))
                                {
                                  fn = O;
                                  ft2 = ft;
                                }
                              else
                                declr(ft, &fn, &ft2, &h, &old);
                              if (ft2 == 0)
                                {
                                  prErr(sOPIS, 2);
                                  ft2 = intType;
                                }
                              if (((tokKind == tk0)) && ((prev == colon)))
                                {
                                  /* a bit field, as pas2c: from the high end of a word down; one */
                                  /* that does not fit starts the next word, an ordinary member */
                                  /* ends the run, width 0 too. Its type is a kRng over the declared */
                                  /* type, lo the shift of its low bit, hi its width (1..40) */
                                  getT();
                                  if (!constant(&i))
                                    prErr(sOPIS, 27);
                                  else
                                    if (((((ft2 != intType)) && ((ft2 != charType))) && ((ft2 != alfaType))) && ((ft2->k != kPtr)))
                                      prErr(sOPIS, 28);
                                    else
                                      if ((((i < 0)) || ((i > 40))) || ((((i == 0)) && ((fn != O)))))
                                        prErr(sOPIS, 29);
                                      else
                                        if (((ft2->k == kPtr)) && ((i != 15)))
                                          prErr(sOPIS, 29);
                                        else
                                          if (i == 0)
                                            bl = 0;
                                          else
                                            {
                                              if (un)
                                                {
                                                  bs = 0;
                                                  k = 48 - i;
                                                  if (sz < 1)
                                                    sz = 1;
                                                }
                                              else
                                                {
                                                  if (i > bl)
                                                    {
                                                      bw = sz;
                                                      sz = sz + 1;
                                                      bl = 48;
                                                    }
                                                  bl = bl - i;
                                                  k = bl;
                                                  bs = bw;
                                                }
                                              if (fn != O)
                                                {
                                                  bt = (struct ident *)malloc(13);
                                                  {
                                                    register struct ident *rp = bt;
                                                    rp->nm = O;
                                                    rp->lev = level;
                                                    rp->nxt = 0;
                                                    rp->bas = ft2;
                                                    rp->cl = cType;
                                                    rp->sz = 1;
                                                    rp->k = kRng;
                                                  }
                                                  bt->lo = k;
                                                  bt->hi = i;
                                                  f = (struct ident *)malloc(9);
                                                  {
                                                    register struct ident *rp = f;
                                                    rp->nm = fn;
                                                    rp->lev = level;
                                                    rp->nxt = idTabA[h];
                                                    rp->bas = 0;
                                                    rp->cl = cField;
                                                    rp->sz = 0;
                                                    rp->lo = r;
                                                  }
                                                  idTabA[h] = f;
                                                  f->fld6 = bt;
                                                  f->hi = bs;
                                                }
                                            }
                                }
                              else
                                {
                                  bl = 0;
                                  if (un)
                                    bs = 0;
                                  else
                                    bs = sz;
                                  /* the offset of this member */
                                  if (((fn == O)) && ((ft2->k == kRec)))
                                    {
                                      /* an anonymous struct or union: */
                                      i = 0;
                                      /* its fields become ours */
                                      while (i <= 127)
                                        {
                                          f = idTabA[i];
                                          while (f != 0)
                                            {
                                              if (((f->cl == cField)) && ((f->fld7 == ft2)))
                                                {
                                                  g = (struct ident *)malloc(9);
                                                  {
                                                    register struct ident *rp = g;
                                                    rp->nm = f->nm;
                                                    rp->lev = level;
                                                    rp->nxt = idTabA[i];
                                                    rp->bas = 0;
                                                    rp->cl = cField;
                                                    rp->sz = 0;
                                                    rp->lo = r;
                                                  }
                                                  idTabA[i] = g;
                                                  g->fld6 = f->fld6;
                                                  g->hi = f->hi + bs;
                                                }
                                              f = f->nxt;
                                            }
                                          i = i + 1;
                                        }
                                    }
                                  else
                                    {
                                      f = (struct ident *)malloc(9);
                                      {
                                        register struct ident *rp = f;
                                        rp->nm = fn;
                                        rp->lev = level;
                                        rp->nxt = idTabA[h];
                                        rp->bas = 0;
                                        rp->cl = cField;
                                        rp->sz = 0;
                                        rp->lo = r;
                                      }
                                      idTabA[h] = f;
                                      f->fld6 = ft2;
                                      f->hi = bs;
                                    }
                                  if (!un)
                                    sz = sz + ft2->sz;
                                  else
                                    if (ft2->sz > sz)
                                      sz = ft2->sz;
                                }
                              more = ((tokKind == tk0)) && ((prev == comma));
                              if (more)
                                {
                                  lookup = 0;
                                  getT();
                                }
                            } while (!(!more));
                            need(semi);
                          }
                        r->sz = sz;
                      }
                    else
                      {
                        (*t) = intType;
                        if (nm == O)
                          return;
                        if (r == 0)
                          {
                            /* not defined yet: incomplete */
                            r = (struct ident *)malloc(7);
                            {
                              register struct ident *rp = r;
                              rp->nm = nm;
                              rp->lev = level;
                              rp->nxt = idTable[h];
                              rp->bas = 0;
                              rp->cl = cType;
                              rp->sz = -1;
                              rp->k = kRec;
                            }
                            idTable[h] = r;
                            sharePtr(r);
                          }
                        if (r->k == kRec)
                          (*t) = r;
                        /* else an enum's tag */
                        return;
                      }
                    (*t) = r;
                  }
    lookup = 0;
    getT();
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
  int flipJ(struct expr *e, unsigned lab)
  {
    int rsl;
    struct inst *p;
    rsl = 0;
    p = (*e).in;
    if (p != 0)
      if (((((((p->op == uza)) || ((p->op == u1a))) || ((p->op == 'И0'))) || ((p->op == 'И1')))) && ((p->a == (*e).off)))
        {
          if (p->op == uza)
            p->op = u1a;
          else
            if (p->op == u1a)
              p->op = uza;
            else
              if (p->op == 'И0')
                p->op = 'И1';
              else
                p->op = 'И0';
          p->a = lab;
          rsl = 1;
        }
    return rsl;
  }
  int labUsed(struct inst *p, unsigned l)
  {
    int rsl;
    rsl = 0;
    while (p != 0)
      {
        if (p->a == l)
          {
            rsl = 1;
            return rsl;
          }
        p = p->nxt;
      }
    return rsl;
  }
  void mkInst(struct inst **i)
  {
    (*i) = (struct inst *)malloc(5);
    if ((*i) == 0)
      sysErr(0);
  }
  void form1(int n, register struct expr *ret)
  {
    struct inst *v31;
    struct inst *cur;
    unsigned v33;
    void addInst(void)
    {
      mkInst(&cur);
      {
        cur->nxt = (*ret).in;
        cur->au = reqAU;
      }
      (*ret).in = cur;
    }
    /* form1 */
   a:
    addInst();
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
        cur->a = oneЖ1;
        goto L11523;
      }
      break;
    case 2:
      {
        cur->a = oneЖ1;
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
        cur->a = 'ТR';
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
        addInst();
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
        addInst();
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
        cur->a = oneЖ1;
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
          rp->a = oneЖ1;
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
            addInst();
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
        addInst();
        {
          cur->m = '12';
          cur->op = vtm;
          cur->a = 0;
        }
        addInst();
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
        cur->a = v2B;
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
  void form2(int f, struct expr *ret, unsigned arg)
  {
    struct inst *cur;
    unsigned v32;
    int curlev;
    int tolev;
    void addInst(void)
    {
      mkInst(&cur);
      {
        cur->nxt = (*ret).in;
        cur->au = 0;
      }
      (*ret).in = cur;
    }
    /* form2 */
    if ((f > 23))
      sysErr(4);
    if ((f != fFIXRT))
      addInst();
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
            addInst();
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
          addInst();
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
        addInst();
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
        addInst();
        v32 = mapia(lineNum);
        {
          cur->m = '14';
          cur->op = vtm;
          cur->a = v32;
        }
       L12355:
        addInst();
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
  void c2int(unsigned j, unsigned lab, struct expr *ret)
  {
    struct inst *c;
    mkInst(&c);
    {
      register struct inst *rp = c;
      rp->nxt = (*ret).in;
      rp->au = auANY;
      rp->m = c2iM;
      rp->op = j;
      rp->a = lab;
    }
    (*ret).in = c;
  }
  void load(register struct expr *ret)
  {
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
            if (ret->inv == 0)
              c2int('У0', O, ret);
            else
              c2int('У1', O, ret);
          }
        else
          if (ret->inv != 0)
            form1(2, ret);
        break;
      case ek3:
        if (ret->inv == 0)
          c2int(O, ret->off, ret);
        else
          c2int('1', ret->off, ret);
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
  void dumpH(register struct inst *p)
  {
    struct inst *q;
    if (p != 0)
      if ((((p->op == vjm)) && ((p->a != O))) && ((p->m != O)))
        {
          q = p->nxt;
          if (q != 0)
            if (((q->op == wtc)) || ((q->op == utc)))
              {
                dump(p);
                return;
              }
          dump(q);
          hold(p->m, p->a);
          return;
        }
    dump(p);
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
          if ((*a32).inv == 0)
            v32 = 3;
          else
            v32 = 2;
          v31 = tnl();
          form2(v32, a32, v31);
          if ((*a33).ek == ek1)
            form1(fLD, a33);
          if ((*a33).inv == 0)
            v32 = 3;
          else
            v32 = 2;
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
          if ((*a32).inv == 0)
            v32 = 3;
          else
            v32 = 2;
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
              if (!(flipJ(a33, v31)))
                {
                  form2(fGOTO, a33, v31);
                  form2(fLAB, a33, (*a33).off);
                }
              else
                if (labUsed((*a33).in, (*a33).off))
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
  int isWPtr(register struct ident *t)
  {
    int rsl;
    rsl = 0;
    if (t->k == kPtr)
      if (((t->bas != 0)) && ((t->bas != charType)))
        rsl = t->bas->k != kFun;
    return rsl;
  }
  int pinNew(void)
  {
    int rsl;
    int k;
    k = mapai(level);
    pinR = pinR + 1;
    if (pinR > pinMx)
      pinMx = pinR;
    rsl = k + pinR;
    return rsl;
  }
  unsigned pinReg(register struct expr *e)
  {
    unsigned rsl;
    int k;
    unsigned r;
    r = O;
    if ((((((*e).ek == ek1)) && (((*e).in == 0))) && (((*e).reg == level))) && (((*e).inv == 0)))
      {
        k = pinB + 1;
        while (k <= pinN)
          {
            if (((pinV[k - 1]->off == (*e).off)) && ((pinV[k - 1]->bas != 0)))
              r = mapia(pinV[k - 1]->bas);
            k = k + 1;
          }
      }
    rsl = r;
    return rsl;
  }
  void pinOut(register struct expr *e, int n)
  {
    int k;
    if (((((*e).ek == ek1)) && (((*e).in == 0))) && (((*e).reg != level)))
      {
        k = pinB;
        while (k > 0)
          {
            if ((((pinV[k - 1]->off == (*e).off)) && ((pinV[k - 1]->lev == (*e).reg))) && ((pinV[k - 1]->bas != 0)))
              prErr(sVYR, n);
            k = k - 1;
          }
      }
  }
  void P13734(register struct expr *a31, struct expr *a32)
  {
    int v31;
    unsigned v32;
    struct inst *v33;
    struct inst *v34;
    v31 = (*a31).ty->sz;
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
            store(a31);
          }
        else
          {
            v32 = pinReg(a31);
            /* before store builds a31's list */
            if (pinB > 0)
              pinOut(a31, 19);
            L12635(a32);
            store(a31);
            if (v32 != O)
              putIarg('УИ', v32);
          }
      }
    else
      {
        v31 = v31 - 1;
        v32 = mapia(v31);
        form2(fSETREG, a32, '12');
        form2(fSETREG, a31, '16');
        cmd(cCOPY, v32);
      }
  }
  void condJump(register struct expr *a41, unsigned a42)
  {
    int u;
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
          u = flipJ(a41, a42);
          dump((*a41).in);
          if (!u)
            cmd(cGOTO, a42);
          if ((!u) || (labUsed((*a41).in, (*a41).off)))
            cmd(cLAB, (*a41).off);
        }
      break;
    }
  }
  void emit(struct expr *e, int au, unsigned m, unsigned op, unsigned a)
  {
    struct inst *p;
    mkInst(&p);
    {
      register struct inst *rp = p;
      rp->nxt = (*e).in;
      rp->au = au;
      rp->m = m;
      rp->op = op;
      rp->a = a;
    }
    (*e).in = p;
  }
  void pinSet(struct expr *e, struct expr *l)
  {
    unsigned r;
    r = pinReg(e);
    if (r != O)
      emit(l, auANY, O, 'УИ', r);
  }
  int pinCnd(struct expr *e, struct expr *p)
  {
    int rsl;
    unsigned r;
    unsigned l;
    struct expr q;
    r = pinReg(p);
    rsl = r != O;
    if (r != O)
      {
        l = tnl();
        q.in = 0;
        emit(&q, auANY, r, 'И0', l);
        {
          register struct expr *rp = e;
          rp->ek = ek3;
          rp->off = l;
          rp->reg = O;
          rp->ty = boolType;
          rp->in = q.in;
          rp->inv = 0;
        }
      }
    return rsl;
  }
  void cnst(struct expr *e, int v, struct ident *t)
  {
    cv.i = v;
    {
      register struct expr *rp = e;
      rp->ek = ekCONST;
      rp->off = O;
      rp->reg = 0;
      rp->ty = t;
      rp->in = 0;
      rp->inv = 0;
    }
    putConst(&(*e).off, F);
  }
  int isBits(struct ident *t)
  {
    int rsl;
    rsl = 0;
    if (t != 0)
      rsl = t->k == kRng;
    return rsl;
  }
  int bitMask(int w)
  {
    int rsl;
    rsl = (unsigned)all1 >> (48 - w);
    return rsl;
  }
  void toReal(register struct expr *e)
  {
    struct word x;
    if ((*e).ty == realType)
      return;
    toInt(e);
    if ((((*e).ek == ekCONST)) && (((*e).in == 0)))
      {
        x.r = getConst((*e).off);
        cnst(e, x.i, realType);
      }
    else
      {
        load(e);
        form1(fTOREAL, e);
        (*e).ty = realType;
      }
  }
  void conv(struct ident *t, struct expr *e)
  {
    if (t == realType)
      toReal(e);
    else
      toInt(e);
  }
  void useByte(void)
  {
    if (!bytes)
      {
        bytes = T;
        cv.i = inverse(6);
        putConst(&inv6, F);
        cv.i = 04000000000000060;
        putConst(&c48, F);
        /* 48 and -48, exponent 0100 */
        cv.i = 04037777777777720;
        putConst(&cM48, F);
        cv.i = 255;
        putConst(&c377, F);
        cv.i = 07760000000000000;
        putConst(&cHi, F);
      }
  }
  void byteA(struct expr *e)
  {
    struct word w;
    load(e);
    w.i = 6;
    orExp64(&w.i, &cv.i);
    putConst(&w.a, F);
    curOff = w.a;
    form1(5, e);
    {
      (*e).in->m = 0;
      (*e).in->op = yta;
      (*e).in->a = '30';
    }
  }
  void addr(register struct expr *e)
  {
    struct expr r;
    int isCh;
    if ((*e).inv == 5)
      {
        (*e).inv = 0;
        load(e);
        (*e).ty = mkPtr(charType);
        return;
      }
    if ((((*e).ek != ek1)) && (((*e).ek != ek2)))
      prErr(sVYR, 1);
    if (isBits((*e).ty))
      prErr(sVYR, 16);
    /* & of a bit field */
    isCh = (*e).ty == charType;
    L12445(e);
    (*e).ek = ek3;
    (*e).inv = 0;
    if (isCh)
      {
        /* a char word: its low byte */
        byteA(e);
        (*e).ty = intType;
        cnst(&r, 5, intType);
        binop(plus, e, &r);
        (*e).ty = mkPtr(charType);
      }
    else
      (*e).ty = mkPtr((*e).ty);
  }
  void toInt(register struct expr *e)
  {
    struct expr r;
    struct expr e2b;
    struct word x;
    int n;
    if ((*e).ty == realType)
      {
        /* toward zero, as C: TR(|x|), sign of x */
        if ((((*e).ek == ekCONST)) && (((*e).in == 0)))
          {
            x.i = getConst((*e).off);
            if (x.r < 0.0)
              n = -(int)(-x.r);
            else
              n = (int)(x.r);
            cnst(e, n, intType);
          }
        else
          {
            load(e);
            form1(fPSH, e);
            emit(e, auFL, O, mv, O);
            form1(fTRUNC, e);
            emit(e, auINT, '17', avx, O);
            (*e).ty = intType;
          }
      }
    else
      if (isBits((*e).ty))
        {
          /* word >> shift, & mask */
          n = (*e).ty->lo;
          x.i = (*e).ty->hi;
          r.ty = (*e).ty->bas;
          (*e).ty = intType;
          load(e);
          if (n > 0)
            P12422(O, asn, 64 + n, e);
          if (n + x.i < 48)
            {
              cnst(&e2b, bitMask(x.i), intType);
              apply(aax, T, e, &e2b, 0);
            }
          (*e).ty = r.ty;
          (*e).ek = ek3;
          (*e).inv = 0;
        }
      else
        if ((*e).inv == 5)
          {
            /* load a byte */
            useByte();
            (*e).inv = 0;
            load(e);
            form2(fVJM14, e, 'ЛБ');
            (*e).in->au = auSETINT;
            (*e).ek = ek3;
            (*e).ty = charType;
          }
        else
          if ((*e).ty == 0)
            {
              prErr(sVYR, 2);
              (*e).ty = intType;
            }
          else
            if ((*e).ty == boolType)
              {
                if ((*e).ek == ekCONST)
                  cnst(e, (*e).inv, intType);
                else
                  {
                    load(e);
                    (*e).ty = intType;
                  }
              }
            else
              if ((*e).ty->k == kArr)
                {
                  if ((*e).ty->bas == charType)
                    {
                      /* a char array: a byte pointer */
                      addr(e);
                      byteA(e);
                      (*e).ty = mkPtr(charType);
                    }
                  else
                    {
                      addr(e);
                      (*e).ty = mkPtr((*e).ty->bas->bas);
                    }
                }
              else
                if ((*e).ty->k == kRec)
                  prErr(sVYR, 3);
  }
  int omegaL(unsigned op)
  {
    int rsl;
    rsl = ((((((op == XTA)) || ((op == aax))) || ((op == aox))) || ((op == aex))) || ((op == asn))) || ((op == ita));
    return rsl;
  }
  int zeroT(register struct expr *e)
  {
    int rsl;
    int ok;
    unsigned op;
    rsl = 0;
    if ((((*e).inv == 0)) && (((*e).ty != 0)))
      if (((((*e).ty != charType)) && (((*e).ty != realType))) && (!isBits((*e).ty)))
        if ((((*e).ty->k == kSc)) || (((*e).ty->k == kPtr)))
          {
            ok = (*e).ek == ek1;
            if ((((*e).ek == ek3)) && (((*e).in != 0)))
              {
                ok = omegaL((*e).in->op);
              }
            if (ok)
              {
                if ((*e).ek == ek1)
                  form1(fLD, e);
                (*e).ek = ek2;
                (*e).off = O;
                (*e).ty = boolType;
                (*e).inv = 0;
                rsl = 1;
              }
          }
    return rsl;
  }
  void rel(int op, register struct expr *e, register struct expr *r)
  {
    int oc;
    int v32;
    int v34;
    int rl;
    unsigned v35;
    if (((op == oneЖ1)) || ((op == oEQ)))
      {
        /* p != 0, 0 == p: the register */
        if ((*r).ek == ekCONST)
          if (getConst((*r).off) == 0)
            if (pinCnd(e, e))
              {
                if (op == oEQ)
                  (*e).inv = 1;
                return;
              }
        if ((*e).ek == ekCONST)
          if (getConst((*e).off) == 0)
            if (pinCnd(e, r))
              {
                if (op == oEQ)
                  (*e).inv = 1;
                return;
              }
        if ((*r).ek == ekCONST)
          if (getConst((*r).off) == 0)
            if (zeroT(e))
              {
                if (op == oEQ)
                  (*e).inv = 1;
                return;
              }
        if ((*e).ek == ekCONST)
          if (getConst((*e).off) == 0)
            if (zeroT(r))
              {
                (*e) = (*r);
                if (op == oEQ)
                  (*e).inv = 1;
                return;
              }
      }
    rl = (((*e).ty == realType)) || (((*r).ty == realType));
    if (rl)
      {
        toReal(e);
        toReal(r);
      }
    if (op == oneЖ1)
      oc = 0;
    else
      if (op == oEQ)
        oc = 1;
      else
        if (op == lt)
          oc = 2;
        else
          if (op == 79)
            oc = 3;
          else
            if (op == gt)
              oc = 4;
            else
              oc = 5;
    switch (oc) {
    case 0:
    case 1:
      {
        v35 = aex;
        v34 = T;
      }
      break;
    case 2:
    case 3:
      {
        v35 = sub;
        v34 = F;
        oc = oc - 2;
      }
      break;
    case 4:
    case 5:
      {
        v35 = rsub;
        v34 = F;
        oc = oc - 4;
      }
      break;
    }
    /* reals as Pascal-autocode: == and != compare the words; < and > */
    /* subtract in real mode, and РА 23 (fAU23) is integer mode again with an */
    /* additive mode for the jump, so that the sign still decides the jump */
    if (rl && ((v35 != aex)))
      {
        apply(v35, v34, e, r, auFL);
        form1(fAU23, e);
      }
    else
      apply(v35, v34, e, r, 1);
    {
      e->ek = 2;
      e->ty = boolType;
      e->inv = oc;
    }
  }
  void toCond(register struct expr *e)
  {
    struct expr r;
    int n;
    struct word x;
    if ((*e).ty == boolType)
      return;
    if (pinCnd(e, e))
      return;
    if ((*e).ty == realType)
      {
        x.r = 0.0;
        cnst(&r, x.i, realType);
        rel(oneЖ1, e, &r);
        return;
      }
    toInt(e);
    if ((*e).ty == charType)
      n = 255;
    else
      n = 0;
    if ((*e).ek == ekCONST)
      {
        (*e).inv = getConst((*e).off) != n;
        (*e).ty = boolType;
      }
    else
      if (!zeroT(e))
        {
          cnst(&r, n, intType);
          rel(oneЖ1, e, &r);
        }
  }
  void realOp(int op, register struct expr *e, struct expr *r)
  {
    struct word x;
    struct word y;
    int ok;
    toReal(e);
    toReal(r);
    if ((((((*e).ek == ekCONST)) && (((*r).ek == ekCONST))) && (((*e).in == 0))) && (((*r).in == 0)))
      {
        x.i = getConst((*e).off);
        y.i = getConst((*r).off);
        ok = 1;
        if (op == plus)
          x.r = x.r + y.r;
        else
          if (op == minus)
            x.r = x.r - y.r;
          else
            if (op == star)
              x.r = x.r * y.r;
            else
              if (((op == slash)) && ((y.r != 0.0)))
                x.r = x.r / y.r;
              else
                ok = 0;
        if (ok)
          {
            cnst(e, x.i, realType);
            return;
          }
      }
    if (op == plus)
      apply(add, T, e, r, auFL);
    else
      if (op == minus)
        apply(sub, F, e, r, auFL);
      else
        if (op == star)
          apply(mul, T, e, r, auFL);
        else
          if (op == slash)
            apply(div, F, e, r, auFL);
          else
            if (((((((op == oEQ)) || ((op == oneЖ1))) || ((op == lt))) || ((op == gt))) || ((op == 78))) || ((op == 79)))
              {
                rel(op, e, r);
                return;
              }
            else
              prErr(sVYR, 15);
    /* % & | ^ << >> on a real */
    (*e).ty = realType;
    (*e).inv = 0;
  }
  void binop(int op, register struct expr *e, register struct expr *r)
  {
    struct ident *pt;
    int s;
    int a;
    int b;
    struct expr v;
    int ok;
    int us;
    int cut;
    struct word x;
    struct word y;
    if (((op == oANDL)) || ((op == oORL)))
      {
        toCond(e);
        toCond(r);
        P13176(op == oORL, e, r);
        (*e).ty = boolType;
        return;
      }
    if ((((*e).ty == realType)) || (((*r).ty == realType)))
      {
        realOp(op, e, r);
        return;
      }
    us = (((*e).ty == alfaType)) || (((*r).ty == alfaType));
    /* unsigned: modulo 2^48 */
    toInt(e);
    toInt(r);
    if ((((((*e).ek == ekCONST)) && (((*r).ek == ekCONST))) && (((*e).ty->k != kPtr))) && (((*r).ty->k != kPtr)))
      {
        /* both constant: evaluated now, as C requires (cf. ccom's mkExprFold) */
        /* with the same machine operations as at run time, so that words such */
        /* as 'ABCDEF' >> 40 fold too */
        a = getConst((*e).off);
        b = getConst((*r).off);
        ok = T;
        if (op == plus)
          a = a + b;
        else
          if (op == minus)
            a = a - b;
          else
            if (op == star)
              a = a * b;
            else
              if (((op == slash)) || ((op == percnt)))
                {
                  if (b == 0)
                    {
                      prErr(sVYR, 15);
                      b = 1;
                    }
                  s = iabs(a) / iabs(b);
                  if (op == percnt)
                    s = iabs(a) - (s * iabs(b));
                  if (op == slash)
                    {
                      if ((a < 0) != (b < 0))
                        s = -s;
                    }
                  else
                    if (a < 0)
                      s = -s;
                  a = s;
                }
              else
                if ((((op == amp)) || ((op == bar))) || ((op == caret)))
                  {
                    if (op == amp)
                      a = a & b;
                    else
                      if (op == bar)
                        a = a | b;
                      else
                        a = a ^ b;
                  }
                else
                  if (op == oSHL)
                    {
                      /* СД, then & -1 as at run time */
                      if (us)
                        a = (unsigned)a << b;
                      else
                        a = a << b;
                    }
                  else
                    if (op == oSHR)
                      a = (unsigned)a >> b;
                    else
                      if (((((((op == oEQ)) || ((op == oneЖ1))) || ((op == lt))) || ((op == gt))) || ((op == 78))) || ((op == 79)))
                        {
                          /* not ord(a = b): pasauto leaves such a condition unnormalized */
                          if (op == oEQ)
                            ok = a == b;
                          else
                            if (op == oneЖ1)
                              ok = a != b;
                            else
                              if (op == lt)
                                ok = a < b;
                              else
                                if (op == gt)
                                  ok = a > b;
                                else
                                  if (op == 78)
                                    ok = a <= b;
                                  else
                                    ok = a >= b;
                          if (ok)
                            a = 1;
                          else
                            a = 0;
                          ok = T;
                        }
                      else
                        ok = F;
        if (ok)
          {
            if (us)
              cnst(e, a, alfaType);
            else
              cnst(e, a, intType);
            return;
          }
      }
    /* by 2^a: a shift; unsigned / and % too, a shift and a mask, as ccom */
    if (((op == star)) && (((*e).ek == ekCONST)))
      {
        v = (*e);
        (*e) = (*r);
        (*r) = v;
      }
    if ((((*r).ek == ekCONST)) && ((((op == star)) || ((us && ((((op == slash)) || ((op == percnt)))))))))
      {
        s = getConst((*r).off);
        a = 1;
        x.i = 2;
        while (((a < 48)) && ((x.i != s)))
          {
            a = a + 1;
            x.i = (unsigned)x.i << 1;
          }
        if (a < 48)
          if (op == percnt)
            {
              op = amp;
              cnst(r, bitMask(a), intType);
            }
          else
            {
              if (op == star)
                op = oSHL;
              else
                op = oSHR;
              cnst(r, a, intType);
            }
      }
    pt = 0;
    if (((op == plus)) || ((op == minus)))
      {
        if ((((op == plus)) && (((*r).ty->k == kPtr))) && (((*e).ty->k != kPtr)))
          {
            v = (*e);
            (*e) = (*r);
            (*r) = v;
          }
        if ((*e).ty->k == kPtr)
          {
            pt = (*e).ty;
            if ((*r).ty->k == kPtr)
              {
                /* pointer - pointer */
                apply(sub, F, e, r, 1);
                s = pt->bas->sz;
                (*e).ty = intType;
                if (s != 1)
                  {
                    cnst(r, s, intType);
                    binop(slash, e, r);
                  }
                return;
              }
            s = 1;
            if (pt->bas != 0)
              s = pt->bas->sz;
            if (s != 1)
              {
                cnst(&v, s, intType);
                binop(star, r, &v);
              }
          }
      }
    if (op == plus)
      apply(add, T, e, r, 1);
    else
      if (op == minus)
        apply(sub, F, e, r, 1);
      else
        if (op == star)
          {
            load(e);
            form1(fORZ64, e);
            apply(mul, T, e, r, 1);
            form1(fIMUL, e);
          }
        else
          if (op == slash)
            {
              /* trunc(a/b) = TR(|x|) with the sign of x = a/b */
              if ((*e).ek != ek3)
                form1(fLD, e);
              form1(fTOREAL, e);
              if ((*r).ek != ek3)
                form1(fLD, r);
              form1(fTOREAL, r);
              apply(div, F, e, r, auFL);
              form1(fPSH, e);
              emit(e, auFL, O, mv, O);
              form1(fTRUNC, e);
              emit(e, auINT, '17', avx, O);
            }
          else
            if (op == percnt)
              {
                /* |a| mod |b| with the sign of a */
                load(e);
                form1(fPSH, e);
                emit(e, auINT, O, mv, O);
                load(r);
                emit(r, auINT, O, mv, O);
                P12713(e, r, imod);
                emit(e, auINT, '17', avx, O);
              }
            else
              if (op == amp)
                apply(aax, T, e, r, 0);
              else
                if (op == bar)
                  apply(aox, T, e, r, 0);
                else
                  if (op == caret)
                    apply(aex, T, e, r, 0);
                  else
                    if (((op == oSHL)) || ((op == oSHR)))
                      {
                        if ((*r).ek == ekCONST)
                          {
                            s = getConst((*r).off);
                            cut = (((*e).ty != charType)) || ((s > 32));
                            /* a char << 32 is still an int */
                            if (op == oSHL)
                              s = -s;
                            load(e);
                            P12422(O, asn, 64 + s, e);
                          }
                        else
                          {
                            cut = 1;
                            load(r);
                            if (op == oSHL)
                              form1(fNEG, r);
                            form1(fPSH, r);
                            load(e);
                            append((*r).in, &(*e).in);
                            emit(e, auANY, '17', wtc, O);
                            P12422(O, asn, 64, e);
                          }
                        if ((((op == oSHL)) && (!us)) && cut)
                          {
                            cnst(r, -1, intType);
                            apply(aax, T, e, r, 0);
                          }
                      }
                    else
                      {
                        rel(op, e, r);
                        return;
                      }
    if (pt != 0)
      (*e).ty = pt;
    else
      if (us)
        (*e).ty = alfaType;
      else
        (*e).ty = intType;
    (*e).inv = 0;
  }
  void deref(register struct expr *e)
  {
    struct ident *pt;
    unsigned r;
    struct inst *p;
    struct inst *q;
    int c;
    if (isBits((*e).ty))
      if ((((*e).ty->lo == 0)) && (((*e).ty->bas->k == kPtr)))
        (*e).ty = (*e).ty->bas;
      else
        toInt(e);
    /* at shift 0, ИК takes its 15 bits */
    if ((*e).ty == 0)
      pt = 0;
    else
      if ((*e).ty->k == kArr)
        {
          toInt(e);
          pt = (*e).ty->bas;
        }
      else
        if ((*e).ty->k != kPtr)
          pt = 0;
        else
          pt = (*e).ty->bas;
    if (pt == 0)
      {
        prErr(sVYR, 4);
        pt = intType;
      }
    if (pt->k == kFun)
      return;
    /* *f is f, as pas2c's */
    if (pt == charType)
      {
        (*e).inv = 5;
        (*e).ty = charType;
        return;
      }
    /* p[c], *(p + c), (p - c)->f for a variable p and a constant c: the list */
    /* СЧ p, АС c becomes p again, and c goes into the address, as ccom's DEREF */
    c = 0;
    p = (*e).in;
    if ((((*e).ek == ek3)) && ((p != 0)))
      {
        q = p->nxt;
        if (q != 0)
          if (((((((q->nxt == 0)) && ((q->op == XTA))) && ((q->m != O))) && ((q->m != '17'))) && ((((p->op == sub)) || ((p->op == add))))) && ((p->m == O)))
            {
              c = getConst(p->a);
              if (p->op == sub)
                c = -c;
              if (iabs(c) > 2000)
                c = 0;
              else
                {
                  register struct expr *rp = e;
                  rp->ek = ek1;
                  rp->off = q->a;
                  rp->reg = q->m;
                  rp->ty = (*e).ty;
                  rp->in = 0;
                  rp->inv = 0;
                }
            }
      }
    r = pinReg(e);
    /* a register pointer: the */
    if (r != O)
      ;
    else
      if ((((*e).ek == ek1)) && (((*e).in == 0)))
        {
          emit(e, auANY, (*e).reg, wtc, (*e).off);
        }
      else
        {
          load(e);
          emit(e, auANY, '17', atx, O);
          emit(e, auANY, '17', wtc, O);
          (*e).ek = ek2;
        }
    (*e).off = O;
    if (c != 0)
      alfAdd(&(*e).off, c);
    (*e).reg = r;
    (*e).ty = pt;
    (*e).inv = 0;
  }
  void pre(struct expr *e, int a41)
  {
    if (a41 == 1)
      emit(e, auANY, (*e).reg, wtc, (*e).off);
    else
      {
        emit(e, auANY, '17', atx, O);
        if ((a41 == 0))
          emit(e, auANY, '17', wtc, O);
      }
  }
  void index(register struct expr *e, register struct expr *v34)
  {
    struct ident *v31;
    struct ident *v32;
    struct ident *v33;
    struct inst *v3E;
    struct inst *l3v15z;
    int l3obj2z;
    int l3v23z;
    int k;
    unsigned r;
    struct expr x;
    toInt(v34);
    if (isBits((*e).ty))
      toInt(e);
    /* a pointer bit field: its value */
    if ((((*e).ty->k == kArr)) && (((*e).ty->bas == charType)))
      toInt(e);
    v31 = (*e).ty;
    v32 = v31->bas;
    if (v31->k == kPtr)
      {
        r = pinReg(e);
        if (((r == O)) || (((*v34).ek == ekCONST)))
          {
            binop(plus, e, v34);
            deref(e);
            return;
          }
        /* a register pointer and a variable index: an array at (Mr), the index, */
        /* which may be negative, in words */
        l3v23z = v32->sz;
        if (l3v23z != 1)
          {
            cnst(&x, l3v23z, intType);
            binop(star, v34, &x);
          }
        l3v23z = 1;
        (*e).reg = r;
        (*e).off = O;
      }
    else
      {
        if (v31->k != kArr)
          {
            prErr(sVYR, 5);
            return;
          }
        v33 = v31->rng;
        l3v23z = v32->sz;
      }
    /* a[x - c], a[x + c] (x a variable, c a constant): c goes into the address */
    /* and x indexes alone, so that a variable index is a bare ИК */
    if ((((*v34).ek == ek3)) && (((*v34).in != 0)))
      {
        v3E = (*v34).in;
        l3v15z = v3E->nxt;
        if ((l3v15z != 0))
          if ((((((l3v15z->nxt == 0)) && ((l3v15z->op == XTA))) && ((l3v15z->m != O))) && ((((v3E->op == sub)) || ((v3E->op == add))))) && ((v3E->m == O)))
            {
              l3obj2z = getConst(v3E->a);
              if (v3E->op == sub)
                l3obj2z = -l3obj2z;
              l3obj2z = l3obj2z * l3v23z;
              k = mapai((*e).off);
              if (k + l3obj2z >= 0)
                {
                  alfAdd(&(*e).off, l3obj2z);
                  {
                    register struct expr *rp = v34;
                    rp->ek = ek1;
                    rp->off = l3v15z->a;
                    rp->reg = l3v15z->m;
                    rp->ty = intType;
                    rp->in = 0;
                    rp->inv = 0;
                  }
                }
            }
      }
    if ((*v34).ek == ekCONST)
      {
        l3obj2z = getConst((*v34).off);
        if (((l3obj2z < v33->lo)) || ((l3obj2z > v33->hi)))
          prErr(sVYR, 6);
        if (l3v23z != 1)
          l3obj2z = l3obj2z * l3v23z;
        alfAdd(&(*e).off, l3obj2z);
      }
    else
      {
        if (l3v23z != 1)
          {
            curOff = v31->eszoff;
            load(v34);
            form1(5, v34);
            {
              (*v34).in->m = 0;
              (*v34).in->op = yta;
              (*v34).in->a = '30';
            }
          }
        if ((*e).in == 0)
          {
            if ((*v34).ek == ek3)
              {
                {
                  v34->ek = 2;
                  v34->off = 0;
                  v34->reg = '17';
                }
                form2(fCMD, v34, atx);
                (*e).ek = ek2;
              }
            else
              (*e).ek = (*v34).ek;
            form2(fCMD, v34, wtc);
            (*e).in = (*v34).in;
          }
        else
          {
            v3E = (*e).in->nxt;
            if ((v3E == 0))
              {
               L17254:
                if ((*v34).ek != ek3)
                  load(v34);
                append((*v34).in, &(*e).in);
                (*e).in->op = add;
               L17266:
                (*e).in->au = auINT;
                pre(e, 0);
                (*e).ek = ek2;
              }
            else
              {
                l3v15z = v3E->nxt;
                if (v3E->op == wtc)
                  {
                    if ((*e).ek == ek1)
                      goto L17254;
                    else
                      {
                        (*e).in->op = XTA;
                        if ((*v34).ek != ek1)
                          {
                            pre(e, 2);
                            if ((*v34).ek == ek2)
                              load(v34);
                            {
                              v34->off = 0;
                              v34->reg = '17';
                            }
                          }
                        form2(fCMD, v34, add);
                        append((*e).in, &(*v34).in);
                        (*e).in = (*v34).in;
                        goto L17266;
                      }
                  }
                else
                  {
                    if ((*v34).ek != ek1)
                      {
                        if ((*v34).ek == ek2)
                          load(v34);
                        {
                          v34->off = v3E->a;
                          v34->reg = v3E->m;
                        }
                        mkInst(&l3v15z);
                        l3v15z[0] = v3E[0];
                      }
                    form2(fCMD, v34, add);
                    (*v34).in->au = auINT;
                    v3E->nxt = (*v34).in;
                    append(l3v15z, &(*e).in);
                    (*e).ek = ek2;
                  }
              }
          }
      }
    (*e).ty = v32;
  }
  void field(struct expr *e)
  {
    if (((tokKind != tkField)) || ((curId == 0)))
      prErr(sVYR, 7);
    else
      {
        alfAdd(&(*e).off, curId->hi);
        (*e).ty = curId->fld6;
      }
    getT();
  }
  int isVal(int n)
  {
    int rsl;
    rsl = (((((n >= 8)) && ((n <= 15)))) || ((n == 17))) || ((n == 20));
    return rsl;
  }
  void bValue(struct ident *fi, register struct expr *e)
  {
    int n;
    unsigned t;
    struct inst *c;
    struct ident *ct;
    void put1(unsigned m, unsigned op, unsigned a, int au)
    {
      mkInst(&c);
      {
        register struct inst *rp = c;
        rp->nxt = (*e).in;
        rp->au = au;
        rp->m = m;
        rp->op = op;
        rp->a = a;
      }
      (*e).in = c;
    }
    n = fi->bas;
    getT();
    need(oparen);
    if (n == 20)
      {
        /* va_arg(ap, T): *ap--, as T */
        doExpr(e);
        need(comma);
        if (!isSpec())
          prErr(sOPIS, 7);
        spec(&ct);
        while (((tokKind == tk0)) && ((prev == star)))
          {
            ct = mkPtr(ct);
            getT();
          }
        if (ct->sz != 1)
          prErr(sOPIS, 9);
        incdec(e, 0, 1);
        (*e).ty = mkPtr(intType);
        deref(e);
        (*e).ty = ct;
        load(e);
        /* a value, also as a statement */
        need(cparen);
        return;
      }
    if (((n == 9)) || ((n >= 12)))
      {
        doExpr(e);
        toInt(e);
        load(e);
      }
    else
      {
        register struct expr *rp = e;
        rp->ek = ek3;
        rp->off = O;
        rp->reg = O;
        rp->ty = intType;
        rp->in = 0;
        rp->inv = 0;
      }
    switch (n) {
    case 8:
      {
        put1('1', XTA, '7', auANY);
        put1('17', atx, O, auANY);
        put1('16', vjm, 'GI', auSETINT);
        put1('17', XTA, O, auANY);
      }
      break;
    case 9:
      {
        heapUse = 1;
        t = v2B;
        alfAdd(&v2B, 1);
        put1(O, 'УИ', '12', auANY);
        put1(level, utc, t, auANY);
        put1('14', vtm, O, auANY);
        put1('16', vjm, 'АL', auSETINT);
        put1(level, XTA, t, auANY);
      }
      break;
    case 10:
      {
        put1(O, wtc, '75231', auANY);
        put1(O, XTA, O, auANY);
      }
      break;
    case 11:
      put1('16', vjm, 'ТNL', auSETINT);
      break;
    case 12:
      put1('16', vjm, 'ГА', auSETINT);
      break;
    case 13:
      put1('16', vjm, 'ЯГА', auSETINT);
      break;
    case 14:
      put1('16', vjm, 'IА', auSETINT);
      break;
    case 15:
      put1('16', vjm, 'АI', auSETINT);
      break;
    case 17:
      {
        /* setjmp(jb): SJ returns 0, and */
        sjUse = 1;
        /* longjmp returns here again */
        put1('16', vjm, 'SJ', auSETINT);
      }
      break;
    }
    if (((n == 8)) || ((n == 12)))
      (*e).ty = charType;
    else
      (*e).ty = intType;
    (*e).ek = ek3;
    (*e).off = O;
    (*e).reg = O;
    (*e).inv = 0;
    need(cparen);
  }
  void callArg(struct ident *a31, register struct expr *v31, int *m)
  {
    unsigned v37;
    int l3v11z;
    int v3E;
    int na;
    struct inst *a32;
    struct inst *l3v18z;
    struct inst *ex;
    int more;
    int va;
    struct ident *p;
    l3v11z = 6;
    /* the links and the saved registers */
    p = a31->alist;
    /* the parameters, through bas */
    na = a31->args;
    if (na >= vaF)
      {
        na = na - vaF;
        va = 1;
      }
    else
      va = 0;
    (*m) = 0;
    ex = 0;
    if (na >= 2)
      {
        (*v31).in = 0;
        v37 = mapia(l3v11z);
        form2(fMVSTK, v31, v37);
        a32 = (*v31).in;
      }
    else
      a32 = 0;
    v3E = 0;
    getT();
    if (((tokKind != tk0)) || ((prev != cparen)))
      do {
        v3E = v3E + 1;
        doExpr(v31);
        if (va && ((v3E > na)))
          {
            /* an extra: its value, pushed */
            if ((*v31).ty != realType)
              toInt(v31);
            /* an array's address, a byte */
            load(v31);
            form1(fPSH, v31);
            append((*v31).in, &ex);
            (*m) = (*m) + 1;
            goto L1;
          }
        if (p != 0)
          {
            conv(p->vty, v31);
            p = p->bas;
          }
        else
          toInt(v31);
        load(v31);
        if (v3E != 1)
          {
            l3v18z = (*v31).in;
            (*v31).in = a32;
            form1(fPSH, v31);
            a32 = (*v31).in;
            (*v31).in = l3v18z;
          }
        append(a32, &(*v31).in);
        a32 = (*v31).in;
       L1:
        more = ((tokKind == tk0)) && ((prev == comma));
        if (more)
          getT();
      } while (!(!more));
    need(cparen);
    if (v3E - (*m) != na)
      prErr(sVYZ, 1);
    if (ex != 0)
      append(ex, &a32);
    (*v31).in = a32;
  }
  void popArg(int m, struct expr *v31)
  {
    unsigned v37;
    v37 = mapia(-m);
    emit(v31, auANY, '17', utm, v37);
  }
  void callEnd(struct ident *a31, struct expr *v31, struct expr *ret)
  {
    (*v31).in->au = auSETINT;
    /* the result is in A; the callee has given back the display register it */
    /* set (Zik saves it, ВЫХi restores it) and the registers above it that */
    /* it pins or its asm may use (Zik/ВЫХiSk, as ccom's entry): our pins */
    /* need no reload */
    {
      register struct expr *rp = ret;
      rp->ek = ek3;
      rp->off = O;
      rp->reg = O;
      rp->ty = a31->vty;
      rp->in = (*v31).in;
      rp->inv = 0;
    }
  }
  void actCall(struct ident *a31, struct expr *ret)
  {
    struct expr v31;
    int m;
    if (a31->lbl == rtMk)
      rtUse = 1;
    callArg(a31, &v31, &m);
    form2(fBCALL, &v31, a31->orignm);
    if (m > 0)
      popArg(m, &v31);
    callEnd(a31, &v31, ret);
  }
  void indCal(register struct expr *e)
  {
    struct expr v31;
    struct ident *sig;
    int m;
    sig = (*e).ty->bas->bas;
    if ((((((*e).ek == ek1)) && (((*e).in == 0))) && (((*e).reg != O))) && (((*e).reg != '17')))
      {
        callArg(sig, &v31, &m);
        emit(&v31, auANY, (*e).reg, wtc, (*e).off);
      }
    else
      {
        load(e);
        callArg(sig, &v31, &m);
        if (sig->args > 0)
          form1(fPSH, &v31);
        append(v31.in, &(*e).in);
        /* the arguments, then the pointer */
        v31.in = (*e).in;
        emit(&v31, auANY, O, 'УИ', '14');
        if (sig->args > 0)
          emit(&v31, auANY, '17', XTA, O);
        emit(&v31, auANY, '14', utc, O);
      }
    form2(fCALL, &v31, O);
    if (m > 0)
      popArg(m, &v31);
    callEnd(sig, &v31, e);
  }
  void funAdr(struct ident *fi, struct expr *e)
  {
    struct ident *t;
    if (fi->lev != '1')
      {
        prErr(sVYZ, 2);
        cnst(e, 0, intType);
        return;
      }
    if (fi->lbl == rtMk)
      rtUse = 1;
    t = mkFunT(fi);
    t = mkPtr(t);
    {
      register struct expr *rp = e;
      rp->ek = ek3;
      rp->off = O;
      rp->reg = O;
      rp->ty = t;
      rp->in = 0;
      rp->inv = 0;
    }
    emit(e, auANY, '15', vtm, fi->orignm);
    emit(e, auANY, O, ita, '15');
  }
  void primary(struct expr *e)
  {
    struct ident *ct;
    struct ident *fi;
    int n;
    struct word x;
    if (((tokKind == tkInt)) || ((tokKind == tkChar)))
      {
        if (tokKind == tkChar)
          ct = charType;
        else
          if (ivUns)
            ct = alfaType;
          else
            ct = intType;
        cnst(e, ival, ct);
        getT();
      }
    else
      if (((tokKind == tkWord)) && ((tok == ksizeo)))
        {
          getT();
          if (((tokKind == tk0)) && ((prev == oparen)))
            {
              getT();
              if (isSpec())
                {
                  spec(&ct);
                  while (((tokKind == tk0)) && ((prev == star)))
                    {
                      ct = mkPtr(ct);
                      getT();
                    }
                }
              else
                {
                  commaExpr(e);
                  ct = (*e).ty;
                }
              need(cparen);
            }
          else
            {
              unary(e);
              ct = (*e).ty;
            }
          if (ct == 0)
            cnst(e, 1, intType);
          else
            cnst(e, ct->sz, intType);
        }
      else
        if (tokKind == tkReal)
          {
            x.r = rval;
            cnst(e, x.i, realType);
            getT();
          }
        else
          if (tokKind == tkStr)
            {
              n = mapai(tok);
              cnst(e, 6 * n, mkPtr(charType));
              getT();
            }
          else
            if (tokKind == tkIdent)
              {
                fi = curId;
                if (fi == 0)
                  {
                    prErr(sVYR, 8);
                    cnst(e, 0, intType);
                    getT();
                  }
                else
                  if (((fi->cl == cVar)) || ((((fi->cl == cConst)) && ((fi->bas != 0)))))
                    {
                      {
                        register struct expr *rp = e;
                        rp->ek = ek1;
                        rp->off = fi->off;
                        rp->reg = fi->lev;
                        rp->ty = fi->vty;
                        rp->in = 0;
                        rp->inv = 0;
                      }
                      getT();
                    }
                  else
                    if (fi->cl == cConst)
                      {
                        /* an enum constant */
                        {
                          register struct expr *rp = e;
                          rp->ek = ekCONST;
                          rp->off = fi->eoff;
                          rp->reg = O;
                          rp->ty = intType;
                          rp->in = 0;
                          rp->inv = 0;
                        }
                        getT();
                      }
                    else
                      if (((fi->cl == cFun)) && ((fi->lev != O)))
                        {
                          getT();
                          if (((tokKind == tk0)) && ((prev == oparen)))
                            actCall(fi, e);
                          else
                            funAdr(fi, e);
                        }
                      else
                        if (((fi->cl == cFun)) && isVal(fi->bas))
                          bValue(fi, e);
                        else
                          {
                            prErr(sVYR, 9);
                            cnst(e, 0, intType);
                            getT();
                          }
              }
            else
              {
                prErr(sVYR, 10);
                cnst(e, 0, intType);
                getT();
              }
  }
  int simpVar(register struct expr *e)
  {
    int rsl;
    rsl = (((((*e).ek == ek1)) && (((*e).in == 0))) && (((*e).inv != 5))) && (((*e).ty != 0));
    if (isBits((*e).ty))
      rsl = 0;
    return rsl;
  }
  void bitAsg(register struct expr *e1, register struct expr *e2, int want)
  {
    struct expr a;
    struct expr w;
    struct expr mk;
    int s;
    int n;
    unsigned t;
    s = (*e1).ty->lo;
    n = (*e1).ty->hi;
    conv((*e1).ty->bas, e2);
    load(e2);
    cnst(&mk, bitMask(n), intType);
    if (want)
      emit(e2, auANY, O, aax, mk.off);
    emit(e2, auANY, '17', atx, O);
    /* v */
    a = (*e1);
    a.ty = intType;
    if (((a.ek == ek1)) && ((a.in == 0)))
      {
        w = a;
        t = O;
      }
    else
      {
        t = v2B;
        alfAdd(&v2B, 1);
        addr(&a);
        emit(&a, auANY, level, atx, t);
        append((*e2).in, &a.in);
        (*e2).in = a.in;
        {
          w.ek = ek1;
          w.off = O;
          w.reg = O;
          w.ty = intType;
          w.in = 0;
          w.inv = 0;
        }
      }
    if (t != O)
      emit(e2, auANY, level, wtc, t);
    emit(e2, auANY, w.reg, XTA, w.off);
    if (s > 0)
      P12422(O, asn, 64 + s, e2);
    if (want)
      emit(e2, auANY, '17', aex, '-1');
    else
      emit(e2, auANY, '17', aex, O);
    /* v, popped */
    if (s + n < 48)
      emit(e2, auANY, O, aax, mk.off);
    if (s > 0)
      P12422(O, asn, 64 - s, e2);
    if (t != O)
      emit(e2, auANY, level, wtc, t);
    emit(e2, auANY, w.reg, aex, w.off);
    if (t != O)
      emit(e2, auANY, level, wtc, t);
    emit(e2, auANY, w.reg, atx, w.off);
    if (want)
      emit(e2, auANY, '17', XTA, O);
    (*e2).ek = ek3;
    (*e2).ty = (*e1).ty->bas;
    (*e2).inv = 0;
  }
  void asgVal(register struct expr *e1, register struct expr *e2)
  {
    struct expr a;
    if (isBits((*e1).ty))
      {
        bitAsg(e1, e2, 1);
        (*e1) = (*e2);
        return;
      }
    if ((((*e1).inv != 5)) && (((*e1).ty != 0)))
      if ((((*e1).ty->k == kRec)) || (((*e1).ty->k == kArr)))
        {
          prErr(sVYR, 14);
          (*e1) = (*e2);
          return;
        }
    conv((*e1).ty, e2);
    if ((*e1).inv == 5)
      {
        /* a byte: ЗБ returns it in A */
        useByte();
        a = (*e1);
        a.inv = 0;
        load(&a);
        form1(fPSH, &a);
        load(e2);
        append(a.in, &(*e2).in);
        form2(fVJM14, e2, 'ЗБ');
        (*e2).in->au = auSETINT;
        (*e2).ty = charType;
      }
    else
      if ((((((*e1).ek != ek1)) && (((*e1).ek != ek2)))) || (((*e1).ty == 0)))
        prErr(sVYR, 13);
      else
        if (simpVar(e1))
          {
            if (pinB > 0)
              pinOut(e1, 19);
            load(e2);
            emit(e2, auANY, (*e1).reg, atx, (*e1).off);
            pinSet(e1, e2);
            (*e2).ty = (*e1).ty;
          }
        else
          {
            /* the address, then the value */
            a = (*e1);
            if (a.ty == charType)
              a.ty = intType;
            /* a char word, not its byte */
            addr(&a);
            form1(fPSH, &a);
            load(e2);
            append(a.in, &(*e2).in);
            emit(e2, auANY, '17', wtc, O);
            emit(e2, auANY, O, atx, O);
            (*e2).ty = (*e1).ty;
          }
    (*e2).ek = ek3;
    (*e2).inv = 0;
    (*e1) = (*e2);
  }
  void opAsg(int op, register struct expr *e1, struct expr *e2)
  {
    struct expr a;
    struct expr lv;
    unsigned t;
    if (simpVar(e1))
      {
        lv = (*e1);
        binop(op, e1, e2);
        asgVal(&lv, e1);
        return;
      }
    if (((((*e1).inv != 5)) && (((*e1).ek != ek1))) && (((*e1).ek != ek2)))
      {
        prErr(sVYR, 13);
        return;
      }
    t = v2B;
    alfAdd(&v2B, 1);
    a = (*e1);
    if ((*e1).inv == 5)
      {
        /* the byte address */
        a.inv = 0;
        a.ty = intType;
        load(&a);
        emit(&a, auANY, level, atx, t);
        {
          register struct expr *rp = e1;
          rp->ek = ek1;
          rp->off = t;
          rp->reg = level;
          rp->ty = charType;
          rp->in = 0;
          rp->inv = 5;
        }
        lv = (*e1);
      }
    else
      {
        if (((a.ty == charType)) || isBits(a.ty))
          a.ty = intType;
        addr(&a);
        emit(&a, auANY, level, atx, t);
        {
          lv.ek = ek1;
          lv.off = O;
          lv.reg = O;
          lv.ty = (*e1).ty;
          lv.in = 0;
          lv.inv = 0;
        }
        emit(&lv, auANY, level, wtc, t);
        {
          register struct expr *rp = e1;
          rp->ek = ek1;
          rp->off = O;
          rp->reg = O;
          rp->ty = lv.ty;
          rp->in = 0;
          rp->inv = 0;
        }
        emit(e1, auANY, level, wtc, t);
      }
    binop(op, e1, e2);
    asgVal(&lv, e1);
    append(a.in, &lv.in);
    (*e1) = lv;
  }
  void incdec(register struct expr *e, int inc, int post)
  {
    int k;
    int a;
    struct expr c;
    unsigned opn;
    unsigned pr;
    struct word x;
    if ((*e).ty == realType)
      {
        /* x += 1.0, then the old value */
        x.r = 1.0;
        cnst(&c, x.i, realType);
        if (inc)
          opAsg(plus, e, &c);
        else
          opAsg(minus, e, &c);
        if (post)
          {
            if (inc)
              opn = sub;
            else
              opn = add;
            emit(e, auFL, O, opn, c.off);
          }
        return;
      }
    k = 1;
    if ((*e).ty != 0)
      if ((((*e).ty->k == kPtr)) && (((*e).ty->bas != 0)))
        k = (*e).ty->bas->sz;
    if (!simpVar(e))
      {
        /* ++e is e += 1, e++ is (e += 1) - 1 */
        cnst(&c, 1, intType);
        if (inc)
          opAsg(plus, e, &c);
        else
          opAsg(minus, e, &c);
        if (post)
          {
            cnst(&c, k, intType);
            if (inc)
              opn = sub;
            else
              opn = add;
            emit(e, auINT, O, opn, c.off);
          }
        return;
      }
    cnst(&c, k, intType);
    if (inc)
      opn = add;
    else
      opn = sub;
    pr = pinReg(e);
    /* before the list makes e.in */
    if (pinB > 0)
      pinOut(e, 19);
    emit(e, auANY, (*e).reg, XTA, (*e).off);
    emit(e, auINT, O, opn, c.off);
    emit(e, auANY, (*e).reg, atx, (*e).off);
    if (pr != O)
      emit(e, auANY, O, 'УИ', pr);
    if (post)
      {
        if (inc)
          opn = sub;
        else
          opn = add;
        emit(e, auINT, O, opn, c.off);
      }
    (*e).ek = ek3;
    (*e).inv = 0;
  }
  void unlink(struct ident *v)
  {
    int k;
    struct ident *p;
    k = 0;
    while (k <= 127)
      {
        if (idTable[k] == v)
          idTable[k] = v->nxt;
        else
          if (idTable[k] != 0)
            {
              p = idTable[k];
              while (p->nxt != 0)
                if (p->nxt == v)
                  p->nxt = v->nxt;
                else
                  p = p->nxt;
            }
        k = k + 1;
      }
  }
  void postfix(register struct expr *e)
  {
    struct expr ix;
    unsigned r;
   loop:
    if (tokKind == tk0)
      {
        if (((prev == oparen)) && isFunP((*e).ty))
          {
            indCal(e);
            goto loop;
          }
        if (prev == obrack)
          {
            getT();
            commaExpr(&ix);
            need(cbrack);
            index(e, &ix);
            goto loop;
          }
        if (((prev == oARROW)) || ((prev == dot)))
          {
            if (prev == oARROW)
              deref(e);
            if ((((*e).ty == 0)) || (((*e).ty->k != kRec)))
              prErr(sVYR, 11);
            lookup = 3;
            curRec = (*e).ty;
            getT();
            field(e);
            goto loop;
          }
        if (((((prev == oINC)) || ((prev == oDEC)))) && ((((((*e).ek == ek1)) || (((*e).ek == ek2))) || (((*e).inv == 5)))))
          {
            incdec(e, prev == oINC, T);
            getT();
            goto loop;
          }
      }
   loopX: ;
  }
  void unary(register struct expr *e)
  {
    int op;
    struct ident *ct;
    struct expr r;
    struct word x;
    struct word y;
    if (tokKind == tk0)
      {
        op = prev;
        if (op == oparen)
          {
            getT();
            if (isSpec())
              {
                /* a cast */
                spec(&ct);
                while (((tokKind == tk0)) && ((prev == star)))
                  {
                    ct = mkPtr(ct);
                    getT();
                  }
                need(cparen);
                unary(e);
                if (ct == realType)
                  toReal(e);
                else
                  {
                    toInt(e);
                    (*e).ty = ct;
                  }
                return;
              }
            commaExpr(e);
            need(cparen);
            postfix(e);
            return;
          }
        if (((((((((op != minus)) && ((op != plus))) && ((op != excl))) && ((op != tilde))) && ((op != star))) && ((op != amp))) && ((op != oINC))) && ((op != oDEC)))
          {
            prErr(sVYR, 12);
            cnst(e, 0, intType);
            getT();
            return;
          }
        getT();
        unary(e);
        if (((op == minus)) && (((*e).ty == realType)))
          {
            if ((((*e).ek == ekCONST)) && (((*e).in == 0)))
              {
                x.i = getConst((*e).off);
                x.r = -x.r;
                cnst(e, x.i, realType);
              }
            else
              {
                load(e);
                form1(fNEG, e);
                (*e).in->au = auFL;
                (*e).ty = realType;
              }
          }
        else
          if (op == minus)
            {
              toInt(e);
              if ((*e).ek == ekCONST)
                cnst(e, -getConst((*e).off), (*e).ty);
              else
                {
                  load(e);
                  form1(fNEG, e);
                  (*e).ty = intType;
                }
            }
          else
            if (op == plus)
              {
                if ((*e).ty != realType)
                  toInt(e);
              }
            else
              if (op == excl)
                {
                  toCond(e);
                  (*e).inv = ((*e).inv + 1 & 1);
                }
              else
                if (op == tilde)
                  {
                    /* every bit of the word, as pas2c */
                    toInt(e);
                    if ((*e).ek == ekCONST)
                      {
                        x.i = getConst((*e).off);
                        y.i = all1;
                        x.i = ~x.i;
                        cnst(e, x.i, (*e).ty);
                      }
                    else
                      {
                        load(e);
                        cnst(&r, all1, intType);
                        apply(aex, T, e, &r, 0);
                      }
                    if ((*e).ty != alfaType)
                      (*e).ty = intType;
                  }
                else
                  if (op == star)
                    deref(e);
                  else
                    if (((op == oINC)) || ((op == oDEC)))
                      incdec(e, op == oINC, F);
                    else
                      if ((((*e).ek == ek3)) && isFunP((*e).ty))
                        ;
                      else
                        {
                          if (pinReg(e) != O)
                            prErr(sVYR, 17);
                          /* & of a register pointer */
                          if (pinB > 0)
                            pinOut(e, 17);
                          addr(e);
                        }
        return;
      }
    primary(e);
    postfix(e);
  }
  int prec(int c)
  {
    int rsl;
    if (c == oORL)
      rsl = 1;
    else
      if (c == oANDL)
        rsl = 2;
      else
        if (c == bar)
          rsl = 3;
        else
          if (c == caret)
            rsl = 4;
          else
            if (c == amp)
              rsl = 5;
            else
              if (((c == oEQ)) || ((c == oneЖ1)))
                rsl = 6;
              else
                if (((((c == lt)) || ((c == gt))) || ((c == 78))) || ((c == 79)))
                  rsl = 7;
                else
                  if (((c == oSHL)) || ((c == oSHR)))
                    rsl = 8;
                  else
                    if (((c == plus)) || ((c == minus)))
                      rsl = 9;
                    else
                      if ((((c == star)) || ((c == slash))) || ((c == percnt)))
                        rsl = 10;
                      else
                        rsl = 0;
    return rsl;
  }
  void binRest(struct expr *e, int minp)
  {
    int op;
    int p;
    struct expr r;
   loop:
    if (tokKind == tk0)
      {
        op = prev;
        p = prec(op);
        if (((p == 0)) || ((p < minp)))
          return;
        getT();
        unary(&r);
        binRest(&r, p + 1);
        binop(op, e, &r);
        goto loop;
      }
   loopX: ;
  }
  void jmpF(register struct expr *e, unsigned lab)
  {
    int u;
    switch ((*e).ek) {
    case ekCONST:
      {
        (*e).in = 0;
        if ((*e).inv == 0)
          form2(fGOTO, e, lab);
      }
      break;
    case ek1:
    case ek2:
      {
        if ((*e).ek == ek1)
          form1(fLD, e);
        form2(fUZA - (*e).inv, e, lab);
      }
      break;
    case ek3:
      if ((*e).inv == 0)
        replace((*e).in, (*e).off, lab);
      else
        {
          u = flipJ(e, lab);
          if (!u)
            form2(fGOTO, e, lab);
          if ((!u) || (labUsed((*e).in, (*e).off)))
            form2(fLAB, e, (*e).off);
        }
      break;
    }
  }
  void condRest(struct expr *e)
  {
    struct expr a;
    struct expr b;
    unsigned l1;
    unsigned l2;
    unsigned op;
    if (((tokKind != tk0)) || ((prev != qmark)))
      return;
    getT();
    toCond(e);
    l1 = tnl();
    l2 = tnl();
    jmpF(e, l1);
    commaExpr(&a);
    /* c ? a, b : d is C's */
    need(colon);
    unary(&b);
    binRest(&b, 1);
    condRest(&b);
    if (((a.ty == realType)) || ((b.ty == realType)))
      {
        toReal(&a);
        toReal(&b);
        load(&a);
        load(&b);
      }
    else
      if (((a.ty != 0)) || ((b.ty != 0)))
        {
          toInt(&a);
          toInt(&b);
          load(&a);
          load(&b);
          if (a.ty->k != kPtr)
            if (b.ty->k == kPtr)
              a.ty = b.ty;
            else
              if (((a.ty != charType)) || ((b.ty != charType)))
                a.ty = intType;
        }
    op = O;
    /* both leave the logical omega: */
    if (((a.in != 0)) && ((b.in != 0)))
      {
        /* so does the join (zeroT) */
        op = a.in->op;
        if (b.in->op != op)
          if ((!omegaL(op)) || (!omegaL(b.in->op)))
            op = O;
      }
    if (!omegaL(op))
      op = O;
    form2(fGOTO, &a, l2);
    form2(fLAB, &a, l1);
    append((*e).in, &a.in);
    append(a.in, &b.in);
    form2(fLAB, &b, l2);
    b.in->op = op;
    {
      register struct expr *rp = e;
      rp->ek = ek3;
      rp->off = O;
      rp->reg = O;
      rp->ty = a.ty;
      rp->in = b.in;
      rp->inv = 0;
    }
  }
  void doExpr(struct expr *e)
  {
    struct expr r;
    int op;
    unary(e);
    binRest(e, 1);
    condRest(e);
    if (tokKind != tk0)
      return;
    if (prev == eq)
      {
        getT();
        doExpr(&r);
        asgVal(e, &r);
      }
    else
      if (prev == oASG)
        {
          op = asgOp;
          getT();
          doExpr(&r);
          opAsg(op, e, &r);
        }
  }
  void commaExpr(register struct expr *e)
  {
    struct expr r;
    struct inst *l;
    doExpr(e);
    while (((tokKind == tk0)) && ((prev == comma)))
      {
        getT();
        if ((*e).ty == boolType)
          load(e);
        else
          if ((((*e).ek != ek3)) && (((*e).in != 0)))
            load(e);
        l = (*e).in;
        doExpr(&r);
        if (l != 0)
          {
            if ((((r.ty != boolType)) && ((r.ty != 0))) && ((r.ek != ek3)))
              load(&r);
            else
              if (((r.ty == boolType)) && ((r.ek == ekCONST)))
                load(&r);
            append(l, &r.in);
          }
        (*e) = r;
      }
  }
  void assign(register struct expr *e1, register struct expr *e2)
  {
    if ((*e1).inv == 5)
      {
        /* store a byte: the address, then ЗБ */
        useByte();
        toInt(e2);
        (*e1).inv = 0;
        load(e1);
        form1(fPSH, e1);
        load(e2);
        append((*e1).in, &(*e2).in);
        form2(fVJM14, e2, 'ЗБ');
        (*e2).in->au = auSETINT;
        dump((*e2).in);
        return;
      }
    if ((((*e1).ek != ek1)) && (((*e1).ek != ek2)))
      prErr(sOPER, 1);
    if (isBits((*e1).ty))
      {
        bitAsg(e1, e2, 0);
        dump((*e2).in);
        return;
      }
    if (((((*e2).ty == 0)) || (((*e2).ty != (*e1).ty))) || (((*e1).ty->k != kRec)))
      conv((*e1).ty, e2);
    P13734(e1, e2);
  }
  struct inst *copyL(struct inst *p)
  {
    struct inst *rsl;
    struct inst *q;
    if (p == 0)
      rsl = 0;
    else
      {
        mkInst(&q);
        q[0] = p[0];
        q->nxt = copyL(p->nxt);
        rsl = q;
      }
    return rsl;
  }
  void compnd(int op, register struct expr *e1, struct expr *e2)
  {
    struct expr e3;
    struct expr tm;
    if ((*e1).inv == 5)
      {
        if ((((*e1).ek != ek1)) || (((*e1).in != 0)))
          {
            if (v2T == O)
              {
                v2T = v2B;
                alfAdd(&v2B, 1);
              }
            e3 = (*e1);
            e3.inv = 0;
            e3.ty = intType;
            {
              tm.ek = ek1;
              tm.off = v2T;
              tm.reg = level;
              tm.ty = intType;
              tm.in = 0;
              tm.inv = 0;
            }
            P13734(&tm, &e3);
            {
              register struct expr *rp = e1;
              rp->ek = ek1;
              rp->off = v2T;
              rp->reg = level;
              rp->ty = charType;
              rp->in = 0;
              rp->inv = 5;
            }
          }
      }
    else
      if ((((*e1).ek != ek1)) && (((*e1).ek != ek2)))
        {
          prErr(sOPER, 1);
          return;
        }
      else
        if ((*e1).ek == ek2)
          {
            if (v2T == O)
              {
                v2T = v2B;
                alfAdd(&v2B, 1);
              }
            e3 = (*e1);
            addr(&e3);
            {
              tm.ek = ek1;
              tm.off = v2T;
              tm.reg = level;
              tm.ty = intType;
              tm.in = 0;
              tm.inv = 0;
            }
            P13734(&tm, &e3);
            {
              e3.ek = ek1;
              e3.off = O;
              e3.reg = O;
              e3.ty = (*e1).ty;
              e3.in = 0;
              e3.inv = 0;
            }
            emit(&e3, auANY, level, wtc, v2T);
            (*e1) = e3;
          }
    e3 = (*e1);
    e3.in = copyL((*e1).in);
    /* e1's WTC prefix is used again */
    binop(op, &e3, e2);
    assign(e1, &e3);
  }
  void builtin(struct ident *fi)
  {
    struct expr e;
    struct expr w;
    struct expr z;
    int n;
    unsigned l;
    unsigned m;
    unsigned k2;
    n = fi->bas;
    getT();
    need(oparen);
    if (((n == 2)) || ((n == 3)))
      {
        /* puts, putstr */
        if (tokKind == tkStr)
          {
            l = mapia(strLen);
            P4511(6, tok, l);
            getT();
          }
        else
          {
            doExpr(&e);
            toInt(&e);
            useByte();
            l = v2B;
            alfAdd(&v2B, 1);
            {
              w.ek = ek1;
              w.off = l;
              w.reg = level;
              w.ty = intType;
              w.in = 0;
              w.inv = 0;
            }
            setAUInt();
            P13734(&w, &e);
            m = tnl();
            k2 = tnl();
            metka(m);
            {
              e.ek = ek1;
              e.off = l;
              e.reg = level;
              e.ty = charType;
              e.in = 0;
              e.inv = 5;
            }
            toInt(&e);
            L12635(&e);
            putIarg(aex, c377);
            putIarg('У0', k2);
            putIarg(aex, c377);
            putInsn('1ЗЧ10');
            putAlign('16ПВРО');
            ГГ(level);
            putIarg(XTA, l);
            putIarg(add, oneЖ1);
            ГГ(level);
            putIarg(atx, l);
            cmd(cGOTO, m);
            cmd(cLAB, k2);
          }
        if (n == 2)
          hold('16', 'РR');
      }
    else
      if (n == 5)
        {
          /* rewrite(): drop the output */
          putAlign('16ПВRО');
        }
      else
        if (((n == 19)) || ((n == 21)))
          {
            /* va_start(ap, last), va_end(ap) */
            doExpr(&e);
            if (n == 19)
              {
                /* ap = the word below last's frame */
                need(comma);
                doExpr(&z);
                if (((((z.ek != ek1)) || ((z.in != 0))) || ((z.reg == O))) || ((z.reg == '1')))
                  prErr(sVYZ, 3);
                {
                  w.ek = ek3;
                  w.off = O;
                  w.reg = O;
                  w.ty = intType;
                  w.in = 0;
                  w.inv = 0;
                }
                emit(&w, auANY, O, ita, z.reg);
                cnst(&z, 1, intType);
                binop(minus, &w, &z);
                assign(&e, &w);
              }
          }
        else
          if (n == 7)
            {
              /* exit(): to the end of main */
              if (exitLab == O)
                exitLab = tnl();
              putInsn('1ПИ13');
              cmd(cGOTO, exitLab);
            }
          else
            {
              doExpr(&e);
              toInt(&e);
              if (n == 4)
                {
                  /* ГГ(w): w without its leading zero bytes */
                  L12635(&e);
                  hold('14', 'ГГ');
                }
              else
                if (n == 16)
                  {
                    /* tnlset(c): tnl's labels start with c */
                    L12635(&e);
                    hold('16', 'SL');
                  }
                else
                  if (n == 18)
                    {
                      /* longjmp(jb, v): v, then jb in A */
                      need(comma);
                      doExpr(&w);
                      toInt(&w);
                      L12635(&w);
                      putInsn('17ЗЧ');
                      L12635(&e);
                      putAlign('16ПВLJ');
                      ljUse = 1;
                    }
                  else
                    if (n == 6)
                      {
                        /* release(m): the heap back to mark m */
                        L12635(&e);
                        putIarg(wtc, '75231');
                        putInsn(atx);
                      }
                    else
                      if (n == 1)
                        {
                          /* printi */
                          cnst(&w, 0, intType);
                          L12635(&w);
                          putInsn('17ЗЧ');
                          L12635(&e);
                          hold('16', 'ОWI');
                        }
                      else
                        {
                          /* putchar: '\n' prints the line */
                          if (e.ek == ekCONST)
                            n = getConst(e.off);
                          else
                            n = -1;
                          L12635(&e);
                          if (n == 125)
                            hold('16', 'РR');
                          else
                            if (n >= 0)
                              {
                                putInsn('1ЗЧ10');
                                hold('16', 'РО');
                              }
                            else
                              {
                                /* 10(М1) gets '\n' too: РR ignores it */
                                l = tnl();
                                m = tnl();
                                putInsn('1ЗЧ10');
                                cnst(&w, 125, intType);
                                putIarg(aex, w.off);
                                putIarg('У0', l);
                                hold('16', 'РО');
                                cmd(cGOTO, m);
                                cmd(cLAB, l);
                                putAlign('16ПВРR');
                                cmd(cLAB, m);
                              }
                        }
            }
    curAU = 1;
    need(cparen);
  }
  void simp1(void)
  {
    struct expr e1;
    struct expr e2;
    int op;
    if ((((tokKind == tkIdent)) && ((curId != 0))) && ((curId->cl == cFun)))
      {
        if (((curId->lev == O)) && (!isVal(curId->bas)))
          {
            builtin(curId);
            return;
          }
        unary(&e1);
        dumpH(e1.in);
        return;
      }
    if (((tokKind == tk0)) && ((((prev == oINC)) || ((prev == oDEC)))))
      {
        op = prev;
        getT();
        unary(&e1);
        if (op == oINC)
          op = plus;
        else
          op = minus;
        cnst(&e2, 1, intType);
        compnd(op, &e1, &e2);
        return;
      }
    unary(&e1);
    if (((tokKind == tk0)) && ((prev == eq)))
      {
        getT();
        doExpr(&e2);
        assign(&e1, &e2);
      }
    else
      if (((tokKind == tk0)) && ((prev == oASG)))
        {
          op = asgOp;
          getT();
          doExpr(&e2);
          compnd(op, &e1, &e2);
        }
      else
        if (((tokKind == tk0)) && ((((prev == oINC)) || ((prev == oDEC)))))
          {
            if (prev == oINC)
              op = plus;
            else
              op = minus;
            getT();
            cnst(&e2, 1, intType);
            compnd(op, &e1, &e2);
          }
        else
          if (((tokKind == tk0)) && ((((prec(prev) > 0)) || ((prev == qmark)))))
            {
              binRest(&e1, 1);
              /* p && f(), c ? f() : g() */
              condRest(&e1);
              if (e1.ty != 0)
                {
                  toInt(&e1);
                  load(&e1);
                }
              dump(e1.in);
            }
          else
            if (e1.ek == ek3)
              {
                /* x++, a call, (a && f()) */
                if (e1.ty == boolType)
                  load(&e1);
                else
                  if (e1.in != 0)
                    if (((((e1.in->op == add)) || ((e1.in->op == sub)))) && ((e1.in->m == O)))
                      if (e1.in->nxt != 0)
                        if (((e1.in->nxt->op == atx)) || ((e1.in->nxt->op == 'УИ')))
                          e1.in = e1.in->nxt;
                /* x++: its old value is not wanted */
                dumpH(e1.in);
              }
            else
              prErr(sOPER, 2);
  }
  void simple(void)
  {
    simp1();
    while (((tokKind == tk0)) && ((prev == comma)))
      {
        getT();
        simp1();
      }
  }
  void labRef(unsigned nm, unsigned *lab, int def)
  {
    int i;
    i = labB + 1;
    while (((i <= labN)) && ((labNm[i - 1] != nm)))
      i = i + 1;
    if (i > labN)
      {
        if (labN == 32)
          sysErr(25);
        labN = i;
        labNm[i - 1] = nm;
        labA[i - 1] = tnl();
        labD[i - 1] = F;
      }
    if (def)
      {
        if (labD[i - 1])
          prErr(sOPER, 10);
        labD[i - 1] = T;
      }
    (*lab) = labA[i - 1];
  }
  /* the names made since mark leave the chains of table, which is in a
     register: table[v2D] is ИК v2D; r СЧ */
  void trim(register struct ident **table, struct ident *mark)
  {
    for (v2D = 0; v2D <= 127; v2D++) {
      obj2 = table[v2D];
      if (obj2 != 0 && obj2 >= mark) {
        do                                /* few chains have a new head */
          obj2 = obj2->nxt;
        while (obj2 != 0 && obj2 >= mark);
        table[v2D] = obj2;
      }
    }
  }
  void stmt(void)
  {
    struct expr e1;
    struct expr e2;
    unsigned l1;
    unsigned l2;
    unsigned l3;
    unsigned sb;
    unsigned sd;
    unsigned cw;
    unsigned dl;
    struct inst *m;
    int i;
    int k;
    int lo;
    int hi;
    int j;
    struct word wx;
    struct word wy;
    struct ident *bm;
    struct ident *os;
    int ds;
    void condE(void)
    {
      need(oparen);
      commaExpr(&e1);
      toCond(&e1);
      need(cparen);
    }
    void cond(unsigned *lab)
    {
      condE();
      (*lab) = tnl();
      condJump(&e1, (*lab));
    }
    void body(unsigned b, unsigned c, int *u)
    {
      unsigned sb;
      unsigned sc;
      int su;
      sb = brkLab;
      sc = contLab;
      su = contU;
      brkLab = b;
      contLab = c;
      contU = 0;
      stmt();
      (*u) = contU;
      brkLab = sb;
      contLab = sc;
      contU = su;
    }
    /* stmt */
    if (((tokKind != tkWord)) || ((((((tok != kbreak)) && ((tok != kcont))) && ((tok != kgoto))) && ((tok != kret)))))
      flush();
    /* a jump statement may take it */
    if (tokKind == tk0)
      {
        if (prev == obrace)
          {
            /* as ccom's blockStatement: the block's names end at its closing brace, */
            /* and its frame words are free again after it */
            bm = mark();
            sb = v2B;
            ds = dSeen;
            dSeen = 0;
            os = scopeM;
            scopeM = bm;
            getT();
            /* 'register T *p = e;' at the head of a block, as in pas2c: p is an */
            /* ordinary pointer variable whose frame word is also its spill slot, and */
            /* its value stays in M(level+k) until the block ends, so that p->f is */
            /* one instruction. Other declarations, or no register left, ignore it */
            i = pinN;
            lo = pinR;
            while (((tokKind == tkIdent)) && ((tok == kregis)))
              {
                getT();
                lastVar = 0;
                lastInit = 0;
                if (isSpec())
                  decl();
                else
                  prErr(sOPIS, 4);
                if (((lastVar != 0)) && ((pinN < 12)))
                  {
                    pinN = pinN + 1;
                    pinV[pinN - 1] = lastVar;
                    if (isWPtr(lastVar->vty) && ((pinR < 3)))
                      {
                        k = pinNew();
                        lastVar->bas = k;
                        if (!lastInit)
                          {
                            ГГ(level);
                            putIarg(XTA, lastVar->off);
                          }
                        l1 = mapia(k);
                        putIarg('УИ', l1);
                      }
                  }
              }
            while (((tokKind != tk0)) || ((((prev != cbrace)) && ((prev != eofc)))))
              stmt();
            need(cbrace);
            while (pinN > i)
              {
                /* the block's register names end here */
                unlink(pinV[pinN - 1]);
                pinN = pinN - 1;
              }
            pinR = lo;
            if (dSeen)
              {
                trim(idTable, bm);
                trim(idTabA, bm);
              }
            dSeen = ds;
            scopeM = os;
            k = mapai(v2B);
            if (k > hiB)
              hiB = k;
            j = mapai(sb);
            if (v2T != O)
              {
                k = mapai(v2T);
                if (k >= j)
                  v2T = O;
              }
            v2B = sb;
            return;
          }
        if (prev == semi)
          {
            getT();
            return;
          }
      }
    if (isSpec())
      {
        decl();
        return;
      }
    if (tokKind == tkIdent)
      {
        /* name: a label */
        skipB();
        if (ich == colon)
          {
            ich = getchar();
            labRef(tok, &l1, T);
            metka(l1);
            getT();
            stmt();
            return;
          }
      }
    if (tokKind == tkWord)
      {
        if (tok == kgoto)
          {
            getT();
            if (tokKind != tkIdent)
              prErr(sOPER, 9);
            else
              {
                labRef(tok, &l1, F);
                setAUInt();
                cmd(cGOTO, l1);
              }
            getT();
            need(semi);
            return;
          }
        if (tok == kasm)
          {
            prevOp = O;
            /* its text is not ours to read */
            pinMx = 3;
            /* and may use M(level+1..level+3) */
            /* asm("text"): the text in ITM, from a left half; it has to end a */
            /* word, and the AU mode is unknown afterwards */
            skipB();
            if (ich == oparen)
              ich = getchar();
            else
              prErr(sSIN, oparen);
            skipB();
            if (ich == dquote)
              ich = getchar();
            else
              prErr(sSIN, dquote);
            align();
            k = litEnc;
            litEnc = 0;
            while ((((ich != dquote)) && ((ich != eofc))) && ((ich != endl)))
              if (((ich == sp)) || ((ich > asg)))
                ich = getchar();
              else
                {
                  putchar(litCh());
                }
            litEnc = k;
            if (ich == dquote)
              ich = getchar();
            else
              prErr(sSIN, dquote);
            leftInsn = T;
            curAU = 0;
            curLab = O;
            getT();
            need(cparen);
            need(semi);
            return;
          }
        if (tok == ktyped)
          {
            decl();
            return;
          }
        if (tok == kif)
          {
            getT();
            setAUInt();
            m = mark();
            condE();
            /* if (c) break; continue; goto L;: to the target when c holds, with no */
            /* ПБ to jump over (ccom inverts the branch over the ПБ at the label) */
            l3 = O;
            if (tokKind == tkWord)
              {
                if (tok == kbreak)
                  l3 = brkLab;
                else
                  if (tok == kcont)
                    {
                      l3 = contLab;
                      contU = 1;
                    }
                  else
                    if ((((tok == kret)) && ((level != '1'))) && (!modeX))
                      {
                        /* return; (no value) */
                        skipB();
                        if (ich == semi)
                          l3 = exitL();
                      }
                    else
                      if (tok == kgoto)
                        {
                          getT();
                          if (tokKind != tkIdent)
                            prErr(sOPER, 9);
                          else
                            labRef(tok, &l3, F);
                        }
              }
            if (l3 != O)
              {
                e1.inv = (e1.inv + 1 & 1);
                condJump(&e1, l3);
                release(m);
                getT();
                need(semi);
                if (((tokKind == tkWord)) && ((tok == kelse)))
                  {
                    getT();
                    stmt();
                  }
                return;
              }
            l1 = tnl();
            condJump(&e1, l1);
            release(m);
            stmt();
            if (((tokKind == tkWord)) && ((tok == kelse)))
              {
                getT();
                l2 = tnl();
                cmd(cGOTO, l2);
                cmd(cLAB, l1);
                stmt();
                cmd(cLAB, l2);
              }
            else
              cmd(cLAB, l1);
            return;
          }
        if (tok == kwhile)
          {
            getT();
            setAUInt();
            L13566(&l1);
            m = mark();
            cond(&l2);
            release(m);
            body(l2, l1, &ds);
            setAUInt();
            cmd(cGOTO, l1);
            cmd(cLAB, l2);
            curAU = 1;
            return;
          }
        if (tok == kdo)
          {
            getT();
            setAUInt();
            L13566(&l1);
            l2 = tnl();
            l3 = tnl();
            body(l2, l3, &ds);
            if (ds)
              cmd(cLAB, l3);
            /* the continue label, if used */
            if (((tokKind == tkWord)) && ((tok == kwhile)))
              getT();
            else
              prErr(sOPER, 3);
            setAUInt();
            m = mark();
            need(oparen);
            commaExpr(&e1);
            toCond(&e1);
            need(cparen);
            e1.inv = (e1.inv + 1 & 1);
            condJump(&e1, l1);
            release(m);
            need(semi);
            cmd(cLAB, l2);
            curAU = 1;
            return;
          }
        if (tok == kfor)
          {
            /* init; to l1; sb: step; l1: cond (to l2 if false); body (continue: to */
            /* sb); to sb; l2:. The condition is held as a list while the step, */
            /* which comes after it in the source, is written. With no step, as */
            /* while: l1: cond; body (continue: to l1); to l1; l2: */
            getT();
            need(oparen);
            setAUInt();
            if (((tokKind != tk0)) || ((prev != semi)))
              {
                m = mark();
                simple();
                release(m);
              }
            need(semi);
            setAUInt();
            l2 = tnl();
            m = mark();
            ds = ((tokKind != tk0)) || ((prev != semi));
            if (ds)
              {
                commaExpr(&e1);
                toCond(&e1);
              }
            need(semi);
            if (((tokKind == tk0)) && ((prev == cparen)))
              {
                L13566(&l1);
                sb = l1;
              }
            else
              {
                l1 = tnl();
                cmd(cGOTO, l1);
                sb = tnl();
                cmd(cLAB, sb);
                bm = mark();
                simple();
                release(bm);
                setAUInt();
                cmd(cLAB, l1);
              }
            if (ds)
              condJump(&e1, l2);
            release(m);
            need(cparen);
            body(l2, sb, &ds);
            setAUInt();
            cmd(cGOTO, sb);
            cmd(cLAB, l2);
            curAU = 1;
            return;
          }
        if (tok == kret)
          {
            getT();
            if (((tokKind != tk0)) || ((prev != semi)))
              {
                if ((*a22)->vty == 0)
                  prErr(sOPER, 4);
                m = mark();
                commaExpr(&e2);
                /* the result goes back in A */
                conv((*a22)->vty, &e2);
                setAUInt();
                load(&e2);
                dumpH(e2.in);
                release(m);
              }
            need(semi);
            L4225(1);
            return;
          }
        if (((tok == kbreak)) || ((tok == kcont)))
          {
            if (tok == kbreak)
              l1 = brkLab;
            else
              {
                l1 = contLab;
                contU = 1;
              }
            if (l1 == O)
              prErr(sOPER, 5);
            else
              cmd(cGOTO, l1);
            getT();
            need(semi);
            return;
          }
        if (tok == kswit)
          {
            getT();
            m = mark();
            need(oparen);
            commaExpr(&e1);
            toInt(&e1);
            need(cparen);
            /* the value stays in A: only the jump to the dispatch comes between */
            /* (a call held at the end returns straight to it) */
            setAUInt();
            load(&e1);
            dumpH(e1.in);
            release(m);
            setAUInt();
            l1 = tnl();
            cmd(cGOTO, l1);
            l2 = tnl();
            sb = brkLab;
            k = swBase;
            sd = swDef;
            swBase = caseN;
            swDef = O;
            brkLab = l2;
            stmt();
            setAUInt();
            cmd(cGOTO, l2);
            metka(l1);
            lo = 0;
            hi = -1;
            i = swBase + 1;
            if (i <= caseN)
              {
                lo = caseK[i - 1];
                hi = lo;
              }
            while (i <= caseN)
              {
                if (caseK[i - 1] < lo)
                  lo = caseK[i - 1];
                if (caseK[i - 1] > hi)
                  hi = caseK[i - 1];
                i = i + 1;
              }
            j = caseN - swBase;
            dl = swDef;
            if (dl == O)
              dl = l2;
            /* a table from eight labels (its dispatch, 10 weighted, is the */
            /* chain's АСР, У0 for three and a third labels; common cases tend to */
            /* come first), with no more gaps than labels, or for a large switch */
            /* fewer than 2 * labels - 18 */
            if (((((hi - lo >= 0)) && ((hi - lo < 512))) && ((j >= 8))) && ((((hi - lo + 1 <= 2 * j)) || ((hi - lo + 19 < 3 * j)))))
              {
                /* dense: A := value-lo, checked against 0..hi-lo, is the index of a */
                /* table of one jump a word, as Pascal-autocode's case. Values without */
                /* a label go to the default. Under /*=Pn* / a table of more than n */
                /* entries is packed, as pas2c: two jumps a word, the index A/2, and */
                /* the bit shifted out goes to Y: МР brings it back, so the left У0 */
                /* takes an even value, the right ПБ an odd one */
                ds = ((modeP >= 0)) && ((hi - lo + 1 > modeP));
                flush();
                cv.i = hi + 1;
                putConst(&cw, F);
                putIarg(sub, cw);
                putIarg(uza, dl);
                cv.i = hi - lo + 1;
                putConst(&cw, F);
                putIarg(add, cw);
                putIarg(u1a, dl);
                if (ds)
                  putInsn('СД101');
                putInsn('УИ15');
                if (ds)
                  putInsn(yta);
                l3 = tnl();
                putIarg('15ПБ', l3);
                align();
                ГГ(l3);
                putchar(icolon);
                /* no metka: its РА7 would shift the table */
                j = lo;
                while (j <= hi)
                  {
                    l1 = dl;
                    i = swBase + 1;
                    while (i <= caseN)
                      {
                        if (caseK[i - 1] == j)
                          l1 = caseL[i - 1];
                        i = i + 1;
                      }
                    if (!ds)
                      {
                        putIarg(uj, l1);
                        putSep();
                      }
                    else
                      if (((j - lo)) % 2 == 0)
                        putIarg(uza, l1);
                      else
                        putIarg(uj, l1);
                    j = j + 1;
                  }
                align();
              }
            else
              {
                /* as pas2c: the value (in A) is compared with each label by АСР with */
                /* its difference from the one before (АСР undoes itself), then У0 */
                i = swBase + 1;
                flush();
                wy.i = 0;
                while (i <= caseN)
                  {
                    wx.i = caseK[i - 1];
                    cv.i = wx.i ^ wy.i;
                    putConst(&cw, F);
                    putIarg(aex, cw);
                    putIarg('У0', caseL[i - 1]);
                    wy.i = caseK[i - 1];
                    i = i + 1;
                  }
                if (swDef != O)
                  cmd(cGOTO, swDef);
              }
            metka(l2);
            caseN = swBase;
            swBase = k;
            swDef = sd;
            brkLab = sb;
            return;
          }
        if (((tok == kcase)) || ((tok == kdefau)))
          {
            if (swBase < 0)
              prErr(sOPER, 6);
            l1 = tnl();
            if (tok == kcase)
              {
                getT();
                if (!constant(&k))
                  prErr(sOPER, 7);
                i = swBase + 1;
                while (i <= caseN)
                  {
                    if (caseK[i - 1] == k)
                      prErr(sOPER, 8);
                    i = i + 1;
                  }
                if (caseN == 200)
                  sysErr(24);
                caseN = caseN + 1;
                caseK[caseN - 1] = k;
                caseL[caseN - 1] = l1;
              }
            else
              {
                swDef = l1;
                getT();
              }
            need(colon);
            metka(l1);
            return;
          }
      }
    m = mark();
    simple();
    release(m);
    if (((tokKind == tk0)) && ((prev == semi)))
      getT();
    else
      {
        prErr(sSIN, semi);
        skipSt();
      }
  }
  void params(register struct ident *p, unsigned *off)
  {
    struct ident *v;
    struct ident *last;
    struct ident *pt;
    struct ident *old;
    unsigned nm;
    int h;
    int more;
    int reg;
    p->alist = 0;
    p->args = 0;
    last = 0;
    regPN = 0;
    getT();
    if (((tokKind == tk0)) && ((prev == cparen)))
      {
        getT();
        return;
      }
    do {
      if (((tokKind == tk0)) && ((prev == dot)))
        {
          /* ..., after a named one: three */
          if (p->args == 0)
            prErr(sOPIS, 8);
          /* tokens, so that getT is not */
          p->args = p->args + vaF;
          getT();
          need(dot);
          need(dot);
          goto L1;
          /* slowed */
        }
      reg = ((tokKind == tkIdent)) && ((tok == kregis));
      if (reg)
        getT();
      if (!isSpec())
        prErr(sOPIS, 7);
      spec(&pt);
      declr(pt, &nm, &pt, &h, &old);
      more = ((tokKind == tk0)) && ((prev == comma));
      if (pt == 0)
        {
          if ((((p->args != 0)) || more) || ((nm != O)))
            prErr(sOPIS, 8);
        }
      else
        {
          if (pt->k == kArr)
            pt = mkPtr(pt->bas);
          if (pt->sz != 1)
            prErr(sOPIS, 9);
          v = (struct ident *)malloc(7);
          /* no trace: 7 words */
          v->cl = cConst;
          {
            v->nm = nm;
            v->lev = level;
            v->nxt = idTable[h];
          }
          idTable[h] = v;
          v->vty = pt;
          v->off = (*off);
          alfAdd(off, 1);
          p->args = p->args + 1;
          if (reg && ((regPN < 3)))
            {
              regPN = regPN + 1;
              regP[regPN - 1] = v;
            }
          if (last == 0)
            p->alist = v;
          else
            last->bas = v;
          last = v;
        }
      if (more)
        getT();
    } while (!(!more));
   L1:
    need(cparen);
    if (last != 0)
      last->bas = p;
  }
  void mkSig(struct ident *rt, register struct ident **s)
  {
    struct ident *v;
    struct ident *last;
    struct ident *pt;
    struct ident *old;
    unsigned nm;
    int h;
    int more;
    (*s) = (struct ident *)malloc(10);
    {
      (*s)->nm = O;
      (*s)->lev = level;
      (*s)->nxt = 0;
      (*s)->bas = 0;
      (*s)->cl = cFun;
      (*s)->sz = rt;
      (*s)->k = 0;
      (*s)->lo = O;
      (*s)->hi = O;
      (*s)->args = 0;
    }
    last = 0;
    getT();
    if (((tokKind == tk0)) && ((prev == cparen)))
      {
        getT();
        return;
      }
    do {
      if (((tokKind == tk0)) && ((prev == dot)))
        {
          if ((*s)->args == 0)
            prErr(sOPIS, 8);
          (*s)->args = (*s)->args + vaF;
          getT();
          need(dot);
          need(dot);
          goto L1;
        }
      if (!isSpec())
        prErr(sOPIS, 7);
      spec(&pt);
      declr(pt, &nm, &pt, &h, &old);
      more = ((tokKind == tk0)) && ((prev == comma));
      if (pt == 0)
        {
          if ((((*s)->args != 0)) || more)
            prErr(sOPIS, 8);
        }
      else
        {
          if (pt->k == kArr)
            pt = mkPtr(pt->bas);
          if (pt->sz != 1)
            prErr(sOPIS, 9);
          v = (struct ident *)malloc(6);
          {
            register struct ident *rp = v;
            rp->nm = O;
            rp->lev = level;
            rp->nxt = 0;
            rp->bas = 0;
            rp->cl = cVar;
            rp->sz = pt;
          }
          (*s)->args = (*s)->args + 1;
          if (last == 0)
            (*s)->alist = v;
          else
            last->bas = v;
          last = v;
        }
      if (more)
        getT();
    } while (!(!more));
   L1:
    need(cparen);
  }
  void funDef(struct ident *rt, unsigned nm, int h, struct ident *old)
  {
    unsigned skip;
    unsigned sb;
    unsigned sc;
    int pn;
    int r;
    int cf;
    int r1;
    int pu;
    struct ident *p1;
    struct ident *sm;
    if (old != 0)
      {
        if (((old->cl != cFun)) || ((old->chain == 0)))
          {
            prErr(sOPIS, 1);
            old = 0;
          }
      }
    if (old == 0)
      {
        obj1 = (struct ident *)malloc(11);
        /* to chain: 11 words */
        v26 = tnl();
        v27 = tnl();
        {
          register struct ident *rp = obj1;
          rp->nm = nm;
          rp->lev = level;
          rp->nxt = idTable[h];
          rp->bas = 0;
          rp->cl = cFun;
          rp->sz = rt;
          rp->k = 0;
          rp->lo = v27;
          rp->hi = v26;
          rp->args = 0;
          rp->chain = 0;
        }
        idTable[h] = obj1;
        if (nm == /*=A1*/ 'main')
          mainId = obj1;
      }
    else
      obj1 = old;
    v28 = level;
    alfAdd(&level, 1);
    /* functions nest at most two deep (level 4), as deep as СИ's own source, */
    /* so that the registers M(level+1..level+3) exist for register pointers */
    pn = mapai(level);
    if (pn > 4)
      prErr(sOPIS, 26);
    v27 = /*=A0*/ '6';
    v2L = mark();
    sm = scopeM;
    scopeM = v2L;
    params(obj1, &v27);
    v25 = mark();
    protoD = 0;
    if (((tokKind == tk0)) && ((((prev == semi)) || ((prev == comma)))))
      {
        if (old == 0)
          {
            obj1->chain = fwdProcList;
            fwdProcList = obj1;
          }
        level = v28;
        trim(idTable, v2L);
        trim(idTabA, v2L);
        scopeM = sm;
        protoD = 1;
        /* the ; or , is decl's */
        return;
      }
    if (old != 0)
      {
        /* the prototype is satisfied */
        if (fwdProcList == obj1)
          fwdProcList = obj1->chain;
        else
          {
            obj2 = fwdProcList;
            while (obj2->chain != obj1)
              obj2 = obj2->chain;
            obj2->chain = obj1->chain;
          }
        obj1->chain = 0;
      }
    if (((tokKind != tk0)) || ((prev != obrace)))
      {
        prErr(sOPIS, 10);
        skipSt();
        level = v28;
        scopeM = sm;
        return;
      }
    if (v28 != '1')
      {
        /* nested, as in pasauto: its code */
        setAUInt();
        /* goes where the parent is, so */
        skip = tnl();
        /* jump over it */
        cmd(cGOTO, skip);
        sb = brkLab;
        sc = contLab;
        brkLab = O;
        contLab = O;
      }
    pn = pinB;
    pinB = pinN;
    /* the outer pins are not this function's */
    r = pinR;
    pinR = 0;
    cf = curFn;
    pu = pinMx;
    pinMx = 0;
    /* register formals, pointers to words, as the block's register pointers; */
    /* a parameter's bas chains the list, so pinV gets a record of its own, */
    /* found by its offset; L4225 loads the registers after the prologue */
    r1 = 1;
    while (r1 <= regPN)
      {
        p1 = regP[r1 - 1];
        if (isWPtr(p1->vty) && ((pinR < 3)))
          {
            pinN = pinN + 1;
            pinV[pinN - 1] = (struct ident *)malloc(7);
            pinV[pinN - 1]->lev = p1->lev;
            pinV[pinN - 1]->off = p1->off;
            pinV[pinN - 1]->bas = pinNew();
          }
        r1 = r1 + 1;
      }
    programme(&v27, &obj1);
    fnF[curFn - 1] = fnF[curFn - 1] + pinMx;
    /* the registers its entry saves */
    svU[(fnF[curFn - 1]) / 8 - 2][pinMx] = 1;
    v2D = mapai(v27);
    v27 = mapia(v2D - 2 - pinMx);
    /* Zik has pushed 2+k words */
    curFn = cf;
    pinMx = pu;
    pinN = pinB;
    pinB = pn;
    pinR = r;
    P4511(7, obj1->lbl, v27);
    level = v28;
    release(v25);
    trim(idTable, v2L);
    trim(idTabA, v2L);
    scopeM = sm;
    protoD = 0;
    if (v28 != '1')
      {
        cmd(cLAB, skip);
        curAU = 1;
        brkLab = sb;
        contLab = sc;
      }
    getT();
  }
  void decl(void)
  {
    struct ident *bt;
    struct ident *t2;
    struct ident *v;
    struct ident *old;
    unsigned nm;
    int h;
    struct expr e1;
    struct expr e2;
    int more;
    void addVar(void)
    {
      if (old != 0)
        prErr(sOPIS, 1);
      if (t2 == 0)
        {
          prErr(sOPIS, 2);
          t2 = intType;
        }
      v = (struct ident *)malloc(7);
      /* no trace: 7 words */
      {
        register struct ident *rp = v;
        rp->nm = nm;
        rp->lev = level;
        rp->nxt = idTable[h];
        rp->bas = 0;
        rp->cl = cVar;
        rp->sz = t2;
        rp->k = v2B;
      }
      lastVar = v;
      idTable[h] = v;
      alfAdd(&v2B, t2->sz);
      if (((tokKind == tk0)) && ((prev == eq)))
        {
          getT();
          if ((((tokKind == tkStr)) && ((t2->k == kArr))) && ((t2->bas == charType)))
            {
              if (t2->sz == 0)
                {
                  /* char s[] = "...": its length */
                  t2 = mkArr(charType, strLen + 1);
                  v->vty = t2;
                  alfAdd(&v2B, t2->sz);
                }
              {
                e1.ek = ek1;
                e1.off = v->off;
                e1.reg = level;
                e1.ty = t2;
                e1.in = 0;
                e1.inv = 0;
              }
              {
                e2.ek = ek1;
                e2.off = tok;
                e2.reg = O;
                e2.ty = t2;
                e2.in = 0;
                e2.inv = 0;
              }
              if (level == '1')
                {
                  if (gsN == 32)
                    sysErr(25);
                  gsN = gsN + 1;
                  gsD[gsN - 1] = v->off;
                  gsS[gsN - 1] = tok;
                  gsT[gsN - 1] = t2;
                }
              else
                {
                  setAUInt();
                  P13734(&e1, &e2);
                }
              getT();
              return;
            }
          doExpr(&e2);
          toInt(&e2);
          {
            e1.ek = ek1;
            e1.off = v->off;
            e1.reg = level;
            e1.ty = t2;
            e1.in = 0;
            e1.inv = 0;
          }
          if (level == '1')
            {
              load(&e2);
              e1.in = e2.in;
              form2(fCMD, &e1, atx);
              append(gInit, &e1.in);
              gInit = e1.in;
            }
          else
            {
              setAUInt();
              P13734(&e1, &e2);
              lastInit = 1;
            }
        }
    }
    dSeen = 1;
    if (((tokKind == tkWord)) && ((tok == ktyped)))
      {
        getT();
        spec(&bt);
        declr(bt, &nm, &t2, &h, &old);
        if (old != 0)
          prErr(sOPIS, 1);
        v = (struct ident *)malloc(7);
        {
          register struct ident *rp = v;
          rp->nm = nm;
          rp->lev = level;
          rp->nxt = idTable[h];
          rp->bas = t2;
          rp->cl = cType;
          rp->sz = 1;
          rp->k = kAlias;
        }
        idTable[h] = v;
        need(semi);
        return;
      }
    spec(&bt);
    if (((tokKind == tk0)) && ((prev == semi)))
      {
        getT();
        return;
      }
    declr(bt, &nm, &t2, &h, &old);
    /* as ccom's declRun: a name followed by ( is a function, among variables */
    /* too, and a prototype may be followed by more declarators */
    do {
      if (((tokKind == tk0)) && ((prev == oparen)))
        {
          funDef(t2, nm, h, old);
          if (!protoD)
            return;
          /* a definition ends it */
        }
      else
        addVar();
      more = ((tokKind == tk0)) && ((prev == comma));
      if (more)
        {
          lookup = 0;
          getT();
          declr(bt, &nm, &t2, &h, &old);
        }
    } while (!(!more));
    need(semi);
  }
  void header(void)
  {
    struct ident *prog;
    unsigned v33;
    int i;
    int k;
    int m;
    /* the constant pool from *an to *ak: octal words, no leading zeros, each
       with a comma; the digits are taken from the right into d until the word
       is 0 (>> on a word fills with zeros), then put from the left */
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
    /* header */
    prog = (struct ident *)malloc(11);
    prog->nm = /*=A1*/ 'СИ';
    prog->orignm = div;
    prog->lbl = utm;
    prog->alist = 0;
    prog->args = 0;
    prog->vty = 0;
    v33 = zero;
    getT();
    if (modeL)
      ГГ(/*=A0*/ 'ПВ;``К');
    else
      ГГ('В;` `К');
    { putstr("Д=0000,ЗАГР=77040,LОАD,UNLОАD,СН,Ч=12,LI=4,ИА=74000,УРЕГ=ИА(3),Z0=УРЕГ(2),ПБИ15,ЕF,Н,Т,Е,ОС=Е(5),SL=ОС(2),Z64,РR=SL(10),МОD=РR(3),VR,СПТ,СПЛ,RF=VR(5),ЧМ1,ГТ=RF(5),RС=ГТ(6),СР=RС(4),АВ,ОВ,RWF,СТХТ=ОВ(5),WS,WС,WА,WВ,WI,WR,WL,ОWS,ОWС,ОWА,ОWВ,ОWI,ОWR,ОWL,ИК=ОWL(2),СЧ,ЗЧ,ЦУ=74136,ТR=74141,D=74145,N=74151,РА=74173,R=74202,АL=74206,GI=74222,RI=74251,РО=74257,RО=74313,МI=74323,UN=74337,РF=74715,GF=74760,С");
        putstr("L=75075,ГА=75104,ЯГА=75115,ТNL=75165,ОV=75241,IА=75361,АI=75363,ГГ=75365,Ф=75675,RSR=75714,РRNТF=74035,РUТС=74040,FРRNТ=74042,GЕТС=74055,FОРЕN=74064,FСLОS=74066,Н;КД,К;"); }
    programme(&v33, &prog);
    P3330();
    /* ВЫХ, ВЫХi: return from a C function of level 2, i with the result in A, */
    /* as pas2c's C/E does (АДСИС's Е loads the caller's frame through A): */
    /* M17 := M13, Mi := the old Mi from frame word 2, M13 := the caller's */
    /* frame, then to the return address, all through ИК/ПА; РА3 first, since */
    /* a caller is in integer mode after a call (a real result may have left */
    /* real mode). ВЫХiSk, ..., ВЫХiS1 before it give back the k registers */
    /* Zik saved in frame words 3..2+k, by ИК/ПА too, so A is kept. */
    i = 2;
    while (i <= 7)
      {
        if (extras[i - 1] != O)
          {
            m = 3;
            while (((m > 0)) && (!(svU[i - 2][m])))
              m = m - 1;
            for (k = m; k >= 1; k--)
              {
                wVyx(i);
                printf("S\126\077:13ИК\126\077=\126\077ПА,", k, k + 2, i + k);
              }
            wVyx(i);
            printf(":РА3=13ПИ17,13ИК2=\126\077ПА,13ИК=13ПА,17ИК1=ПБ,", i);
          }
        i = i + 1;
      }
    /* setjmp/longjmp, as pas2c's: a jmp_buf is 9 words, M13 (the frame), */
    /* M17 (the stack), M16 (where setjmp returns), then M2..M7 (the display */
    /* and the register pointers), which the frames longjmp skips do not give */
    /* back. SJ: A = jb, returns 0. LJ: A = jb, the value on the stack (0 */
    /* gives 1); it loads the registers through C, which leaves A alone */
    if (sjUse)
      putstr("SJ:УИ14=ВИ13,14ЗЧ=ВИ17,14ЗЧ1=ВИ16,14ЗЧ2=ВИ2,14ЗЧ3=ВИ3,14ЗЧ4=ВИ4,14ЗЧ5=ВИ5,14ЗЧ6=ВИ6,14ЗЧ7=ВИ7,14ЗЧ10=СЧ,РА3=16ПБ,");
    if (ljUse)
      putstr("LJ:УИ14=17СЧ,СР=У1LJ1,15ПА1=ВИ15,LJ1:14ИК=13ПА,14ИК1=17ПА,14ИК3=2ПА,14ИК4=3ПА,14ИК5=4ПА,14ИК6=5ПА,14ИК7=6ПА,14ИК10=7ПА,РА7=14ИК2,ПБ=,");
    /* each function's entry and exit, now that the helpers are defined */
    if (fnN > 0)
      {
        ГГ('Э;');
        i = 1;
        while (i <= fnN)
          {
            k = (fnF[i - 1]) / 8;
            m = (fnF[i - 1]) % 4;
            /* the registers saved */
            ГГ(pfx('Z', fnL[i - 1]));
            printf(":Z\126\077", k * 10 + m);
            if ((fnF[i - 1]) % 8 >= 4)
              putchar('U');
            { ГГ(','); ГГ(pfx('X', fnL[i - 1])); }
            putchar(':');
            wVyx(k);
            if (m > 0)
              printf("S\126\077", m);
            putchar(icomma);
            i = i + 1;
          }
        ГГ('К;');
      }
    if (bytes)
      {
        /* ЛБ: A = byte address p -> A = the byte. p times the reciprocal of 6 */
        /* is q, the word, to М15, and in Y the fraction f = k/6 and a little. */
        /* f*(-48) is -8k-1, to М11: the byte is word q >> (40 - 8k) & 0377. */
        putstr("ЛБ:РА3=АУ");
        ГГ(inv6);
        putstr(",УИ15=МР100,АУ");
        ГГ(cM48);
        putstr("=УИ11,15СЧ=11СД151,ЛУ");
        ГГ(c377);
        ГГ('=14ПБ,');
        /* ЗБ: stack top = p, A = the byte; pops p, returns the byte in A. */
        /* f*48 is 8k, to М11, and the word gets */
        /* w ^= (w & (0377<<40 >> 8k)) ^ (c<<40 >> 8k) */
        putstr("ЗБ:РА3=ЛУ");
        ГГ(c377);
        putstr(",17СМ-2=АУ");
        ГГ(inv6);
        putstr(",УИ15=МР100,АУ");
        ГГ(c48);
        putstr("=УИ11,17СЧ-1=СД30,11СД100=СМ");
        ГГ(cHi);
        putstr(",11СД100=15ЛУ,17СР=15СР,15ЗЧ=17СЧ,17СА-1=14ПБ,");
      }
    putstr("Х:Н;11,С;");
    dumpConst(&pool[9 - 1], &pool[poolIdx - 1]);
    ГГ('Н;1,С;');
    printOct(withSp(prog->nm));
    putchar(icomma);
    printOct(getDate());
    printf("\126\061Н;5,Л;ДХ,Н;7,К;10ПВУРЕГ=", icomma);
    ГГ(utc);
    putSep();
    putstr("10СА-10=10ПБАД,");
    P4511(7, utm, v33);
  }
  /* programme */
  if (tok == sp)
    {
      init();
      if (ich == hatch)
        {
          /* the very first character; a */
          ich = getchar();
          /* marker there is #1 */
          if (ich > '9')
            second();
          ppDone = T;
          lineNum = 0;
          while (ich != endl)
            ich = getchar();
        }
      header();
      return;
    }
  v2B = (*a21);
  /* As pasauto: each function is an autocode block, so that its labels leave */
  /* AITM's name table at Е; (the function's own name is global, with *) */
  v2J = level == '1';
  if (!v2J)
    {
      align();
      ГГ('В;К;');
    }
  v2V = O;
  v2T = O;
  hiB = 0;
  caseN = 0;
  swBase = -1;
  gsN = 0;
  curAU = 1;
  if (level == '1')
    {
      scopeM = mark();
      sharePtr(intType);
      sharePtr(charType);
      sharePtr(alfaType);
      /* int *, char *, */
      sharePtr(realType);
      sharePtr(0);
      /* unsigned *, double *, void * */
      while (((tokKind != tk0)) || ((prev != eofc)))
        {
          if (isSpec() || ((((tokKind == tkWord)) && ((tok == ktyped)))))
            decl();
          else
            {
              prErr(block, 1);
              skipSt();
            }
        }
      if (fwdProcList != intType)
        prErr(block, 23);
      if (mainId == 0)
        prErr(block, 24);
    }
  v26 = tnl();
  if ((((v26 & 00160377700000000) != 0)) && ((seqGOST != 75)))
    {
      seqGOST = seqGOST + 1;
      seqITM = МАРГА(seqGOST);
      tnlset(seqITM);
    }
  L4225(0);
  curLab = O;
  if (level == '1')
    {
      /* C globals start as zero: 1:12 and up */
      v2D = mapai(v2B);
      v2D = v2D - 10;
      if (v2D > 0)
        {
          putIarg(XTA, zero);
          v26 = mapia(v2D);
          { ГГ('15ПА-'); ГГ(v26); }
          putSep();
          v28 = tnl();
          metka(v28);
          v26 = mapia(v2D + 10);
          putIarg('1ИА', v26);
          putInsn('15ЗЧ');
          { ГГ('15КЦ'); ГГ(v28); }
          putSep();
        }
      v2D = 1;
      while (v2D <= gsN)
        {
          /* global char arrays from strings */
          {
            e1.ek = ek1;
            e1.off = gsD[v2D - 1];
            e1.reg = level;
            e1.ty = gsT[v2D - 1];
            e1.in = 0;
            e1.inv = 0;
          }
          {
            e2.ek = ek1;
            e2.off = gsS[v2D - 1];
            e2.reg = O;
            e2.ty = gsT[v2D - 1];
            e2.in = 0;
            e2.inv = 0;
          }
          P13734(&e1, &e2);
          v2D = v2D + 1;
        }
      dump(gInit);
      if (heapUse || ((modeK != 100)))
        {
          /* as pasauto: CL makes a heap of modeK K words at M17 (4K unless */
          /* /*=Kn* / says otherwise), after the globals are cleared, which would */
          /* clear its control pair; without it AL uses whatever pair 75231 holds */
          if (modeK == 100)
            modeK = 4;
          ГГ('12ПА');
          v26 = mapia(modeK * 1024);
          putInsn(v26);
          cmd(call16, 'СL');
        }
      if (mainId != 0)
        cmd(call16, mainId->orignm);
      if (exitLab != O)
        cmd(cLAB, exitLab);
      /* exit(): M13 = M1 already */
      curAU = 0;
      setAUInt();
      /* print a last line without '\n': АДСИС's OUTPUT holds one when its */
      /* pointer 75224 has left the start 75205 or its byte mask 74254 the */
      /* initial 74216 (RO resets both, PO moves them) */
      v26 = tnl();
      v28 = tnl();
      putIarg(XTA, '75224');
      putIarg(aex, '75205');
      putIarg('У1', v28);
      putIarg(XTA, '74254');
      putIarg(aex, '74216');
      putIarg('У0', v26);
      cmd(cLAB, v28);
      putAlign('16ПВРR');
      cmd(cLAB, v26);
    }
  else
    {
      lb0 = labN;
      lb1 = labB;
      labB = labN;
      getT();
      while (((tokKind != tk0)) || ((((prev != cbrace)) && ((prev != eofc)))))
        stmt();
      v2D = labB + 1;
      while (v2D <= labN)
        {
          /* a goto to a label never defined */
          if (!(labD[v2D - 1]))
            {
              tok = labNm[v2D - 1];
              prErr(sOPER, 11);
            }
          v2D = v2D + 1;
        }
      labN = lb0;
      labB = lb1;
    }
  v2D = mapai(v2B);
  if (hiB > v2D)
    v2B = mapia(hiB);
  /* the deepest block's words */
  L4225(1);
  align();
  if (!v2J)
    ГГ('Е;К;');
  (*a21) = v2B;
}
int time(void)
{
  int rsl;
  asm("Э0634=,ПБВЫХ=,");                /* the time, returned in A */
  return rsl;
}
int srcDsc(void)
{
  int rsl;
  asm("ИА67120=СЧ,ПБВЫХ=,");            /* the driver's word, in A */
  return rsl;
}
int main()
{
  ich = getchar();                /* input@ */
  elapsed = time();
  asm("ЗЧ75776=,");                     /* A is still elapsed */
  tok = sp;
  if (srcDsc() == 0250000)
    puts(/*=A1*/ " ПРЕПРОЦЕССОР: 0 ОШИБОК");
  else
    puts(" СИ-АВТОКОД 0.1");
  programme(&tok, &curId);
  if (errSeen)
    fatal(1);
  putstr(/*=A0*/ "Н;66005,Е;!\1400000000");
  tok = mapia(poolIdx + 1);
  asm("ПБZ0=,");                        /* A is still tok */
}
