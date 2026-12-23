// @ 0x10137410 exact
// Pooled Allocate of a vector of GlobalSideEffectNode pointers, ip-restrict.obj.
#include "pool.h"
#include <vector>

namespace InterProceduralRestrictAnalysis { class GlobalSideEffectNode; }

template<int Pool, class T>
T *Allocate()
{
    void *p = getmem(Pool, sizeof(T));
    return p ? new (p) T() : 0;
}

using namespace InterProceduralRestrictAnalysis;

template std::vector<GlobalSideEffectNode *, UTCPoolAllocator<45, GlobalSideEffectNode *> > *
Allocate<45, std::vector<GlobalSideEffectNode *, UTCPoolAllocator<45, GlobalSideEffectNode *> > >();
