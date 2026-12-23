// @ 0x101e2620 exact
// build: ltcg /D_HAS_EXCEPTIONS=0
// Library tree member from refcounting.obj. The comparator and the iterator comparison are
// real calls in the original, so they are kept out of line here.
#include "pool.h"
#include <map>
#include <utility>

struct RefLifetimeInfo;

typedef std::pair<const int, RefLifetimeInfo *> LifetimeEntry;
typedef std::map<int, RefLifetimeInfo *, std::less<int>,
    UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> > > LifetimeMap;
typedef std::_Tree_val<std::_Tree_simple_types<LifetimeEntry> > LifetimeVal;

namespace std {

template<>
__declspec(noinline) bool less<int>::operator()(const int &_Left, const int &_Right) const
{
    return _Left < _Right;
}

template<>
__declspec(noinline) bool _Tree_const_iterator<LifetimeVal>::operator==(
    const _Tree_const_iterator<LifetimeVal> &_Right) const
{
    return this->_Ptr == _Right._Ptr;
}

}

// An lvalue insert instantiates _Insert_nohint for a pair lvalue.
void InsertLifetime(LifetimeMap &_Map, LifetimeMap::value_type &_Val)
{
    _Map.insert(_Val);
}

template class std::map<int, RefLifetimeInfo *, std::less<int>,
    UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> > >;
