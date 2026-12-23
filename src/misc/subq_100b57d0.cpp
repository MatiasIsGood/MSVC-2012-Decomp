// @ 0x100b57d0 open 16%
// MscSWRestoreAtEndOfBlock from misc.obj: walks back from the block's last tuple and restores
// the software-pipelining state at the end of the block. The 2005 compiler has the same function
// by name. This draft only follows the entry of the 17.00 listing.
#include "flowblocks.h"

Tuple *FindPrevLabelOrInstrBB(Tuple *);

Tuple *__fastcall MscSWRestoreAtEndOfBlock(unsigned long flags, tagBLOCK *block)
{
    Tuple *p = FindPrevLabelOrInstrBB(block->last);
    if (p == 0)
        return 0;
    Tuple *q = p;
    int bit = 1;
    while (q->kind != 0xf) {
        if ((bit << q->kind) & 0xa0000)
            break;
        q = q->prev;
        if (q == 0)
            return 0;
    }
    return q;
}
