// LocBlk handling (optdbg.obj).
#include "fleet/optdbg_s038.h"
#include <vector>

namespace OptDbg {

typedef std::vector<tagSYM *, UTCPoolAllocator<8, tagSYM *> > SymVector;

// @ 0x101dcd70 forced frame align pad
void CDbgInfoGenerator::MergeSymList(tagLOCBLK *blk, CDbgInfoGenerator::LocBlkList *list)
{
    tagLOCBLK *s2 = blk->next;
    if (!s2) return;
    tagLOCBLK *p = list->head->next;
    if (!p) {
        list->head = blk;
        return;
    }
    // The walk reuses the parameter: the original pushes the parameter's own slot.
    for (blk = p; blk->sym; blk = (tagLOCBLK *)blk->sym)
        ;
    blk->sym = (tagSYM *)s2;
    ((SymVector *)((char *)this + 0x18))->push_back((tagSYM *&)blk);
}

} // OptDbg
