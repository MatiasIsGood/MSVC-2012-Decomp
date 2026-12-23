// @ 0x100fe360 forced 0,6,7,8,9,14/1,2,3,4,5,10,11,12,13
// std::_Tree<std::_Tset_traits<tagLOCBLK *, std::less<tagLOCBLK *>,
//     UTCPoolAllocator<0, tagLOCBLK *>, false> >::_Insert_nohint<std::_Nil> from rgn.obj.
// The comparator and the iterator comparisons are real calls in the original, so they are
// kept out of line here.
// build: ltcg
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <set>
#include <utility>

struct tagLOCBLK;

namespace std {

template<>
struct less<tagLOCBLK *> {
    __declspec(noinline) bool operator()(tagLOCBLK *const &_Left,
                                        tagLOCBLK *const &_Right) const
        {   // an empty comparator: the object address does not matter
        return _Left < _Right;
        }
};

typedef _Tree_simple_types<tagLOCBLK *> LocblkValTypes;
typedef _Tree_val<LocblkValTypes> LocblkVal;

template<>
__declspec(noinline) _Tree_unchecked_const_iterator<LocblkVal> &
_Tree_unchecked_const_iterator<LocblkVal>::operator--();

template<>
__declspec(noinline) bool _Tree_const_iterator<LocblkVal>::operator==(
    const _Tree_const_iterator<LocblkVal> &) const;

} // namespace std

template class std::set<tagLOCBLK *, std::less<tagLOCBLK *>, UTCPoolAllocator<0, tagLOCBLK *> >;
