// PGO inlining analysis (continued).
#include "fleet/pogoinline_s056.h"
#include "accessors.h"

CHECKED_READ(next0)

// The successor list hanging off a block: the block pointer is at +8.
struct tagSuccEdge {
    char pad0[4];
    tagSuccEdge *next;                              // +4
    tagBLOCK *block;                                // +8
};

// @ 0x10211050 open 86% regalloc: /O1 spills bv to a stack frame and keeps the block in ebx, the original uses edi and no frame
void __fastcall PogoInlinePruneArcsFromShape(tagBLOCK *b, tagBV *bv)
{
    tagBV *v = bv;
    for (tagSuccEdge *e = (tagSuccEdge *)b->succ; e; e = e->next) {
        tagBLOCK *blk = e->block;
        if (blk->get_flags() & 1) {
            void *p1 = *(void **)((char *)blk + 0x24);
            void *p2 = *(void **)((char *)p1 + 8);
            int bit = *(int *)((char *)p2 + 8)
                    + (int)*(unsigned char *)((char *)p2 + 0x14) * 2;
            bit += (Read_next0(blk) == b);
            SbvClrBit(v, bit);
        }
    }
    b->set_flags(b->get_flags() | 1);
    PogoInlineMarkPtInlSuccs(b);
}
