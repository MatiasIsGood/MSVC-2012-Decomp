// @ 0x100621d0 open 68% layout: profile-arranged blocks and loop rotation (original tests at the top, keeps t in esi with ebx for the overlap math); our leaf-match sequence checks base before overlap 68%
// Tuple::FindUseSym from tuple.obj: the first operand of t's list (from t->next on) that
// shares storage with a symbol; *out gets the matching leaf. Same shape as FindSrcSym
// (src/tuple/findsrcsym.cpp); no 2005 source for it.
#include "tuple.h"

struct tagSYM {
    char field_0[0xc];
    tagSYM *base;                              // 0x0c
    char field_10[0x14];
    int size;                                  // 0x24
    int offset;                                // 0x28
};

static __forceinline bool SameStorage(tagSYM *s, tagSYM *sym)
{
    return s == sym || (s->base == sym->base &&
        s->offset < sym->offset + sym->size && sym->offset < s->offset + s->size);
}

Tuple *Tuple::FindUseSym(Tuple *t, tagSYM *sym, Tuple **out)
{
    for (t = t->next; t != 0; t = t->next) {
        if (t->flags & 1) {
            for (Tuple *leaf = t->src; leaf != 0; leaf = leaf->next)
                if (((1 << leaf->kind) & 6) && SameStorage(leaf->sym, sym)) {
                    if (out)
                        *out = leaf;
                    return t;
                }
        } else if ((1 << t->kind) & 0xffe) {
            if (SameStorage(t->sym, sym)) {
                if (out)
                    *out = t;
                return t;
            }
        }
    }
    return 0;
}
