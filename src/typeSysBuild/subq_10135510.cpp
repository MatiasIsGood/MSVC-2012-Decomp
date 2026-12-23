// Allocate<38, std::vector<TypeSystem::OriginalTR, UTCPoolAllocator<38, TypeSystem::OriginalTR>>>
// from typeSysBuild.obj: pool allocation plus placement default construction.
#include "pool.h"
#include <vector>

namespace TypeSystem {
struct OriginalTR {
    int field_0;
    int field_4;
};
}

template<int Pool, class T> T *Allocate()
{
    char *storage = getmem(Pool, sizeof(T));
    if (storage)
        return new (storage) T;
    return 0;
}

typedef std::vector<TypeSystem::OriginalTR, UTCPoolAllocator<38, TypeSystem::OriginalTR> > Records;

// @ 0x10135510 exact
template Records *Allocate<38, Records>();
