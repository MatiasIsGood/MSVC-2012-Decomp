#include "decls.h"

// @ 0x100dcea0 forced 0,1,6,7,8,9,10,2,3,4,5,11,12,14,13,15; shrinkwrap off
int __fastcall LurInvariantLeaf(tagLOOP *loop, Tuple *t, Tuple *skip, int n)
{
    (void)n;
    tagBLOCK *end = (tagBLOCK *)loop->latch->field_0;
    tagBLOCK *b = loop->header;
    while (b != end) {
        for (Tuple *x = b->field_1c->next; x != b->field_20; x = x->next) {
            if ((x->flags & 1) && x != skip && x->opcode != 0x529) {
                for (Tuple *y = x->dst; y; y = y->next) {
                    if (ItfPartialInterf(y, t))
                        return 0;
                }
            }
        }
        b = (tagBLOCK *)b->field_0;
    }
    return 1;
}
