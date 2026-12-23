// PpSsaSplitComplexLea: splits a complex LEA into simpler address expressions.
// build: ltcg
struct tagSYM;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                        // 0x04
    int opcode;                         // 0x08
    unsigned char kind;                 // 0x0c
    unsigned char flags;                // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                     // 0x10
    union { int field_14; unsigned ssaFlags; };               // 0x14
    union { Tuple *prev; int field_18; Tuple *def; };         // 0x18
    union { int field_1c; unsigned operandFlags; };           // 0x1c
    int line;                           // 0x20
    union { tagSYM *sym; int field_24; };                     // 0x24
    union { int field_28; tagSYM *reg; };                     // 0x28
    union { int field_2c; void *indirect; };                  // 0x2c
    Tuple *src;                         // 0x30
    Tuple *dst;                         // 0x34
    int field_38;
    int field_3c;
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;                 // 0x08
    char field_9[0x17];
    int field_20;                       // 0x20
};

extern __declspec(thread) char tls_8[];
extern unsigned char RegAttrib[];

Tuple *MakeUnary(unsigned, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *MakeEa(unsigned, TupleType, tagSYM *, long, Tuple *, Tuple *);
Tuple *MakeIntConst(TupleType, __int64);
Tuple *MakeDataAddr(unsigned, tagSYM *);
Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
Tuple *PrependSrc(Tuple *, Tuple *);
Tuple *AppendSrc(Tuple *, Tuple *);
Tuple *Copy(Tuple *, int);
int MapOpcode(int);
void SsaAddForwardEdge(Tuple *, Tuple *);
void SsaAddAllUses(Tuple *);
void SsaRemoveAllUses(Tuple *);
int PpCcLiveAtTuple(Tuple *);
void PpAddCcDst(Tuple *);
void PpSsaRetypeReg(Tuple *, Tuple *);
Tuple *PpSsaAllocateTmpIntReg(Tuple *);
void set_ssa_DefNo(Tuple *, int);
void __fastcall InsertBefore(Tuple *, Tuple *);

// @ 0x100e7920 open 15%
int __fastcall PpSsaSplitComplexLea(Tuple *t, Tuple **pout)
{
    char *state = tls_8;
    __assume(state != 0);
    if (*(int *)(state + 0x115a4) == 0)
        return 0;
    Tuple *dst = t->dst;
    Tuple *src = t->src;
    if (dst->kind != 1)
        return 0;
    tagSYM *dsym = (tagSYM *)dst->sym;
    if (!dsym || dsym->kind != 1)
        return 0;
    if ((1 << dsym->kind) & 6) {
        if (dsym->kind != 1)
            return 0;
        if (RegAttrib[dsym->field_20] & 4)
            return 0;
    } else {
        if (!((1 << dsym->kind) & 0x60))
            return 0;
    }
    if (dst->prev == 0)
        return 0;
    if (src->kind != 5)
        return 0;

    int lo = src->field_2c;
    long off = src->field_38;
    Tuple *base = src->src;
    Tuple *index = src->dst;
    int hi = off < 0 ? -1 : 0;
    int isEa = src->opcode == 0x500;
    if (!isEa) {
        if (!base || base->kind != 1)
            return 0;
        tagSYM *bsym = (tagSYM *)base->sym;
        if (!bsym || bsym->kind != 1)
            return 0;
        if (bsym->field_20 == 5)
            return 0;
        if (!index)
            return 0;
    }
    (void)lo;
    (void)hi;
    if (off != 0 || isEa) {
        // the address has a displacement or is already a plain EA
    }
    Tuple *tmp = PpSsaAllocateTmpIntReg(t);
    if (!tmp)
        return 0;
    Tuple *split = Copy(src, 0);
    Tuple *ea = MakeEa(0x501, t->type, 0, 0, split, 0);
    ReplaceSrc(t, src, ea);
    SsaRemoveAllUses(t);
    MapOpcode(3);
    t->opcode = MapOpcode(3);
    PpAddCcDst(t);
    SsaAddAllUses(t);
    (void)tmp;
    *pout = t;
    return 1;
}
