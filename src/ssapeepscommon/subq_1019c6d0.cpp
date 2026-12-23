// SSA peephole: fold a shift-left whose count source is a register move into a plain move.
#include "peepdecls.h"

// @ 0x1019c6d0 open 44% partial: only the entry checks, the def-use interference walk and the final MapOpcode(3)/ReplaceSrc rewrite are reproduced; the FindMemRef case handling and the register subrange rewrite are missing, and the original is profile-split
int __fastcall PpSsaFoldShl(Tuple *t, Tuple **out)
{
    Tuple *dst = t->dst;
    if (dst->kind != 1 || !dst->reg || dst->reg->kind != 1)
        return 0;
    Tuple *src = t->src;
    if (src->kind != 1 || !src->reg || src->reg->kind != 1)
        return 0;
    if (((RegExtra *)dst->reg)->field_c != ((RegExtra *)src->reg)->field_c)
        return 0;
    Tuple *d = src->next;
    if (!d || d->kind != 7)
        return 0;
    int low = d->field_28;
    int high = d->field_2c;
    if (low != 4 && ((unsigned)low > 3 || high != 0))
        return 0;

    ThreadState *state = &tls_state;
    Tuple *found = FindDstRegInterf(t, (tagSYM *)((char *)state->symTable + 0x89e4));
    unsigned idx = ((RegExtra *)(Tuple *)found->reg)->number >> 2;
    if (state->defUses[idx].count != 0)
        return 0;

    unsigned dstIdx = ((RegExtra *)(Tuple *)dst->reg)->number >> 2;
    SsaDefUses *defUses = &state->defUses[dstIdx];
    for (unsigned i = 0; i < defUses->count; i++) {
        Tuple *sym = (Tuple *)defUses->list[i].sym;
        Tuple *use = defUses->list[i].use;
        if ((sym->type & 0xfff) > (t->type & 0xfff))
            return 0;
        if (!(*(unsigned char *)((char *)sym + 0x1c) & 0x80))
            return 0;
        Tuple *mem = 0;
        Tuple *ref = FindMemRef(use, t->src, &mem);
        if (!ref)
            return 0;
        if (ref->dst != 0 && (*(unsigned char *)((char *)ref + 0x1c) & 0xf) > 0)
            return 0;
        if (low == 4) {
            if (!ref->dst)
                return 0;
            Tuple *a = ref->src;
            if (!a || !ref->dst)
                return 0;
            if (a->prev == ref->dst->prev)
                return 0;
        } else {
            if (!ref->dst)
                return 0;
            if (ref->dst->next)
                return 0;
        }
    }

    if (low == 4) {
        Tuple *a = dst->dst;
        if (a && a->prev == dst) {
            if (t->opcode == 0x4fe) {
                dst->src = 0;
                dst->dst = src;
                t->opcode = MapOpcode(0x501);
            } else if (t->opcode == 0x4ff && a->prev == dst) {
                dst->src = dst->dst;
                dst->dst = src;
            }
        }
    }

    t->opcode = MapOpcode(3);
    SsaRemoveAllUses(t);
    ReplaceSrc(t, t->src->next, t->src);
    SsaAddAllUses(t);
    *out = t;
    return 1;
}
