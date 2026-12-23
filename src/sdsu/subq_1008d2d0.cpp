// sdsu.obj: delete the tree rooted at t (a leaf: delete the tree it points at).
#include "tuple.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0xf];
    Tuple *definition;      // 0x18
};

enum { TK_INDIR = 6 };

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

static __forceinline bool IsTree(Tuple *l)
{
    return ((1u << l->kind) & 6) != 0;
}

// @ 0x1008d2d0 open 89%
void __fastcall SduRemoveTree(Tuple *t)
{
    if ((1u << t->kind) & 0xffe) {
        if (IsTree(t)) {
            if (t->sym->definition)
                SduRemoveTree(t->sym->definition);
        } else if (t->kind == TK_INDIR) {
            Tuple *base = t->src;
            Tuple *index = t->dst;
            if (base && IsTree(base) && base->sym->definition
                && (!index || (IsTree(index) && index->sym->definition))) {
                if (index)
                    SduRemoveTree(index->sym->definition);
                SduRemoveTree(base->sym->definition);
            }
        }
    } else {
        for (Tuple *l = t->src; l; l = l->next)
            if (IsTree(l) && l->sym->definition)
                SduRemoveTree(l->sym->definition);
    }
    Tuple::Unlink(t);
    Tuple::Free(t);
    _ReadWriteBarrier();
}
