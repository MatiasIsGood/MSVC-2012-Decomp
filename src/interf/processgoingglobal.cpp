// Propagate the escape of an operand to its reaching definitions.
// Indirect intrinsic operands can select either or both sources.
#include "tuple.h"

struct tagBV {
    tagBV *nextFree;
    signed char pool;
};

struct tagSYM {
    unsigned field_0;
    tagSYMBOL *fe;
    unsigned char kind;
    unsigned char flags;
    char pad_a[2];
    tagSYM *base;
    char pad_10[8];
    Tuple *def;
};

struct tagINTR_INFO {
    unsigned __int64 flags;
    char pad_8[16];
};
extern const tagINTR_INFO Intrin_attrs[];

struct tagSBVNEXTPOS {
    void *node;
    unsigned __int64 bits;
};
struct GlobalDef {
    char pad_0[20];
    int global;
};
struct GlobalState {
    char pad_0[0x5c8];
    tagBV *freeList[47];
    char pad_684[0xec28 - 0x684];
    GlobalDef *defs;
};
extern __declspec(thread) GlobalState tls_0;

unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
tagBV *SymReachingDefs(tagSYM *, tagBV *);
void SbvFreeList(tagBV *);
int WpaSymIsUserRestrict(tagSYM *);
int WpaSymCanBeRestrict(tagSYM *);
unsigned SSGetIsWpaNoRestrict(tagSYMBOL *);
void ItfMarkParamDeref(tagSYM *);

// @ 0x100d0ba0 open 89% layout: intrinsic source recursion and the restrict checks have different placement
void ProcessOprGoingGlobal(Tuple *t, tagBV *bv)
{
    if (t->operandFlags & 0x80)
        return;
    if (!t->kind)
        return;
    if (t->kind > 2) {
        if (t->kind == 3) {
            if (t->opcode == 0x4fc)
                t->sym->base->flags |= 4;
            return;
        }
        if (t->kind != 5)
            return;
        t = t->src;
    }
    if (((1u << (t->kind & 31)) & 6) && t->sym->def) {
        Tuple *inner = t->sym->def;
        if (inner->kind == 0xe || inner->opcode == 0x53d)
            return;
        if (inner->kind == 0x12) {
            const tagINTR_INFO *attr = &Intrin_attrs[inner->intrinNum];
            if (attr->flags & 0x10000)
                ProcessOprGoingGlobal(inner->src, bv);
            if (attr->flags & 0x20000)
                ProcessOprGoingGlobal(inner->src->next, bv);
        } else {
            for (Tuple *src = inner->src; src; src = src->next)
                ProcessOprGoingGlobal(src, bv);
        }
        return;
    }

    tagSYM *sym = t->sym;
    if (!(sym->flags & 8))
        return;
    tagBV *defs = SymReachingDefs(sym, bv);
    tagSBVNEXTPOS cursor;
    for (unsigned long r = SbvNextEx(defs, &cursor); r != ~0UL; r = SbvNextEx(0, &cursor))
        tls_0.defs[r].global = 1;

    if (WpaSymIsUserRestrict(sym) ||
        (WpaSymCanBeRestrict(sym) && !SSGetIsWpaNoRestrict(sym->base->fe)))
        ItfMarkParamDeref(sym);
    if (defs) {
        SbvFreeList(defs);
        int pool = defs->pool;
        defs->nextFree = tls_0.freeList[pool];
        tls_0.freeList[pool] = defs;
    }
}
