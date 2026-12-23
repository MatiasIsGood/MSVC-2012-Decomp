// build: ltcg /D_HAS_EXCEPTIONS=0
// @ 0x10168090 open 82% regalloc: frame is 0xc vs 0x10 (pad), this copied to eax, _Addleft reloaded from the slot, _Where==begin() inlined; comparator/iterator calls carry other ICF names
// Library tree member from vect_dd.obj:
// std::_Tree<std::_Tmap_traits<tagDDSortedReferences *, Coefficient *, std::less<tagDDSortedReferences *>,
//     UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, Coefficient *> >, false> >::_Insert_nohint.
// The comparator and the iterator comparisons are real calls in the original, so they are kept
// out of line here (like subq_101a8860.cpp and subq_101c3050.cpp).
#include "pool.h"
#include <map>
#include <utility>

struct tagDDSortedReferences;
struct Coefficient;
typedef tagDDSortedReferences *DdKey;

typedef std::pair<const tagDDSortedReferences *, Coefficient *> DdEntry;
typedef std::_Tree_val<std::_Tree_simple_types<DdEntry> > DdTree;

namespace std {

template <> __declspec(noinline) bool less<DdKey>::operator()(
    const DdKey &left, const DdKey &right) const
{
    return left < right;
}

template <> __declspec(noinline) bool _Tree_unchecked_const_iterator<DdTree>::operator==(
    const _Tree_unchecked_const_iterator<DdTree> &right) const
{
    return this->_Ptr == right._Ptr;
}

template <> __declspec(noinline) _Tree_unchecked_const_iterator<DdTree>::_Myiter &
_Tree_unchecked_const_iterator<DdTree>::operator--();

}

typedef std::map<tagDDSortedReferences *, Coefficient *, std::less<tagDDSortedReferences *>,
    UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, Coefficient *> > > DdMap;

#pragma inline_depth(0)
template class std::map<tagDDSortedReferences *, Coefficient *, std::less<tagDDSortedReferences *>,
    UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, Coefficient *> > >;
#pragma inline_depth()
