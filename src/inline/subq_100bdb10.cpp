// The point-to-inline candidate test for one call tuple (inline.obj).
#include "tuple.h"

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    int attributes;          // 0x20
    char field_24[0x17];     // 0x24..0x3a
    unsigned returnType;     // 0x3b
    char field_3f[5];        // 0x3f..0x43
    unsigned long returnSize; // 0x44
    char field_48[0x1a];     // 0x48..0x61
    short formalCount;       // 0x62
    char field_64[0xaa - 0x64];
    tagSYMBOL *master;       // 0xaa
    unsigned flags;          // 0xae
};
#pragma pack(pop)

struct tagFUNC {
    void *field_0;
};

struct InlineTls {
    char pad_0[0xdccc];
    tagFUNC *func;           // 0xdccc
    char pad_1[0x1073c - 0xdcd0];
    int pogoFlag;            // 0x1073c
};
extern __declspec(thread) InlineTls tls_0;
extern __declspec(thread) int tls_index;

extern const TupleType g_103e7a7c;
extern int __fastcall UsesMBArg(Tuple *t);
TupleType __fastcall p2type(unsigned kind, unsigned long size, unsigned short a, unsigned short b);
extern int __fastcall MscHasStructParam(int attributes, TupleType type, unsigned long size);
extern int __fastcall InlBadSegmentCrossing(tagSYMBOL *a, tagSYMBOL *b);
extern int __fastcall PogoAlwaysInline(tagSYMBOL *sym);

// Kind mask kept in a local and returned by value: the original materialises
// `and eax, mask` instead of narrowing it to a `test`.
static __forceinline int KindIn(Tuple *t, int set)
{
    int mask = 1 << t->kind;
    mask &= set;
    if (!mask)
        return 0;
    return mask;
}

// Separate reads of the same link: the original compares it in memory and
// reloads it instead of keeping one load.
static __forceinline Tuple *LinkOf(Tuple *t)
{
    __assume(t != 0);
    return t->prev;
}

// @ 0x100bdb10 open 85% layout: profiled original moves the Pogo and rare paths to a cold section and keeps different register homes (ty in esi, call in ebx); whole body present
int __fastcall InlCallTupleIsPtInlCandidate(Tuple *call, tagFUNC *f, tagSYMBOL *e, int a4)
{
    int nformals;
    (void)f;

    if (call->dst != 0) {
        TupleType ty = p2type(e->returnType & 0x1f, e->returnSize, 0, 0);
        if (MscHasStructParam(e->attributes, ty, e->returnSize) != 0)
            ty = g_103e7a7c;
        if (!call->type.IsCompatibleWith(ty) &&
            (((1 << (call->type.bits >> 12)) & 0x1e) == 0 ||
             ((1 << (ty.bits >> 12)) & 0x1e) == 0)) {
            if ((call->type.bits & 0xf000) != 0x5000)
                return 0;
            if ((ty.bits & 0x1f000) != 0x5000)
                return 0;
        }
    }
    if (tls_0.pogoFlag != 0) {
        if (tls_0.pogoFlag == 1 && (e->flags & 0x400) != 0)
            e = e->master;
        if (PogoAlwaysInline(e) == 0) {
            if (a4 == 0 && tls_0.pogoFlag == 1)
                return 0;
            if ((e->flags & 0x80) != 0)
                return 0;
        }
    }
    if (UsesMBArg(call) == 0) {
        nformals = 0;
        for (Tuple *t = call->src->next; t != 0; t = t->next) {
            Tuple *d;
            if (KindIn(t, 6) != 0 && (d = ((Tuple *)t->field_24)->prev) != 0) {
                unsigned op = d->opcode;
                if (op == 0x50d || op == 0x524)
                    nformals++;
            }
        }
        int n = e->formalCount;
        if (MscHasStructParam(e->attributes, p2type(e->returnType & 0x1f, e->returnSize, 0, 0),
                              e->returnSize) != 0)
            n++;
        if (nformals == n)
            return InlBadSegmentCrossing(e, *(tagSYMBOL **)tls_0.func) == 0;
    }
    return 0;
}
