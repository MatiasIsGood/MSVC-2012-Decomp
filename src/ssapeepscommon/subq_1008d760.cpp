// SSA peephole on a lea.
#include "peepdecls.h"

extern const unsigned long RegAttrib[];

// @ 0x1008d760 open 8% partial: entry checks (dst/src operand kinds, reg attributes, def-use count-1 walk) reconstructed; the main opcode dispatch and the rewrite tails are not
int __fastcall PpSsaLea(Tuple *t, Tuple **out)
{
    Tuple *dst = t->dst;
    if (!((1u << dst->kind) & 6) && !((1u << dst->kind) & 0x60))
        return 0;
    if (dst->kind == 1) {
        if (!dst->reg || dst->reg->kind != 1 || (RegAttrib[dst->reg->number] & 4))
            return 0;
    }
    if (!dst->prev)
        return 0;
    Tuple *src = t->src;
    if (!((1u << src->kind) & 0x60))
        return 0;

    Tuple *srcSrc = src->src;
    Tuple *srcDst = src->dst;
    if (!srcSrc || srcSrc->kind != 1 || !srcSrc->reg || srcSrc->reg->kind != 1 || srcSrc->reg->number == 5)
        return 0;

    SsaDefUses *du = &tls_state.defUses[dst->field_14 >> 2];
    if (du->count != 1)
        return 0;
    Tuple *use = (Tuple *)du->list[0].use;
    if ((use->type & 0xfff) > (t->type & 0xfff))
        return 0;
    Tuple *useDst = use->dst;
    if (!useDst || useDst->kind != 1 || !useDst->reg || useDst->reg->kind != 1)
        return 0;

    long offset = src->field_38;
    if (srcDst)
        return 0;
    switch (use->opcode) {
    case 3:
    case 0xf7:
    case 0x75:
    case 0x29e:
        return 0;
    }
    return 0;
}
