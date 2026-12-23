// @ 0x1012ece0 exact
// Pooled construction of the type system's unsigned map from a bucket count.
// The map's constructor is declared, not defined: the original calls it out of line
// (0x1012ee40), and including <unordered_map> would let c2 inline it here.
#include "pool.h"
#include <utility>

namespace std {
template<class T> struct hash;
template<class T> struct equal_to;
template<class K, class V, class H, class E, class A>
class unordered_map {
public:
    typedef unsigned int size_type;
    explicit unordered_map(size_type buckets) throw();
private:
    void *field[8]; // 32 bytes: sizeof the map in the original
};
}

template<int Pool, class T, class A>
T *__fastcall Allocate(A &&a)
{
    T *p = (T *)getmem(Pool, sizeof(T));
    return p ? new (p) T(a) : 0;
}

typedef std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>,
                           std::equal_to<unsigned int>,
                           UTCPoolAllocator<38, std::pair<unsigned int, unsigned int> > > Uu38;

template Uu38 *__fastcall Allocate<38, Uu38, int>(int &&);
