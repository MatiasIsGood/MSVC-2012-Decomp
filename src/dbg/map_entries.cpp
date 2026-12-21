// build: /GS
#include "buffer.h"

namespace CPPCollectionClasses {
template<class T, int N, class Hash, class Alloc>
class HashedArray {
    struct Row {
        unsigned state, field_4;
        T item;
    };
    Buffer<N * sizeof(Row), Alloc> rows;
    unsigned capacity, count;
    void ExtendTable(unsigned);
    void Add(const T &, unsigned *);
public:
    bool Find(const T &, T *, unsigned *) const;
};

template<class K, class V, int N, class Alloc>
struct Map {
    struct Pair { K key; V value; unsigned field_c; };
    struct PairHash {};
    HashedArray<Pair, N, PairHash, Alloc> table;
    bool Find(const K &, V *) const;
};
typedef Map<unsigned __int64, unsigned long, 256, PoolAlloc4> TheMap;
typedef TheMap::Pair ThePair;
typedef HashedArray<ThePair, 256, TheMap::PairHash, PoolAlloc4> TheArray;

// @ 0x1018d220 forced 0,1,3,2; frame align pad
bool TheMap::Find(const unsigned __int64 &key, unsigned long *value) const
{
    Pair pair;
    pair.key = key;
    pair.value = 0;
    pair.field_c = 0;
    if (table.Find(pair, &pair, 0)) {
        *value = pair.value;
        return true;
    }
    return false;
}

// @ 0x1018d550 forced 0,2/1; frame align pad
void TheArray::Add(const ThePair &pair, unsigned *index)
{
    // The shift keeps this doubling distinct from the one below, so the growth size is recomputed.
    if (count >= (capacity << 1) / 3) {
        ExtendTable(capacity * 2);
        Find(pair, 0, index);
    }
    ((Row *)rows.data)[*index].item = pair;
    ((Row *)rows.data)[*index].state = 0x55555555;
    ++count;
}
}
