// Move an SDU tree before a tuple and retarget the block field of its members.
#include "tuple.h"

struct tagBLOCK;
void __fastcall LurSduMoveTreeBefore(Tuple *where, Tuple *t, tagBLOCK *block);

// @ 0x101aa3a0 forced 0,1,2,4,5,6,3
void __fastcall LurSduMoveTreeBefore(Tuple *where, Tuple *t, tagBLOCK *block)
{
    Tuple::Unlink(t);
    Tuple::InsertBefore(where, t);
    *(tagBLOCK **)((char *)t + 0x2c) = block;
    for (Tuple *p = t->src; p; p = p->next) {
        if ((1 << (unsigned)p->kind) & 6) {
            Tuple *sym = *(Tuple **)((char *)p + 0x24);
            Tuple *dep = *(Tuple **)((char *)sym + 0x18);
            if (dep)
                LurSduMoveTreeBefore(t, dep, block);
        }
    }
}
