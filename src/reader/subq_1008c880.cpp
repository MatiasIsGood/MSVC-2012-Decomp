// @ 0x1008c880 open 85% regalloc: profile block order and register allocation differ (pstk in esi not edi, no ebp frame/local, mask not kept in a register, and al not cl for the setcc); the body otherwise follows the 2005 source with the 2012 helpers.
// RdrGetCondCode: turns the top expression into a condition code (compares it
// with 0 when it is not a compare already), reader.obj.
#pragma warning(disable: 4091)

class Tuple;

struct tagTUPSTACK {
    tagTUPSTACK *next;                              // +0
    void *held;                                     // +4
    Tuple *top;                                     // +8
    int flags;                                      // +0xc
};

struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;                             // +8
    unsigned char pad_9[3];
    int field_c;
    int field_10;
    int field_14;
    int def;                                        // +0x18
};

struct s_realt { float value; };

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    bool operator==(const TupleType &other) const { return bits == other.bits; }
    static bool EquivType(const TupleType &a, const TupleType &b) { return a.bits == b.bits; }
};

struct tagBLOCK;
class Tuple {
public:
    void *vtable;                                   // +0
    Tuple *next;                                    // +4
    int opcode;                                     // +8
    unsigned char kind;                             // +0xc
    unsigned char flags;                            // +0xd
    unsigned char field_e;                          // +0xe
    unsigned char condition;                        // +0xf
    TupleType type;                                 // +0x10
    int field_14;                                   // +0x14
    union { Tuple *prev; Tuple *ud_link; };          // +0x18
    union { tagBLOCK *block; unsigned operandFlags; }; // +0x1c
    unsigned short line;                            // +0x20
    unsigned short field_22;                        // +0x22
    union { int field_24; tagSYM *sym; };            // +0x24
    union { int field_28; tagSYM *reg; };            // +0x28
    union { int field_2c; tagSYM *indirectSym; };    // +0x2c
    Tuple *field_30;                                // +0x30
    Tuple *dst;                                     // +0x34

    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeFloatConst(TupleType, s_realt *);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static void SetManagedInfoFromTuple(Tuple *, Tuple *);
};

struct ComparisonFlags {
    unsigned : 14;
    unsigned condition : 4;
};

extern TupleType g_103ea4cc, g_103ea4bc, g_103e7364;
extern s_realt Flzero;
struct TLSSTATE {
    char field_0[0xdd28];
    int fromInlining;
};
extern __declspec(thread) TLSSTATE tls_8;
void warning(unsigned, int, ...);
Tuple *RdrTopStackDst(tagTUPSTACK *, int, TupleType);
void RdrTupStackPush(tagTUPSTACK **, Tuple *);
void RdrBinaryOp(tagTUPSTACK **, unsigned long, int);

unsigned char __fastcall RdrGetCondCode(tagTUPSTACK **pstk)
{
    tagTUPSTACK *s = *pstk;
    Tuple *t;
    Tuple *zero;
    Tuple *a;
    TupleType ty;

    if ((s->flags & 0x40) == 0) {
        t = s->top;
        if (((1 << t->kind) & 0xffe)
            && !(((1 << t->kind) & 6) && t->sym->kind == 3)
            && t->kind != 6 && t->prev != 0)
            t = t->prev;
        if ((t->flags & 1) && t->opcode == 0x510
            && (t->dst->kind != 1 || t->dst->reg == 0 || t->dst->sym->kind != 3 || t->dst->sym->def == 0)
            && tls_8.fromInlining == 0)
            warning(4, 0x2c2);
    }
    t = (*pstk)->top;
    if (t->flags & 1)
        t = t->dst;
    if (t != 0 && ((1 << t->kind) & 0xffe)) {
        int sameType = TupleType::EquivType(t->type, g_103e7364);
        if (sameType) {
            unsigned char condition = ((ComparisonFlags *)&t->operandFlags)->condition;
            return condition;
        }
    }

    a = RdrTopStackDst(*pstk, 0, g_103ea4cc);
    ty = a->type;
    if (ty.BaseType() == 5)
        zero = Tuple::MakeFloatConst(ty, &Flzero);
    else {
        zero = Tuple::MakeIntConst(g_103ea4bc, 0);
        Tuple::SetManagedInfoFromTuple(zero, a);
    }
    Tuple::InsertListAfter((*pstk)->top, a, 0);
    (*pstk)->top = a;
    RdrTupStackPush(pstk, zero);
    RdrBinaryOp(pstk, 0x53d, 0);
    ((ComparisonFlags *)&(*pstk)->top->dst->operandFlags)->condition = 1;
    return 1;
}
