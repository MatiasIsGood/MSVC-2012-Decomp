// build: ltcg
// @ 0x101e0d50 forced frame align pad
#include "pool.h"
#include <list>
#include <utility>

struct tagBV;

typedef std::pair<std::pair<unsigned long, unsigned long>, tagBV *> BVKeyPair;
typedef std::pair<const std::pair<unsigned long, unsigned long>, tagBV *> BVValue;
typedef std::list<BVValue, UTCPoolAllocator<9, BVKeyPair> > BVList;

// LTCG constant-argument clone: _Incsize is always called with 1 and reads no argument.
template <> void BVList::_Incsize(BVList::size_type)
{
    if (max_size() - _Mysize - 1 < 1)
        _Xlength_error("list<T> too long");
    _Mysize += 1;
}

template void BVList::_Insert<BVKeyPair>(BVList::_Unchecked_const_iterator,
    BVKeyPair &&);
