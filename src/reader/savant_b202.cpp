// build: /GS
// reader.obj: reading a bit-field assignment from the front-end tree.
// Types are declared as this function sees them.
#include <malloc.h>

struct tagTUPSTACK;
struct tagNODE;
struct tagSYM;
struct tagFUNC;
struct tagEXCEPTINFO;

enum tagMEMPOOL { MEMPOOL_0 = 0 };

class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type, 0..11: the size
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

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
    union { void *block; unsigned operandFlags; };   // +0x1c
    unsigned short line;                            // +0x20
    unsigned short field_22;                        // +0x22
    union { int field_24; tagSYM *sym; unsigned char byte_24; };  // +0x24
    int field_28;                                   // +0x28
    int field_2c;                                   // +0x2c
    Tuple *src;                                     // +0x30
    Tuple *dst;                                     // +0x34
    int field_38;                                   // +0x38
    tagEXCEPTINFO *field_3c;                        // +0x3c

    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static Tuple *__fastcall MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                           void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *t,
                                          void (__fastcall *insert)(Tuple *, Tuple *), Tuple *extra);
    static void __fastcall InsertListAfter(Tuple *where, Tuple *list);
    static void __fastcall InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static Tuple *__fastcall MakeExcept(unsigned long code, TupleType type);
    static void __fastcall Free(Tuple *t);
    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static __int64 __fastcall FixIval(__int64 value, TupleType type);
    static Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *__fastcall ReplaceDst(Tuple *t, Tuple *a, Tuple *b);
};

struct tagSYM {
    char field_0[0x18];
    Tuple *field_18;                                // +0x18
    char field_1c[0x28];
    int field_44;                                   // +0x44
};

struct tagTUPSTACK {
    tagTUPSTACK *next;                              // +0
    void *held;                                     // +4
    Tuple *top;                                     // +8
    unsigned short field_c;                         // +0xc
    unsigned short field_e;
    Tuple *field_10;                                // +0x10
    tagTUPSTACK *prelist;                           // +0x14
    tagTUPSTACK *postlist;                          // +0x18
};

struct tagNODE {
    char field_0[4];
    TupleType type;                                 // +4
    char field_8[4];
    unsigned short field_c;                         // +0xc
    unsigned short field_e;
    char field_10[0xc];
    unsigned char flags;                            // +0x1c
    char field_1d[0x13];
    unsigned char field_30;                         // +0x30
};

extern TupleType g_103ea4bc;

void __fastcall RdrAssign(tagTUPSTACK **stack, tagNODE *node);
void __fastcall RdrTopStackHoistCalls(Tuple *t, tagTUPSTACK *stack);
Tuple *__fastcall RdrRegenTupVal(tagTUPSTACK *stack);
Tuple *__fastcall RdrExtract(tagTUPSTACK *stack, TupleType type, unsigned long offset,
                            unsigned short bit, unsigned char count);
void __fastcall RdrTopStackMerge(tagTUPSTACK **stack, Tuple **out, Tuple **outPrev, int flag);
Tuple *__fastcall RdrAddCvts(Tuple **a, TupleType type, Tuple **b);
void __fastcall RdrTupStackPush(tagTUPSTACK **stack, Tuple *t);

// Exchanges the first two frames of the chain (what several reader functions do before
// working on the next frame).
static __forceinline void SwapTop(tagTUPSTACK **stack)
{
    tagTUPSTACK *s = *stack;
    *stack = s->next;
    s->next = (*stack)->next;
    (*stack)->next = s;
}


// ---- addr.obj: the address modes of a function's tuples ----

struct tagLISTHOLDER {
    char field_0[0x1c];
    Tuple *first;                                   // +0x1c
    Tuple *field_20;                                // +0x20
};

struct tagBODY {
    tagLISTHOLDER *field_0;                         // +0
    tagLISTHOLDER *field_4;                         // +4
};

struct tagFUNC {
    char field_0[8];
    tagBODY *body;                                  // +8
    char field_c[0x3c];
    int field_48;                                   // +0x48
};

struct tagINFO {
    char field_0[0x398];
    unsigned field_398;                             // +0x398
};

struct tagTHREAD {
    char field_0[0x850];
    tagINFO *info;                                  // +0x850
    char field_854[0xb950 - 0x854];
    int field_b950;                                 // +0xb950
    char field_b954[0xdcb0 - 0xb954];
    int field_dcb0;                                 // +0xdcb0
    int field_dcb4;
    int field_dcb8;
    int field_dcbc;                                 // +0xdcbc
    char field_dcc0[0xdce4 - 0xdcc0];
    void *field_dce4;                               // +0xdce4
    void *field_dce8;                               // +0xdce8
    void *field_dcec;                               // +0xdcec
    char field_dcf0[0xec38 - 0xdcf0];
    int field_ec38;                                 // +0xec38
    char field_ec3c[0x115ac - 0xec3c];
    int field_115ac;                                // +0x115ac
    int field_115b0;                                // +0x115b0
    char field_115b4[0x1297c - 0x115b4];
    int field_1297c;                                // +0x1297c
    int field_12980;
    int field_12984;                                // +0x12984
};

extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long);
extern TupleType g_103fa5ac;

void __fastcall BuildAddr(Tuple *a, Tuple *b, Tuple *c, __int64 d,
                          Tuple *(__fastcall *replace)(Tuple *, Tuple *, Tuple *));
void __fastcall MscVolatileCleanup(tagFUNC *func);

// The mask of the tuple kinds that can be a register operand, as a value:
// the original keeps it in a local and tests the result.
static __forceinline int RegKindMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// The mask of the base types an address can have, in the same shape.
static __forceinline int BaseKindMask(TupleType type)
{
    int mask = (1 << type.BaseType()) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}

// Gives the address mode of one tuple if it is a 0x4fe indirection with a
// register source.
static __forceinline void MscAddrMode(Tuple *owner, Tuple *t,
                                     Tuple *(__fastcall *replace)(Tuple *, Tuple *, Tuple *))
{
    if (t->opcode == 0x4fe && !t->field_2c) {
        Tuple *s = t->src;
        if (s && RegKindMask(s)) {
            tagSYM *sym = s->sym;
            if (sym->field_18)
                BuildAddr(owner, sym->field_18, t, (__int64)t->field_38, replace);
        }
    }
}


// ---- sehgenw.obj: turning the front end's try/catch/finally nodes into EH tuples ----

struct tagEXCEPTINFO {
    int field_0;                                    // +0
    int field_4;                                    // +4
    char field_8[0xc];
    int field_14;                                   // +0x14
    unsigned char field_18;                         // +0x18
};

struct tagEHNODE {
    Tuple *tuple;                                   // +0
    Tuple *field_4;                                 // +4
    tagEHNODE *field_8;                             // +8
    int field_c;                                    // +0xc
};

extern TupleType g_103fa150;
char *getmem(unsigned size, unsigned count);
void __fastcall WvmEHTransformCatch(Tuple *a, Tuple *b, Tuple *c, int d);

// @ 0x100c4c60 open 93% layout: the profiled catch/finally block sits in the cold area, and tls, func and t are in each other's registers
void __fastcall ComEHTryCatchFinallyTransform(tagFUNC *func)
{
    tagTHREAD *tls = (tagTHREAD *)((unsigned *)__readfsdword(0x2c))[tls_index];
    tls->field_1297c = 0;
    Tuple *t = func->body->field_0->first;
    for (; t; t = t->next)
        t->byte_24 = 0;

    tagEHNODE *freeList = 0;
    int count = 0;
    tagEHNODE *last = 0;
    for (t = func->body->field_0->first; t; t = t->next) {
        if (t->byte_24)
            continue;
        switch (t->opcode) {
        case 0x57d: {
            tagEHNODE *r = freeList;
            if (r)
                freeList = r->field_8;
            else
                r = (tagEHNODE *)_alloca(sizeof(tagEHNODE));
            r->field_4 = 0;
            r->field_8 = last;
            r->tuple = t;
            last = r;
            t->field_3c->field_14 = ++count;
            break;
        }
        case 0x57e:
            if (last->field_4)
                WvmEHTransformCatch(last->field_4, t, t, count);
            last->field_4 = t;
            break;
        case 0x57f: {
            if (last->field_4)
                WvmEHTransformCatch(last->field_4, t, t, count);
            tagEHNODE *r = last;
            last = r->field_8;
            r->field_8 = freeList;
            freeList = r;
            count--;
            break;
        }
        case 0x586:
        case 0x58b: {
            if (!last->field_4)
                break;
            WvmEHTransformCatch(last->field_4, t, t, count);
            tls->field_dcbc = t->line;
            if (t->line)
                tls->field_dcb0 = t->line + func->field_48;
            Tuple *a = Tuple::MakeExcept(0x57f, g_103fa150);
            a->field_3c = (tagEXCEPTINFO *)getmem(0, 0x1c);
            Tuple::InsertBefore(t, a);
            tls->field_dcbc = last->tuple->line;
            if (last->tuple->line)
                tls->field_dcb0 = last->tuple->line + func->field_48;
            Tuple *b = Tuple::MakeExcept(0x57d, g_103fa150);
            b->field_3c = (tagEXCEPTINFO *)getmem(0, 0x1c);
            b->field_3c->field_14 = last->tuple->field_3c->field_14;
            Tuple::InsertAfter(last->tuple, b);
            last->field_4 = 0;
            break;
        }
        }
    }
    tls->field_12984 = 0;
    if (tls->field_1297c) {
        tls->field_dce4 = getmem(0, tls->field_1297c * 4);
        tls->field_dce8 = getmem(0, tls->field_1297c * 4);
        tls->field_dcec = getmem(0, tls->field_1297c * 4);
    } else {
        tls->field_dcec = 0;
        tls->field_dce8 = 0;
        tls->field_dce4 = 0;
    }
}


