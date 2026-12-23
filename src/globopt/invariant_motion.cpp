// Moving one instruction of a loop block to the loop's landing pad, when it computes the same value on every
// iteration (GoptInvariantCodeMotion).

class Tuple;
struct tagBV;
struct tagSYM;

enum tagMEMPOOL { Mempool_0 = 0 };

enum {
    OP_ASSIGN = 0x510,
    OP_52C = 0x52c,
    OP_52D = 0x52d,
    OP_INTRINSIC = 0x553,
};

struct tagHSHENTRY {
    char field_0[0xc];
    Tuple *operands;                                // 0x0c: the operands of the expression
};

struct tagSYM {
    char field_0[0x18];
    Tuple *definition;                              // 0x18
    tagHSHENTRY *value;                             // 0x1c: the expression this symbol stands for
    unsigned long number;                           // 0x20: its bit in the symbol vectors
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;
    char field_e[0x12];
    unsigned short line;                            // 0x20
    unsigned short field_22;
    union {                                         // 0x24
        tagSYM *sym;                                //   operands
        struct {                                    //   instructions
            unsigned char pendingFolds;
            unsigned char cseState;                 //     0x12: do not move; 3: copy rather than move
        };
    };
    int field_28;
    tagSYM *resultSym;                              // 0x2c: what an assignment computes
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    char field_38[0x10];
    unsigned short intrinNum;                       // 0x48

    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static unsigned char __fastcall QuerySideEffectHelper(Tuple *t, unsigned char flags);
    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static void __fastcall Unlink(Tuple *t);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
};

#pragma pack(push, 4)
struct tagSBVNODE {
    unsigned long firstBit;                         // 0x00
    unsigned __int64 bits;                          // 0x04
    tagSBVNODE *next;                               // 0x0c
};
#pragma pack(pop)
struct tagBV {
    tagSBVNODE *head;
};

struct tagBLOCK {
    tagBLOCK *next;                                 // 0x00
    char field_4[0x48];
    tagBV *altered;                                 // 0x4c
    tagBV *hoisted;                                 // 0x50: symbols given a value by hoisted instructions
};

struct tagLOOP {
    char field_0[0x14];
    tagBLOCK *first;                                // 0x14
    tagBLOCK *last;                                 // 0x18
};

struct tagINTR_INFO {
    unsigned __int64 flags;                         // 0x40: may be shared
    char field_8[0x10];
};
extern const tagINTR_INFO Intrin_attrs[];
extern const unsigned __int64 BIT_masks[];

extern __declspec(thread) int tls_1073c;
extern __declspec(thread) tagBV *tls_de08;          // values that are available
extern __declspec(thread) tagBV *tls_de18;
extern __declspec(thread) tagBV *tls_de1c;
extern __declspec(thread) tagBV *tls_de28;          // symbols invariant in the loop
extern __declspec(thread) tagBV *tls_de2c;
extern __declspec(thread) tagBV *tls_de30;          // symbols safe to compute where the block dominates the exits
extern __declspec(thread) tagBV *tls_de38;
extern __declspec(thread) Tuple *tls_de54;          // the insertion point in the landing pad

unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
int __fastcall GoptEquivClassIsLive(tagSYM *sym, tagBV *set1, tagBV *set2);
void __fastcall GoptGenSym(tagSYM *sym);
int __fastcall GoptInvariantCodeMotionOk(Tuple *t);
int __fastcall MscCanCSEIntrin(unsigned short op, Tuple *t);
int __fastcall MscWantToCSEIntrin(Tuple *t);
int __fastcall PogoMdIntrinIsCall(unsigned short op);
int __fastcall CgiIntrinProducesFlow(unsigned short op);

// Operand kinds 1 and 2 name a symbol.
static __forceinline int IsSymRef(Tuple *leaf)
{
    int isRef = (1 << leaf->kind) & 6;
    if (!isRef)
        return 0;
    return isRef;
}

static __forceinline tagSBVNODE *SbvFindNode(tagBV *bv, unsigned long bit)
{
    for (tagSBVNODE *n = bv->head; n; n = n->next)
        if (n->firstBit >= (bit & ~63UL)) {
            if (n->firstBit != (bit & ~63UL))
                return 0;
            return n;
        }
    return 0;
}

static __forceinline int SbvTest(tagBV *bv, unsigned long bit)
{
    tagSBVNODE *n = SbvFindNode(bv, bit);
    if (!n)
        return 0;
    return (n->bits & BIT_masks[bit & 63]) != 0;
}

