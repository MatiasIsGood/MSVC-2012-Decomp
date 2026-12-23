// Pool allocation of a std::unordered_multimap that uses the compiler's pool allocator, from typeSysBuild.obj.
#include "pool.h"
#include <unordered_map>
#include <utility>

struct PoolPlacement {};
// The original inlines the placement new but calls the container's constructor:
// inline_depth(0) keeps the constructor call, __forceinline keeps this one expanded.
__forceinline void *__cdecl operator new(unsigned, void *where, PoolPlacement)
{
    return where;
}

#pragma inline_depth(0)
template <unsigned int Pool, class T, class A1>
T *__fastcall Allocate(A1 &&a1)
{
    T *p = (T *)getmem(Pool, sizeof(T));
    return p ? new (p, PoolPlacement()) T(a1) : 0;
}

typedef std::unordered_multimap<unsigned int, unsigned int, std::hash<unsigned int>,
    std::equal_to<unsigned int>,
    UTCPoolAllocator<37, std::pair<unsigned int, unsigned int> > > MergedMap;

// @ 0x1012e090 exact
template MergedMap *__fastcall Allocate<37, MergedMap, int>(int &&);
