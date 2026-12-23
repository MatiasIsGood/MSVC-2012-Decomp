// @ 0x1008d2d0 open 90%
// sdsu.obj: SduRemoveTree - delete the tree rooted at t (a leaf: delete the tree it points at).
// The 2005 compiler has the same function (sdsu.c), used as the guide. Kind masks measured here:
// a leaf is a kind below 12 (0xffe), a tree edge is a symref kind (6) with a definition.
#include "tuple.h"
#include "sym.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

void __fastcall SduRemoveTree(Tuple *t)
{
    if (((1 << t->kind) & 0xffe) == 0) {         // not a leaf
        for (Tuple *l = t->src; l; l = l->next)
            if (((1 << l->kind) & 6) && l->sym->sdsu.definition)
                SduRemoveTree(l->sym->sdsu.definition);
    } else if (((1 << t->kind) & 6) && t->sym->sdsu.definition) {   // IS_TREE
        SduRemoveTree(t->sym->sdsu.definition);
    } else if (t->kind == 6) {                   // TK_INDIR
        Tuple *b = t->src;                      // u.mem.base
        Tuple *i = t->dst;                      // u.mem.index
        if (b == 0 || (((1 << b->kind) & 6) && b->sym->sdsu.definition))
            if (i == 0 || (((1 << i->kind) & 6) && i->sym->sdsu.definition))
                SduRemoveTree(b->sym->sdsu.definition);
    }
    Tuple::Unlink(t);
    Tuple::Free(t);
    _ReadWriteBarrier();
}
