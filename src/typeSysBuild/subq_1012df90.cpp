// @ 0x1012df90 exact
// Pool allocation of std::vector<TypeSystem::MergedTR, UTCPoolAllocator<37, TypeSystem::MergedTR> >
// from typeSysBuild.obj.
#include "pool.h"
#include <utility>
#include <vector>

namespace TypeSystem {
// The original's _Uninit_move copies 8 bytes (two 4-byte fields); the members themselves are not known.
struct MergedTR {
    unsigned int field_0;
    unsigned int field_4;
};
}

template<int Pool, class T> T *Allocate()
{
    char *storage = getmem(Pool, sizeof(T));
    if (storage)
        return new (storage) T;
    return 0;
}

template std::vector<TypeSystem::MergedTR, UTCPoolAllocator<37, TypeSystem::MergedTR> > *
Allocate<37, std::vector<TypeSystem::MergedTR, UTCPoolAllocator<37, TypeSystem::MergedTR> >>();
