// build: ltcg
// Relink a block to its new successor and repair the old fall-through.
#include "tuple.h"

struct tagLOOP;
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    char field_8[0x14];
    Tuple *marker;
    Tuple *last;
    char field_24[0x88];
    tagLOOP *loop;
};

// Keep both callee bodies visible at link time. Neither clobbers edx.
__declspec(noinline) Tuple *FgFindLastTuple(tagBLOCK *block)
{
    Tuple *t = block->marker->next;
    while (t->next->kind != KIND_BLOCK)
        t = t->next;
    return t;
}

tagBLOCK *FgBreakFallThrough(tagBLOCK *, tagBLOCK *, Tuple *, tagFUNC *);
struct tagLOOP {
    char field_0[8];
    tagLOOP *parent;
};

__declspec(noinline) int LgIsParentLoop(tagLOOP *loop, tagLOOP *parent)
{
    for (; loop; loop = loop->parent)
        if (loop == parent)
            return 1;
    return 0;
}

void LgInvertBreak(tagBLOCK *, tagLOOP *, tagFUNC *);

// @ 0x1004b190 layout
void FgMoveBlock(tagBLOCK *block, tagBLOCK *successor, tagFUNC *func)
{
    tagBLOCK *oldNext = block->next;
    if (oldNext != successor) {
        block->next = successor;
        Tuple *last = FgFindLastTuple(block);
        if (successor) {
            successor->prev = block;
            Tuple *marker = successor->marker;
            block->last = marker;
            last->next = marker;
            marker->prev = last;
        }

        if (FgBreakFallThrough(block, oldNext, last, func)) {
            tagLOOP *loop = block->loop;
            if (loop && !LgIsParentLoop(oldNext->loop, loop) && !last->dst && last->opcode != 0x54d)
                LgInvertBreak(block, loop, func);
        }
    } else if (successor) {
        successor->prev = block;
    }
}
