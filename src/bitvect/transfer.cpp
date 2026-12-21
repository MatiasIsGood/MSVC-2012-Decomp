// Propagate membership from one bit to another in the same sparse set.
// The destination may precede the source. Keep its insertion point while
// looking for the source, then finish the destination search only on a hit.
#include "storage.h"

tagSBV *SbvAlloc(tagBV *);

// @ 0x10187140 open 89% regalloc: the two list cursors compete for esi and edx
unsigned char SbvTransferSetBit(tagBV *bv, unsigned long from, unsigned long to)
{
    tagSBV **link = &bv->head;
    tagSBV *dst = *link;
    unsigned long fromBase = from & ~63UL;
    unsigned long toBase = to & ~63UL;
    for (tagSBV *src = dst; ; src = src->next) {
        if (!src)
            return 0;
        if (src->firstBit <= toBase)
            dst = src;
        if (src->firstBit >= fromBase) {
            if (src->firstBit != fromBase || !(BIT_masks[from & 63] & src->bits))
                return 0;
            while (dst) {
                if (dst->firstBit >= toBase) {
                    if (dst->firstBit != toBase)
                        break;
                    dst->bits |= BIT_masks[to & 63];
                    return 1;
                }
                link = &dst->next;
                dst = *link;
            }
            tagSBV *node = SbvAlloc(bv);
            node->firstBit = toBase;
            node->next = *link;
            *link = node;
            node->bits = BIT_masks[to & 63];
            return 1;
        }
        if (src->firstBit <= toBase)
            link = &src->next;
    }
}
