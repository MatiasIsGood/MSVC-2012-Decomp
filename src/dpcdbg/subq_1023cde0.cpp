// build: ltcg
// @ 0x1023cde0 exact
// std::_Tree::_Insert_nohint for the unsigned -> long map (dpcdbg.obj).
#define _HAS_EXCEPTIONS 0
#include <map>
#include "pool.h"

typedef std::map<unsigned int, long, std::less<unsigned int>,
    UTCPoolAllocator<8, std::pair<unsigned int, long> > > UIntMap;
typedef std::_Tree_val<std::_Tree_simple_types<UIntMap::value_type> > UIntTree;

namespace std {

// The comparator and the iterator comparison are real calls in the original.
template<>
__declspec(noinline) bool less<unsigned int>::operator()(
    unsigned int const &_Left, unsigned int const &_Right) const
{
    return _Left < _Right;
}

// Declared only: no body in the TU, so the call stays a call.
template<>
bool _Tree_const_iterator<UIntTree>::operator==(
    const _Tree_const_iterator<UIntTree> &_Right) const;

}

// Instantiates _Insert_nohint<value_type &, _Tree_node *> through the
// perfect-forwarding insert overload, as in the original.
void uintlong_insert(UIntMap &_Map, UIntMap::value_type &_Val)
{
    _Map.insert(_Val);
}

template class std::map<unsigned int, long, std::less<unsigned int>,
    UTCPoolAllocator<8, std::pair<unsigned int, long> > >;
