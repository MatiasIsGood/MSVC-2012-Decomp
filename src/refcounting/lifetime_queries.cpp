// build: ltcg
#include "ref_analysis.h"

class RefCountingOpt {
    bool IsTrackableLifetime(Tuple *);
    bool IsTrackableLifetimeInSsa(Tuple *);
    Tuple *DefinedBySingleLifetime(Tuple *, RefLifetimeInfo *);
};

// Keep the SSA wrapper visible to the link: neither query reads this.
__declspec(noinline) bool RefCountingOpt::IsTrackableLifetimeInSsa(Tuple *t)
{
    return t->ud_link && IsTrackableLifetime(t);
}

// @ 0x1019d850 forced 0,1,2,4,5,6,10,11,12,13,15,17,3,16,7,8,9,14; reg sym edx; speed off
__declspec(noinline) bool RefCountingOpt::IsTrackableLifetime(Tuple *t)
{
    if (Tuple::QuerySideEffectHelper(t, 1) || t->kind == 6)
        return false;
    tagSYM *sym = t->sym;
    if ((sym->root->flags & 2) && (sym->root->flags_a & 0x80))
        return false;
    if (((1u << t->kind) & 6) && sym->definition)
        return false;
    unsigned char kind = sym->kind;
    if (kind != 4 && kind != 5 && kind != 3 && kind != 6)
        return false;
    if (sym->flags_31 & 2)
        return false;
    return ((1u << t->kind) & 0xe) && kind != 2 && sym->lifetime;
}

// @ 0x1017c3a0 forced 0,11,12,14,15,1,2,3,5,6,8,9,10,4,7,13; copyprop L3#8 off; speed off
Tuple *RefCountingOpt::DefinedBySingleLifetime(Tuple *leaf, RefLifetimeInfo *info)
{
    for (;;) {
        if (!Tuple::CmpLeafs(info->operand, leaf))
            return leaf;
        Tuple *def = leaf->ud_link->prev;
        if (def->opcode != 0x510)
            return 0;
        Tuple *src = def->src;
        if (lifetimeOf(src) != lifetimeOf(leaf) || !IsTrackableLifetimeInSsa(src))
            return 0;
        leaf = src;
    }
}
