// build: /Ob1
// Late SSA peephole: a shuffle of a small type becomes a scalar move when its
// sources can be folded.
#include "peephole.h"

Tuple *__fastcall PpSsaFindDef(Tuple *, Tuple **);
int __fastcall PpCanPropagateForward(Tuple *, Tuple *, Tuple *);
void __fastcall SsaRemoveAllUses(Tuple *);
void __fastcall SsaAddAllUses(Tuple *);
void __fastcall SzoRetypeLeaf(Tuple *, __int64, TupleType);
Tuple *__fastcall UseLeaf(Tuple *);
unsigned __fastcall LoMoveOpcode(TupleType);
Tuple *__fastcall PrependSrc(Tuple *, Tuple *);
unsigned __fastcall MapOpcode(unsigned);
void __fastcall Init(TupleType *, int, int, int);
extern const unsigned long RegAttrib[];
extern const __int64 Opcode_dope[];

// @ 0x101ae5c0 open 31% partial: only the entry checks, opcode switch and final rewrite reconstructed; the def-use loop and propagation arms are missing; profile block order
int __fastcall PpSsaShuffleToScalar(Tuple *t, Tuple **where)
{
    int size;
    Tuple *dst;
    Tuple *def;
    Tuple *leaf;
    TupleType elem(TYBASE_DEFAULT, 0);

    if (((t->type >> 12) & 0x1f) != 0xc || (t->type & 0xfff) > 0x10)
        return 0;
    Tuple *src1 = t->src;
    if (!src1)
        return 0;
    Tuple *src2 = src1->next;
    if (!src2)
        return 0;
    Tuple *src3 = src2->next;
    if (!src3)
        return 0;
    if (src3->kind != 7)
        return 0;
    tagSYM *reg = (tagSYM *)src3->reg;
    unsigned mask = (unsigned char)(int)reg;
    int off = src3->field_2c;
    (void)off;
    switch (t->opcode) {
    case 0x3d5:
    case 0x28c:
        size = 4;
        break;
    case 0x28d:
        mask &= 3;
        size = 4;
        break;
    default:
        return 0;
    }
    dst = t->dst;
    if (!dst)
        return 0;
    unsigned char kind = dst->kind;
    if (!((1u << kind) & 6))
        return 0;
    if (kind == 1) {
        tagSYM *r = (tagSYM *)dst->reg;
        if (r && r->kind == 1 && (RegAttrib[r->field_20 * 4] & 4))
            return 0;
    }
    if (!dst->prev)
        return 0;
    def = PpSsaFindDef(t, &leaf);
    if (!def)
        return 0;
    Tuple *dst2 = def->src;
    if (MscIsTupCopy(def, 0)) {
        if (dst2->kind == 6 || dst2->kind == 2) {
            def = 0;
            SsaRemoveAllUses(t);
            SsaAddAllUses(t);
        }
    }
    if (!def)
        return 0;
    leaf = UseLeaf(dst2);
    leaf->block = (void *)((unsigned)leaf->block & ~0x40);
    Init(&elem, ((t->type >> 12) & 0x1f), size, 0);
    SzoRetypeLeaf(leaf, (__int64)mask * size, elem);
    SsaRemoveAllUses(t);
    Tuple::RemoveSrc(t, src1);
    Tuple::RemoveSrc(t, src2);
    if (src3)
        Tuple::RemoveSrc(t, src3);
    PrependSrc(t, leaf);
    SsaAddAllUses(t);
    t->opcode = MapOpcode(LoMoveOpcode(elem));
    *where = t->next;
    return 1;
}
