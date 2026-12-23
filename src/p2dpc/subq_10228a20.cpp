// @ 0x10228a20 exact
// build: ltcg
// std::_Tree::_Insert_nohint for the ptrInfo map (p2dpc.obj).
#define _HAS_EXCEPTIONS 0
#include <map>
#include "pool.h"

struct ptrInfo { int v[9]; };

typedef std::map<unsigned int, ptrInfo, std::less<unsigned int>,
    UTCPoolAllocator<0, std::pair<unsigned int, ptrInfo> > > PtrMap;
typedef std::_Tree_val<std::_Tree_simple_types<PtrMap::value_type> > PtrTree;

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
bool _Tree_const_iterator<PtrTree>::operator==(
    const _Tree_const_iterator<PtrTree> &_Right) const;

}

// Instantiates _Insert_nohint<value_type &, _Tree_node *> through the
// perfect-forwarding insert overload, as in the original.
void ptrinfo_insert(PtrMap &_Map, PtrMap::value_type &_Val)
{
    _Map.insert(_Val);
}

template class std::map<unsigned int, ptrInfo, std::less<unsigned int>,
    UTCPoolAllocator<0, std::pair<unsigned int, ptrInfo> > >;
