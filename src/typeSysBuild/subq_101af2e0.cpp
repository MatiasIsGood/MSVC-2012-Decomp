// @ 0x101af2e0 exact
// Pool allocation of an unordered_map with in-place construction (typeSysBuild.obj).
#include "pool.h"
#include <functional>
#include <utility>

namespace TypeSystem { class PdbTRP; }

// Only the ctor is needed here; declaring the map by hand keeps the call out of line.
// nothrow: the original has no EH frame around the call.
namespace std {
template <class K, class V, class H, class E, class A>
class unordered_map {
public:
    __declspec(nothrow) explicit unordered_map(unsigned int buckets);
    char _storage[0x20];
};
}

template <int Pool, class T, class Arg>
T *__fastcall Allocate(Arg &&arg)
{
    T *p = (T *)getmem(Pool, sizeof(T));
    return p ? new (p) T(arg) : 0;
}

typedef std::unordered_map<unsigned short *, TypeSystem::PdbTRP *, std::hash<unsigned short *>,
    std::equal_to<unsigned short *>,
    UTCPoolAllocator<37, std::pair<unsigned short *, TypeSystem::PdbTRP *> > > Updb37;

template Updb37 *__fastcall Allocate<37, Updb37, int>(int &&);
