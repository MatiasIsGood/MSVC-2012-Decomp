// @ 0x10166040 open 86%
// SmdByteSwitch from sizemd.obj: `idx = (byte)x; switch (idx)` where every case value fits
// in the byte type -- turn the widening convert feeding the switch selector into a plain
// assignment of the narrow type. Source shape from the 2005 decompilation (c2/sizemd.c).
#include "tuple.h"

struct casenode_st {
    casenode_st *next;                              // 0x0
    int field_4;
    __int64 low;                                    // 0x8: the case's range
    __int64 high;                                   // 0x10
};

struct tagSYM {
    int field_0, field_4;
    unsigned char kind;                             // 0x8
    char field_9[0xf];
    Tuple *def;                                     // 0x18
};

unsigned long MapOpcode(unsigned long);
Tuple *SzoRetypeLeaf(Tuple *, TupleType, int);

enum { TK_REG = 1, SYM_AUTO = 3 };

static __forceinline int IsSymbolOperand(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

void __fastcall SmdByteSwitch(casenode_st *cases, Tuple *t, int n)
{
    Tuple *d;
    Tuple *def;
    Tuple *sel;
    unsigned short ty;
    int bad = 0;

    if (t->opcode != 0x510)
        return;
    d = t->dst;
    if (!IsSymbolOperand(d) || d->sym->kind != SYM_AUTO)
        return;
    sel = t->src;
    if (sel->kind != TK_REG || sel->sym->kind != SYM_AUTO)
        return;
    def = sel->sym->def;
    if (!def || t->prev != def || def->opcode != 0x514)
        return;
    ty = (unsigned short)def->src->type.bits;
    if ((ty & 0xfff) != 1)
        return;
    while (n != 0 && !bad) {
        __int64 v;
        n--;
        for (v = cases->low; v <= cases->high && !bad; v++) {
            __int64 c = ((ty & 0x1f000) == 0x1000) ? (__int64)(signed char)v : (__int64)(v & 0xff);
            if (v != c)
                bad = 1;
        }
        cases = cases->next;
    }
    if (bad)
        return;
    def->opcode = MapOpcode(0x510);
    def->type = def->src->type;
    SzoRetypeLeaf(def->dst, def->src->type, 0);
    SzoRetypeLeaf(t->dst, def->src->type, 0);
    SzoRetypeLeaf(t->src, def->src->type, 0);
    t->type = def->src->type;
}
