// build: ltcg
#include "valuehash.h"

static __forceinline unsigned short LineOf(Tuple *t)
{
    __assume(t != 0);
    return t->line;
}
static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    tls_0.state.tupleLine = LineOf(t);
    if (LineOf(t))
        tls_0.state.line = LineOf(t) + func->firstLine;
}
// @ 0x101a0110 open 75% registers: with frame align pad; reg _t$1 edi; reg t171 esi; reg t176 esi and the order 0,2,4,3/1 every byte is the original's up to the int3 behind the last call of the cold piece, which the checker trims from a linked build (tools/lib/linked.py) and compare.py only puts back for a function in one piece
void HshMarkAsConvertedFromSDSU(Tuple *t)
{
    if (t->kind != 2)
        assert(g_100168a0, 0xe8);
    if (SbvTestAndSetBit(tls_0.state.converted, t->sym->id))
        SbvSetBit(tls_0.state.usedTwice, t->sym->id);
}
// @ 0x101a0020 forced 0,1,2,3,4,8,10,5,6,7,9
void HshFixDst(tagFUNC *func, Tuple *leaf, Tuple *t)
{
    Tuple *dst = t->dst;
    if (KindMask(dst, 6) && dst->sym->definition) {
        tagSYM *base = dst->sym->base;
        Tuple *use;
        Tuple *instr = Tuple::FindUse(t, &use);
        Tuple::ReplaceDst(t, dst, leaf);
        TupleType type = use->type;
        leaf = Tuple::ReplaceSrc(instr, use, leaf);
        if (type.bits != g_103e79d4.bits)
            Tuple::ChangeLeafType(leaf, type);
        SymFree(base);
        HshMarkAsConvertedFromSDSU(leaf);
    } else {
        SetLine(func, t);
        Tuple::MakeUnary(0x510, t->type, dst, leaf, Tuple::InsertAfter, t);
        Tuple::ReplaceDst(t, dst, leaf);
    }
    if (t->flags & 0x80)
        leaf->sym->field_a |= 0x40;
}
