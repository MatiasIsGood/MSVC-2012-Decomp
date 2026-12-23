// Lowering of the strlen intrinsic: builds the byte-scan loop for a string argument.
struct tagMOD;

struct tagSYM {
    char field_0[0x18];
    void *field_18;          // 0x18
    char field_1c[0x2b];
    unsigned short field_47;  // 0x47
};

struct TupleType {
    unsigned bits;
};

class Tuple {
public:
    int field_0;             // 0x00
    Tuple *next;             // 0x04
    unsigned long opcode;    // 0x08
    unsigned char kind;      // 0x0c
    char field_d[3];
    TupleType type;          // 0x10
    char field_14[8];
    unsigned field_1c;       // 0x1c
    char field_20[4];
    tagSYM *sym;             // 0x24
    tagSYM *field_28;        // 0x28
    char field_2c[4];
    Tuple *src;              // 0x30
    Tuple *dst;              // 0x34
};

typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);

struct tagMOD {
    char field_0[0xdca0];
    TupleType field_dca0;    // 0xdca0
    char field_dca4[0x50];
    int field_dcf4;          // 0xdcf4
};
extern __declspec(thread) tagMOD *tls_850;

extern TupleType g_103fa5c8, g_103fa5cc, g_103fa608;
extern int FWvmSafe;

unsigned long __fastcall LoMOVorLEA(Tuple *t);
Tuple *__fastcall MakeTmpUnary(unsigned op, TupleType type, Tuple *operand, InsertFn fn, Tuple *where);
Tuple *__fastcall MakeTmpVar(TupleType type);
Tuple *__fastcall MakeUnary(unsigned op, TupleType type, Tuple *dst, Tuple *src, InsertFn fn, Tuple *where);
Tuple *__fastcall MakeIntConst(TupleType type, __int64 value, InsertFn fn, Tuple *where);
Tuple *__fastcall MakeLabel(void *label);
void *__fastcall newlabel();
Tuple *__fastcall MakeIndir(unsigned op, TupleType type, Tuple *a, Tuple *b, Tuple *c);
Tuple *__fastcall MakeTmpReg(TupleType type);
Tuple *__fastcall MakeBinary(unsigned op, TupleType type, Tuple *a, Tuple *b);
Tuple *__fastcall MakeBranch(unsigned op, unsigned char cc, Tuple *cond, Tuple *target, InsertFn fn, Tuple *where);
void __fastcall LoAssignResult(Tuple *dst, Tuple *src, Tuple *where);
unsigned __fastcall MscGetSrcPasIndex(Tuple *t);
void __fastcall InsertBefore(Tuple *where, Tuple *t);

// @ 0x10150660 open 63%
Tuple *__fastcall CgiStringLengthMain(Tuple *t, Tuple **const pp, int flag)
{
    Tuple *arg = *pp;
    TupleType ty = arg->type;
    TupleType poolType = flag ? g_103fa5c8 : g_103fa5cc;
    unsigned flags = flag ? 1 : 0;
    Tuple *load = MakeTmpUnary(LoMOVorLEA(arg), ty, arg, InsertBefore, t);
    Tuple *tmpVar = MakeTmpVar(ty);
    MakeUnary(0x13b, ty, load->dst, tmpVar, InsertBefore, t);
    Tuple *counter = MakeTmpVar(tls_850->field_dca0);
    Tuple *zero = MakeIntConst(tls_850->field_dca0, -1, InsertBefore, t);
    MakeUnary(0x13b, tls_850->field_dca0, load->dst, zero, InsertBefore, t);
    Tuple *label = MakeLabel(newlabel());
    *(unsigned short *)((char *)label->sym + 0x47) |= 4;
    InsertBefore(t, label);
    MakeUnary(0xf7, tls_850->field_dca0, counter, label, InsertBefore, t);
    Tuple *test = MakeTmpUnary(0x13b, ty, arg, InsertBefore, t);
    Tuple *scan = MakeTmpUnary(0x13b, tls_850->field_dca0, test->dst, InsertBefore, t);
    if (tls_850->field_dcf4 != 0 && FWvmSafe == 0) {
        unsigned pas = MscGetSrcPasIndex(load);
        Tuple *ind = MakeIndir(0x4ff, poolType, load, 0, scan->dst);
        ind->field_1c ^= (ind->field_1c ^ flags) & 0xf;
        Tuple *reg = MakeTmpReg(g_103fa608);
        reg->field_28 = (tagSYM *)((char *)tls_850 + 0x89e4);
        Tuple *offset = MakeIntConst(poolType, 0, InsertBefore, t);
        Tuple *add = MakeBinary(0x32, poolType, ind, offset);
        reg->sym->field_18 = (tagSYM *)add;
        MakeBranch(0xff, 2, add->dst, scan, InsertBefore, t);
    }
    Tuple *result = MakeTmpUnary(0x13b, tls_850->field_dca0, scan->dst, InsertBefore, t);
    LoAssignResult(load->dst, result->dst, t);
    return result;
}


