// Allocate from typeSysBuild.obj: a pooled unordered_map, constructed with a bucket count.
// The original has no EH frame and keeps the map constructor as a call.
// build: /EHs-c-
#include "pool.h"
#include <functional>

namespace std {
// Declared without a body so the constructor stays a call, as in the original.
template <class K, class V, class H, class E, class A>
class unordered_map {
    void *_storage[8];  // the real unordered_map's size (the original allocates 32 bytes)
public:
    explicit unordered_map(unsigned buckets);
};
}

template <int Pool, class T, class Arg>
T *__fastcall Allocate(Arg &&arg)
{
    T *p = (T *)getmem(Pool, sizeof(T));
    return p ? new (p) T(arg) : 0;
}

typedef std::unordered_map<unsigned, unsigned, std::hash<unsigned>, std::equal_to<unsigned>,
    UTCPoolAllocator<35, std::pair<unsigned, unsigned> > > TypeMap;

// @ 0x10134e30 exact
template TypeMap *Allocate<35, TypeMap, int>(int &&);
