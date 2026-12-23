// Allocate a hash map from the type-system pool (typeSysBuild.obj).
// build: ltcg /EHs-c-
#include "pool.h"
#include <unordered_map>

template <int Pool, class T>
T *__fastcall Allocate()
{
    T *p = (T *)getmem(Pool, sizeof(T));
    return p ? new (p) T : 0;
}

typedef std::unordered_map<unsigned, unsigned, std::hash<unsigned>, std::equal_to<unsigned>,
    UTCPoolAllocator<37, std::pair<unsigned, unsigned> > > TypeMap;

// @ 0x1012e0e0 forced 0,1,3,2
template TypeMap *Allocate<37, TypeMap>();
