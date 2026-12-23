// Float arithmetic on constants, for the constant folder (optimize.obj).
// build: /GS
// @ 0x10061bc0 open 79% regalloc: switch tables now generated but anonymous, b/a live ranges assigned to esi/ebx the other way, profile block order; frame matches with /GS 79%

class TupleType {
public:
    unsigned bits;                  // bits 0..11 size, 12..16 base type
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

struct s_realt {
    unsigned short w[5];            // 10-byte x87 value
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // +0x04
    unsigned long opcode;           // +0x08
    unsigned char kind;             // +0x0c
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;        // +0x0f
    TupleType type;                 // +0x10
    int field_14;
    int field_18;
    unsigned operandFlags;          // +0x1c
    unsigned short line;
    unsigned short field_22;
    unsigned field_24;              // +0x24: start of a float constant's value
    Tuple *src;                     // +0x30
    Tuple *dst;                     // +0x34

    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *MakeFloatConst(TupleType type, s_realt *r);
};

// Operator opcodes, 17.00 numbering.
enum {
    OPARG = 0x50d,
    OPASSIGN = 0x510,
    OPLOAD = 0x512,
    OPCONVERT = 0x514,
    OPNOT = 0x515,
    OPNEG = 0x516,
    OPOVCHECK = 0x51c,
    OPOVCONVERT = 0x51d,
    OPRET = 0x528,
    OPADD = 0x52c,
    OPSUB = 0x52d,
    OPMUL = 0x52e,
    OPMULHI = 0x52f,
    OPSHL = 0x530,
    OPAND = 0x531,
    OPOR = 0x532,
    OPXOR = 0x533,
    OPDIV = 0x534,
    OPREM = 0x535,
    OPDIVREM = 0x536,
    OPSHR = 0x537,
    OPRNGCHECK = 0x538,
    OPCMP = 0x53d,
    OPEQ = 0x53e,
    OPSWITCH = 0x550,
    OPINTRINSIC = 0x553,
};

typedef int (__fastcall *FLTFN)(void *, void *, s_realt *, int);
struct flt_entry {
    unsigned op;
    FLTFN fn;
};

extern int Flzero;                  // the zero constant
extern unsigned char g_1006184b[];
extern void *g_10061d3c[];

unsigned char __fastcall FPMOperationIsAllowed(int operation);
int __fastcall FMneg(void *src, s_realt *dst, int allowed);
int __fastcall FMcompare(int op, void *a, void *b);
Tuple *__fastcall const_cvt(Tuple *c, TupleType type, Tuple *t);
void __fastcall warning(int a, int b);

extern __declspec(thread) int tls_f6f4;
extern __declspec(thread) unsigned char tls_f6fc;

static int __fastcall _FMadd(void *a, void *b, s_realt *r, int c) { return 0; }
static int __fastcall _FMsub(void *a, void *b, s_realt *r, int c) { return 0; }
static int __fastcall _FMmul(void *a, void *b, s_realt *r, int c) { return 0; }
static int __fastcall _FMdiv(void *a, void *b, s_realt *r, int c) { return 0; }

static const flt_entry g_100018b8[] = {
    { OPADD, _FMadd },
    { OPSUB, _FMsub },
    { OPMUL, _FMmul },
    { OPDIV, _FMdiv },
    { 0, 0 },
};

Tuple *__fastcall OptApplyFloatArith(Tuple *t, TupleType type, Tuple *a, Tuple *b)
{
    s_realt r;
    Tuple *k;

    if ((type.bits & 0x1f000) != 0x5000 && t->opcode != OPCONVERT)
        return 0;
    if (a->kind != 8 || (b != 0 && b->kind != 8))
        return 0;
    switch (t->opcode) {
    case OPARG:
    case OPASSIGN:
    case OPLOAD:
    case OPOVCHECK:
    case OPOVCONVERT:
    case OPRET:
    case OPMULHI:
    case OPDIVREM:
    case OPCMP:
    case OPEQ:
    case OPSWITCH:
    case OPINTRINSIC:
        return 0;
    case OPCONVERT:
        return const_cvt(a, type, t);
    case OPNEG:
        FMneg(&a->field_24, &r, FPMOperationIsAllowed(0x21));
        k = Tuple::MakeFloatConst(type, &r);
        Tuple::ReplaceSrc(t, a, k);
        return const_cvt(k, type, t);
    case OPDIV:
        if (FMcompare(1, &b->field_24, &Flzero) != 0)
            return 0;
        // fall through
    case OPADD:
    case OPSUB:
    case OPMUL:
        if (!FPMOperationIsAllowed(0xe))
            return 0;
        if (!FPMOperationIsAllowed(3)) {
            if (FMcompare(1, &a->field_24, &Flzero) != 0 || FMcompare(1, &b->field_24, &Flzero) != 0)
                return 0;
        }
        const flt_entry *p = g_100018b8;
        while (p->op != 0 && p->op != (unsigned)t->opcode)
            p++;
        if (p->fn(&a->field_24, &b->field_24, &r, FPMOperationIsAllowed(0x21)) != 0) {
            if (tls_f6f4 == 2 && tls_f6fc == 0) {
                warning(2, 0x2f4);
                tls_f6fc = 1;
            }
            return 0;
        }
        k = Tuple::MakeFloatConst(type, &r);
        Tuple::ReplaceSrc(t, a, k);
        return const_cvt(k, type, t);
    }
    return 0;
}
