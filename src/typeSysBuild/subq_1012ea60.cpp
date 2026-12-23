// build: ltcg /EHs-c-
// Pool allocation of the symbol map from typeSysBuild.obj.
#include <unordered_map>
#include <utility>
#include "pool.h"

template <int Pool, class T> T *__fastcall Allocate()
{
    T *p = (T *)getmem(Pool, sizeof(T));
    return p ? new (p) T : 0;
}

typedef std::unordered_map<unsigned int, std::pair<int, long>, std::hash<unsigned int>,
    std::equal_to<unsigned int>,
    UTCPoolAllocator<36, std::pair<unsigned int, std::pair<int, long> > > > SymbolMap;

// @ 0x1012ea60 forced 0,1,3,2
template SymbolMap *__fastcall Allocate<36, SymbolMap>();
