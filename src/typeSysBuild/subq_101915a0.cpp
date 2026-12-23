// build: ltcg /EHs-c-
// Pool allocation of a std::unordered_multimap that uses the compiler's pool allocator.
#include "pool.h"
#include <unordered_map>
#include <utility>

struct tagMOD;
struct tagSYMBOL;

template <int Pool, class T> T *__fastcall Allocate()
{
    T *p = (T *)getmem(Pool, sizeof(T));
    return p ? new (p) T : 0;
}

typedef std::unordered_multimap<unsigned long, std::pair<tagMOD *, tagSYMBOL *>, std::hash<unsigned long>,
    std::equal_to<unsigned long>,
    UTCPoolAllocator<34, std::pair<unsigned long, std::pair<tagMOD *, tagSYMBOL *> > > > ModSymbolMap;

// @ 0x101915a0 forced 0,1,3,2
template ModSymbolMap *__fastcall Allocate<34, ModSymbolMap>();
