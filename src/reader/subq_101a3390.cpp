// @ 0x101a3390 open 63% regalloc: 2012 WVM and signed/unsigned shift paths differ from the 2005 source (extra RdrTopStackDst call, 0x537/0x531 with a mask); frame 0xc vs 0x18
// RdrBitAccess (reader.obj): a bit-field read - shift and mask the loaded word.
// 2005: MSVC-2005-Decomp/c2/reader.c:4081.

class Tuple;
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &o) : bits(o.bits) {}
};

struct tagTUPSTACK {
    tagTUPSTACK *next;                              // 0x00
    Tuple *head;                                    // 0x04
    Tuple *tail;                                    // 0x08
    unsigned short flags;                           // 0x0c
    char field_e[2];
    Tuple *freeList;                                // 0x10
};

class Tuple {
public:
    void *field_0;                                  // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;                                    // 0x18
    int field_1c;                                   // 0x1c
    union {
        int line;                                   // 0x20
        struct { unsigned short field_20; unsigned short field_22; };
    };
    void *field_24;                                 // 0x24
    union { int field_28; void *reg; };              // 0x28
    int field_2c;
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    static void Free(Tuple *);
};

typedef void (__fastcall *TupleFn)(Tuple *, Tuple *);

extern "C" TupleType g_103ea4bc;
extern "C" TupleType g_103ea4cc;
extern __declspec(thread) int tls_123f4;

void __fastcall InsertListAfter(Tuple *, Tuple *);
Tuple *__fastcall RdrTopStackDst(tagTUPSTACK *, TupleType, int);
Tuple *__fastcall MakeIntConst(TupleType, __int64);
Tuple *__fastcall MakeTmpUnary(unsigned long, TupleType, Tuple *, TupleFn, Tuple *);
Tuple *__fastcall MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, TupleFn, Tuple *);
unsigned long __fastcall aullshr(unsigned long, unsigned char);
Tuple *__fastcall RdrBitAccess(tagTUPSTACK *s, TupleType ty)
{
    int bits = (ty.bits & 0xfff) * 8;
    int bitPos, bitSize;
    Tuple *v;
    Tuple *sh;
    TupleType wty = ty;

    if (tls_123f4 != 0 && (ty.bits & 0xfff) < 4)
        bits = 0x20;
    bitPos = s->freeList->field_28;
    bitSize = s->freeList->next->field_28;
    s->flags &= ~4;
    if (tls_123f4 != 0 && (ty.bits & 0xfff) < 4) {
        RdrTopStackDst(s, g_103ea4cc, 0);
        wty.bits = (ty.bits & 0xf004) | 4;
        s->tail = MakeTmpUnary(0x514, wty, RdrTopStackDst(s, g_103ea4cc, 0), InsertListAfter, s->tail);
    }
    v = RdrTopStackDst(s, g_103ea4cc, 0);
    if ((wty.bits & 0xf000) == 0x1000) {          // signed: shift left, then arithmetic shift right
        Tuple *c = MakeIntConst(g_103ea4bc, (bits - bitSize) - bitPos);
        sh = MakeTmpBinary(0x530, wty, v, c, InsertListAfter, s->tail);
        s->tail = sh;
        v = sh->dst;
        c = MakeIntConst(g_103ea4bc, bits - bitPos);
        s->tail = MakeTmpBinary(0x537, wty, v, c, InsertListAfter, s->tail);
    } else {
        Tuple *c;
        if (bitSize != 0) {
            Tuple *sc = (Tuple *)s->freeList;
            sc->next = 0;
            sh = MakeTmpBinary(0x531, wty, v, sc, InsertListAfter, s->tail);
            s->tail = sh;
            v = sh->dst;
        }
        c = MakeIntConst(wty, (unsigned __int64)(-1) >> (64 - bitPos));
        s->tail = MakeTmpBinary(0x530, wty, v, c, InsertListAfter, s->tail);
    }
    if (!(s->freeList->next->field_1c & 0x40))
        Tuple::Free(s->freeList->next);
    if (!(s->freeList->field_1c & 0x40))
        Tuple::Free(s->freeList);
    s->freeList = 0;
    return v;
}
