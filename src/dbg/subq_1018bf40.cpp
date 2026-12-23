// build: ltcg /D_HAS_EXCEPTIONS=0
// @ 0x1018bf40 forced 0,1,3,4,5,6,11,12,9,14,2,7,8,10/13
// Library tree member from dbg.obj:
// std::_Tree<std::_Tset_traits<unsigned long, std::less<unsigned long>,
//     UTCPoolAllocator<4, unsigned long>, false> >::_Insert_nohint.
// The comparator and the iterator comparisons are real calls in the original, so they are kept
// out of line here (the pattern of rgn/subq_100fe360.cpp and dbg/subq_1018b860.cpp).
#include "pool.h"
#include <set>
#include <utility>

typedef std::_Tree_val<std::_Tree_simple_types<unsigned long> > SetVal;

namespace std {

template <> __declspec(noinline) bool less<unsigned long>::operator()(
    const unsigned long &_Left, const unsigned long &_Right) const
{
    return _Left < _Right;
}

template <> __declspec(noinline) bool _Tree_const_iterator<SetVal>::operator==(
    const _Tree_const_iterator<SetVal> &_Right) const;

template <> __declspec(noinline) _Tree_unchecked_const_iterator<SetVal> &
_Tree_unchecked_const_iterator<SetVal>::operator--();

} // namespace std

template class std::set<unsigned long, std::less<unsigned long>, UTCPoolAllocator<4, unsigned long> >;
