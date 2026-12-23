// @ 0x101b2e60 exact
// Allocate<36, std::vector<TypeSystem::TRP *, UTCPoolAllocator<36, TypeSystem::TRP *>>>
// from typeSysBuild.obj: pool allocation plus placement default construction.
#include "pool.h"
#include <vector>

namespace TypeSystem { class TRP; }

template<int Pool, class T>
T *Allocate()
{
    void *p = getmem(Pool, sizeof(T));
    return p ? new (p) T() : 0;
}

typedef std::vector<TypeSystem::TRP *, UTCPoolAllocator<36, TypeSystem::TRP *> > TRPs;

template TRPs *Allocate<36, TRPs>();
