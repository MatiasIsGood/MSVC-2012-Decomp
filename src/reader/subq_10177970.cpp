// @ 0x10177970 open 61% regalloc: 2012 call shapes (RdrTopStackDst/Extract, MakeIntrinsic) differ from the 2005 source; frame 8 bytes smaller
// RdrMemcpy from reader.obj: block assignment over 4095 bytes becomes a
// memcpy intrinsic (0xac) call. 2005 reference: MSVC-2005-Decomp/c2/reader.c,
// RdrMemcpy (0x10bd7bf0). Partial body: the opening of the 2012 sequence is
// reconstructed from the listing; the intrinsic build is from the 2005 source.

typedef unsigned long long BitWord;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(unsigned b) : bits(b) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    void *block;                    // 0x1c
    int line;                       // 0x20
    unsigned short field_22;
    void *field_24;                 // 0x24
    union { int field_28; void *reg; };  // 0x28
    int field_2c;
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    char field_38[9];
    unsigned char field_41;         // 0x41
};
struct tagTUPSTACK {
    tagTUPSTACK *next;              // 0x00
    Tuple *head;                    // 0x04
    Tuple *tail;                    // 0x08
};
struct tagNODE {
    char field_0[4];
    void *field_4;
    unsigned short field_c;
    char field_e[0x22];
    unsigned char field_30;
};
typedef void (__fastcall *TupleFn)(Tuple *, Tuple *);

extern "C" TupleType g_103ea4bc;
extern "C" TupleType g_103ea4cc;
extern "C" int g_10d40c38;
extern __declspec(thread) char tls_0[];

unsigned long __fastcall allshl(unsigned long value, unsigned char shift);
void __fastcall RdrUnextract(tagTUPSTACK *, unsigned char *, unsigned char *);
Tuple *__fastcall RdrTopStackDst(tagTUPSTACK *, TupleType, int);
Tuple *__fastcall RdrRegenTupVal(tagTUPSTACK *);
void __fastcall RdrTopStackMerge(tagTUPSTACK **, int, int, int);
void __fastcall RdrHoistTupStack(tagTUPSTACK *);
void __fastcall RdrExtract(tagTUPSTACK *, void *, TupleType, unsigned short, int, unsigned char);
Tuple *__fastcall GetListTail(Tuple *);
Tuple *__fastcall MscProcessIntrinsic(void *, Tuple *);
Tuple *__fastcall MakeIntConst(TupleType, __int64);
Tuple *__fastcall MakeTmpUnary(unsigned long, TupleType, Tuple *, TupleFn, Tuple *);
Tuple *__fastcall MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, unsigned short, TupleFn, Tuple *);
Tuple *__fastcall AppendSrc(Tuple *, Tuple *);
void __fastcall InsertListAfter(Tuple *, Tuple *);

void __fastcall RdrMemcpy(tagTUPSTACK **pstk, tagNODE *node)
{
    unsigned char al1, al2;
    Tuple *dstv;
    Tuple *srcv;
    Tuple *rd, *rs, *rn;
    Tuple *call;
    Tuple *top;
    tagTUPSTACK *s;

    RdrUnextract(*pstk, &al1, &al2);
    dstv = RdrTopStackDst(*pstk, g_103ea4cc, 0);
    s = *pstk;
    unsigned long mask1 = allshl(1, (unsigned char)(al1 - 1));
    rd = 0;
    s->tail = MakeTmpUnary(0x50d, g_103ea4bc, MakeIntConst(g_103ea4bc, (__int64)mask1),
                          InsertListAfter, s->tail);
    rd = s->tail->dst;
    // swap the top two stack entries
    {
        tagTUPSTACK *st1 = *pstk;
        tagTUPSTACK *st2 = st1->next;
        *pstk = st2;
        st1->next = st2->next;
        st2->next = st1;
    }
    top = RdrRegenTupVal(*pstk);
    srcv = RdrTopStackDst(*pstk, g_103ea4cc, 0);
    unsigned long mask2 = allshl(1, (unsigned char)(node->field_30 - 1));
    s->tail = MakeTmpUnary(0x50d, g_103ea4bc, MakeIntConst(g_103ea4bc, (__int64)mask2),
                          InsertListAfter, s->tail);
    rs = s->tail->dst;
    RdrTopStackMerge(pstk, 0, 0, 1);
    Tuple *sizeT = MakeIntConst(g_103ea4bc, *(int *)(tls_0 + 0x108c4));
    s->tail = MakeTmpUnary(0x50d, g_103ea4bc, sizeT, InsertListAfter, s->tail);
    rn = s->tail;
    Tuple *d = MakeTmpUnary(0x50d, dstv->type, MakeIntConst(g_103ea4bc, *(int *)(tls_0 + 0x108c4)),
                           InsertListAfter, s->tail);
    s->tail = d;
    call = MakeIntrinsic(0xac, g_103ea4bc, s->tail->dst, rd, rn->dst, d->dst,
                         0, InsertListAfter, s->tail);
    AppendSrc(call, rd);
    AppendSrc(call, rs);
    s->tail = MscProcessIntrinsic(*(void **)(tls_0 + 0xdcd0), call);
    RdrHoistTupStack(*pstk);
    InsertListAfter((*pstk)->tail, top);
    Tuple *l = top;
    while (l->next)
        l = l->next;
    (*pstk)->tail = l;
    RdrExtract(*pstk, node->field_4, g_103ea4bc, node->field_c, (int)node->field_4, node->field_30);
}
