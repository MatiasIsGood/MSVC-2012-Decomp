// @ 0x10176200 open 92% layout: the original is profile-built, so its ICONST arm sits cold after the epilogue (the plain build keeps it inline, which also changes the CSE of `mask << bitSize`); registers differ too (orig n=edi, pstk=ebx, ty=esi; ours n=esi, ty=ebx, pstk=edi) and the frame is 4 bytes smaller.
// RdrBitAssign: assignment to a bit-field: read the word, mask in the new bits, write it back.

class Tuple;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(unsigned b) : bits(b) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

struct tagNODE {
    int field_0;                // 0x00
    TupleType ty;               // 0x04
    int field_8;                // 0x08
    unsigned short ty2;         // 0x0c
    char field_e[0x22];         // 0x0e
    unsigned char f28;          // 0x30
};

struct tagTUPSTACK {
    tagTUPSTACK *next;          // 0x00
    Tuple *head;                // 0x04
    Tuple *tail;                // 0x08
    unsigned short flags;       // 0x0c
    unsigned short field_e;     // 0x0e
    Tuple *freeList;            // 0x10
    tagTUPSTACK *prelist;       // 0x14
    tagTUPSTACK *postlist;      // 0x18
};

enum tagMEMPOOL { DefaultPool = 0 };
enum { TK_ICONST = 7 };
typedef void (__fastcall *Insert)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;               // 0x00
    Tuple *next;                // 0x04
    int opcode;                 // 0x08
    unsigned char kind;         // 0x0c
    unsigned char flags;        // 0x0d
    unsigned char field_e;      // 0x0e
    unsigned char condition;    // 0x0f
    TupleType type;             // 0x10
    int field_14;               // 0x14
    Tuple *prev;                // 0x18
    unsigned operandFlags;      // 0x1c
    unsigned short line;        // 0x20
    unsigned short field_22;    // 0x22
    int field_24;               // 0x24
    union { __int64 ival; int field_28; };   // 0x28
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static void Free(Tuple *);
    static __int64 FixIval(__int64, TupleType);
};

extern TupleType g_103ea4bc;

Tuple *RdrExtract(tagTUPSTACK *, TupleType, unsigned long, unsigned short, unsigned char);
void RdrTopStackMerge(tagTUPSTACK **, Tuple **, Tuple **, int);
Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);
Tuple *RdrRegenTupVal(tagTUPSTACK *);
void RdrTopStackHoistCalls(Tuple *, tagTUPSTACK *);
void RdrTupStackPush(tagTUPSTACK **, Tuple *);
void RdrAssign(tagTUPSTACK **, tagNODE *);

// Swap the top two entries of the tuple stack.
static void RdrSwapTop2Inl(tagTUPSTACK **pstk)
{
    tagTUPSTACK *t = *pstk;
    *pstk = t->next;
    t->next = (*pstk)->next;
    (*pstk)->next = t;
}

void __fastcall RdrBitAssign(tagTUPSTACK **pstk, tagNODE *n)
{
    unsigned long ty = n->ty.bits;
    unsigned baseType = (ty >> 12) & 0x1f;
    Tuple *lv, *val, *a, *b, *tail, *t2;
    int bitPos, bitSize;
    int constZero = 0;
    int skipMask;
    __int64 mask;

    if (baseType == 2 && ((*pstk)->flags & 0x100))
        skipMask = 1;
    else
        skipMask = 0;

    RdrSwapTop2Inl(pstk);
    RdrTopStackHoistCalls((*pstk)->tail, *pstk);
    RdrSwapTop2Inl(pstk);

    lv = (*pstk)->freeList;
    (*pstk)->freeList = 0;
    bitPos = lv->field_28;
    bitSize = lv->next->field_28;
    val = RdrRegenTupVal(*pstk);
    (*pstk)->flags &= ~4;
    (*pstk)->flags &= ~0x100;
    RdrExtract(*pstk, TupleType(ty), (unsigned short)ty & 0xfff, n->ty2, n->f28);

    RdrTopStackMerge(pstk, &a, &b, 0);
    RdrAddCvts(&a, TupleType(ty), &(*pstk)->tail);
    mask = 0xffffffffffffffffULL >> (0x40 - bitPos);

    tail = (*pstk)->tail;
    if (a->kind == TK_ICONST) {
        a->ival = Tuple::FixIval((a->ival & mask) << bitSize, TupleType(ty));
        if (a->ival == 0)
            constZero = 1;
    } else if (!skipMask) {
        tail = Tuple::MakeTmpBinary(0x531, TupleType(ty), a, Tuple::MakeIntConst(TupleType(ty), mask),
                                    Tuple::InsertListAfter, tail);
        a = tail->dst;
        if (bitSize != 0)
            a = Tuple::MakeTmpBinary(0x530, TupleType(ty), a, Tuple::MakeIntConst(g_103ea4bc, bitSize),
                                     Tuple::InsertListAfter, tail)->dst;
    }
    if (a->kind == TK_ICONST && a->ival == (mask << bitSize)) {
        tail = Tuple::MakeTmpBinary(0x532, TupleType(ty), b, a, Tuple::InsertListAfter, tail);
    } else {
        t2 = Tuple::MakeTmpBinary(0x531, TupleType(ty), b, Tuple::MakeIntConst(TupleType(ty), ~(mask << bitSize)),
                                  Tuple::InsertListAfter, tail);
        b = t2->dst;
        if (!constZero)
            tail = Tuple::MakeTmpBinary(0x532, TupleType(ty), b, a, Tuple::InsertListAfter, t2);
        else
            tail = t2;
    }
    (*pstk)->tail = tail;

    RdrTupStackPush(pstk, val);
    RdrSwapTop2Inl(pstk);
    RdrAssign(pstk, n);

    if (a->kind == TK_ICONST) {
        if (a->operandFlags & 0x40)
            a = Tuple::Copy(a, DefaultPool);
        if (baseType == 1)
            a->ival <<= (0x40 - bitSize - bitPos);
        a->ival >>= (0x40 - bitPos);
        Tuple::InsertListAfter((*pstk)->tail, a, 0);
        (*pstk)->tail = a;
        Tuple::Free(lv->next);
        Tuple::Free(lv);
        (*pstk)->flags &= ~4;
        (*pstk)->freeList = 0;
        return;
    }
    (*pstk)->flags |= 4;
    (*pstk)->freeList = lv;
}