// The definitions of the temporaries an address is made of go to the landing pad ahead of it.
static __forceinline void HoistDefinitions(Tuple *t)
{
    for (Tuple *s = t->src; s; s = s->next) {
        if (!IsSymRef(s))
            continue;
        Tuple *const volatile &definition = s->sym->definition;
        if (definition) {
            Tuple::Unlink(s->sym->definition);
            Tuple::InsertBefore(tls_de54, s->sym->definition);
        }
    }
}

// Returns null when t was moved (or copied) out of the loop, and t itself when it has to stay.
// @ 0x1015c7c0 open 90% layout: block order follows the profile (the assignment path and the invariance tests lie elsewhere); the original also has a 0x28 frame against 0x24, rotates the operand walks differently, and reads s->sym->definition twice in the hoisting loops; it calls MscCanCSEIntrin without the unused tuple argument
Tuple *__fastcall GoptInvariantCodeMotion(Tuple *t, tagLOOP *loop, unsigned char dominates)
{
    Tuple *dst = t->dst;
    tagSYM *sym;

    if (t->opcode != OP_ASSIGN) {
        if (!dst || !IsSymRef(dst))
            return t;
        sym = dst->sym;
        if (!sym->value)
            return t;
    } else {
        if (IsSymRef(dst) && dst->sym->definition)
            return t;
        sym = t->resultSym;
        if (!IsSymRef(dst) || GoptEquivClassIsLive(dst->sym, tls_de18, tls_de38))
            return t;
    }

    unsigned long number = sym->number;
    if (!SbvTest(tls_de08, number))
        return t;

    if (!(dominates && SbvTestBit(tls_de30, number))
        && !SbvTestBit(tls_de28, number)
        && !(tls_de2c && SbvTestBit(tls_de2c, number)))
        return t;

    if (Tuple::QuerySideEffectHelper(t, 1))
        return t;

    if (t->opcode == OP_INTRINSIC) {
        unsigned short op = t->intrinNum;
        if (((Intrin_attrs[op].flags & 0x40) || MscCanCSEIntrin(op, t))
            && MscWantToCSEIntrin(t)
            && tls_1073c == 1) {
            if (PogoMdIntrinIsCall(op) || CgiIntrinProducesFlow(op))
                return t;
        }
    }

    if (dst->next)
        return t;

    if (t->opcode == OP_52C || t->opcode == OP_52D) {
        Tuple *store = t->next;
        if (store->opcode == OP_ASSIGN) {
            if (!Tuple::CmpLeafs(t->dst, store->src)
                && !(Tuple::CmpLeafs(store->dst, t->src) && Tuple::CmpLeafs(store->dst, t->src->next)))
                return t;
        }
    }

    // Every operand has to be invariant as well.
    if (t->kind == 0x12 || t->kind == 0x10) {
        for (Tuple *s = sym->value->operands; s; s = s->next) {
            if (IsSymRef(s) && s->sym->value) {
                if (!GoptInvariantCodeMotionOk(s))
                    return t;
            }
        }
    } else {
        for (Tuple *s = t->src; s; s = s->next) {
            if (IsSymRef(s) && s->sym->value) {
                if (!GoptInvariantCodeMotionOk(s))
                    return t;
            } else if (s->kind == 6) {
                // A load through a pointer that may be skipped must not use a base defined inside the loop.
                if (s->src && !dominates && !SbvTestBit(tls_de28, number)) {
                    unsigned long base = s->src->sym->number;
                    tagBLOCK *end = loop->last->next;
                    for (tagBLOCK *b = loop->first; b != end; b = b->next) {
                        if (SbvTestBit(b->altered, base))
                            return t;
                    }
                }
            }
        }
    }

    if (t->cseState == 0x12)
        return t;
    if (t->cseState == 3)
        t = Tuple::Copy(t, Mempool_0);
    else
        Tuple::Unlink(t);

    if (t->kind == 0x12)
        HoistDefinitions(t);
    else if (t->kind == 0x10)
        HoistDefinitions(t);

    Tuple::InsertBefore(tls_de54, t);
    GoptGenSym(sym);
    SbvSetBit(loop->first->hoisted, number);
    SbvSetBit(tls_de28, number);
    SbvSetBit(tls_de1c, number);

    if (t->opcode == OP_ASSIGN) {
        if (IsSymRef(dst) && dst->sym->value) {
            unsigned long dstNumber = t->dst->sym->number;
            SbvSetBit(loop->first->hoisted, dstNumber);
            SbvSetBit(tls_de28, dstNumber);
            SbvSetBit(tls_de1c, dstNumber);
        }
    } else {
        t->line = 0;
    }
    return 0;
}
