// build: ltcg
// storecombine.obj: whether two binary ops compute the same SSA values over compatible memories.
#include "chain_table.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;                                // +8
    char field_9[3];
    int id;                                            // +0xc
    char field_10[0x10];
    unsigned number;                                   // +0x20
};

extern const long long Opcode_dope[];                  // ?Opcode_dope@@3QB_JB
extern const unsigned long RegAttrib[];                 // ?RegAttrib@@3QBKB

struct DefInfo { int uses; int field_4, field_8; };
extern __declspec(thread) DefInfo *tls_114cc;

Tuple *PpSsaFindDef(Tuple *, Tuple **);
int MscIsTupCopy(Tuple *, int);
int PpSsaIsMemLeaf(Tuple *, long *);
int PpSsaAreMemsCompatible(Tuple *, Tuple *, long);
Tuple *PpSsaDefInRange(Tuple *, Tuple *, Tuple *);

// The linked build sees that the mode argument is never read; a local definition
// lets LTCG drop it from the calls the way the original build did.
__declspec(noinline) int __fastcall MscIsTupCopy(Tuple *t, int mode)
{
    return t->kind == 1 && t->reg && t->reg->kind == 1;
}

static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
static __forceinline int IsKind(unsigned char kind, int wanted) { return kind == wanted; }
static __forceinline int IsPhysReg(Tuple *t) { return IsKind(t->kind, 1) && t->reg && t->reg->kind == 1; }
static __forceinline Tuple *SsaDef(Tuple *t)
{
    if (IsPhysReg(t) && RegAttrib[t->reg->number] & 4)
        return 0;
    if (!In(t->kind, 6) && !In(t->kind, 0x60))
        return 0;
    return t->ud_link;
}

// @ 0x10172560 open 85% regalloc: the frame is 0x28 instead of 0x18 (SsaDef temporaries spill), b lives in ebx where the original spills it to the stack, and the profile's cold blocks are not reproduced
int __fastcall PpSsaAreBinaryOpsMatched(Tuple *a, Tuple *b, Chaintbl &table)
{
    if (!(Opcode_dope[b->opcode] & 0x1000))
        return 0;
    if (!(Opcode_dope[a->opcode] & 0x1000))
        return 0;
    if (a->opcode != b->opcode)
        return 0;

    Tuple *p;
    Tuple *def1 = PpSsaFindDef(b->src, &p);
    if (!def1 || !MscIsTupCopy(def1, 0))
        return 0;
    if (tls_114cc[(unsigned)p->field_14 >> 2].uses != 1)
        return 0;
    Tuple *def2 = PpSsaFindDef(a->src, &p);
    if (!def2 || !MscIsTupCopy(def1, 0))
        return 0;
    if (tls_114cc[(unsigned)p->field_14 >> 2].uses != 1)
        return 0;

    Tuple *mem1 = b->src->next;
    Tuple *d = mem1->kind == 1 ? SsaDef(mem1) : 0;
    if (d) {
        if (!MscIsTupCopy(def2, 0))
            return 0;
        Tuple *s = def2->src;
        if (!SsaDef(s) || SsaDef(s) != d)
            return 0;
    } else {
        if (!PpSsaIsMemLeaf(mem1, 0))
            return 0;
        if (!PpSsaAreMemsCompatible(def2->src, mem1, table.minSize))
            return 0;
    }

    Tuple *mem2 = a->src->next;
    d = mem2->kind == 1 ? SsaDef(mem2) : 0;
    if (d) {
        if (!MscIsTupCopy(def1, 0))
            return 0;
        Tuple *s = def1->src;
        if (!SsaDef(s) || SsaDef(s) != d)
            return 0;
    } else {
        if (!PpSsaIsMemLeaf(mem2, 0))
            return 0;
        if (!PpSsaAreMemsCompatible(def1->src, mem2, table.minSize))
            return 0;
    }

    int result = 1;
    if (PpSsaDefInRange(def1, b->prev, def1->src) ||
        PpSsaDefInRange(def1, b->prev, mem1) ||
        PpSsaDefInRange(def2, a->prev, def2->src) ||
        PpSsaDefInRange(def2, a->prev, mem2))
        result = 0;
    return result;
}
