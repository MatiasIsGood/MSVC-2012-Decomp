// build: ltcg /D_HAS_EXCEPTIONS=0
// @ 0x101cdfe0 open 90% regalloc: stack slots and registers differ (this at -8 vs -4, _Where not joined with the dead _Val slot, _Addleft in dl vs al)
// std::_Tree<std::_Tset_traits<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter,
//     UTCPoolAllocator<8, LISTER_BUFFER *>, false> >::_Insert_nohint from list.obj.
#include "fleet/list_s050.h"
#include <set>
#include <utility>

typedef std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter,
    UTCPoolAllocator<8, LISTER_BUFFER *> > ListerSet;
typedef std::_Tree_val<std::_Tree_simple_types<LISTER_BUFFER *> > ListerVal;

// The original keeps the iterator comparison as a call.
namespace std {

template<>
bool _Tree_const_iterator<ListerVal>::operator==(
    const _Tree_const_iterator<ListerVal> &_Right) const;

}

// The rvalue insert instantiates _Insert_nohint<LISTER_BUFFER *, _Nil>, as in the original.
void ListerInsert(ListerSet &_Set, LISTER_BUFFER *&&_Val)
{
    _Set.insert(std::move(_Val));
}

template class std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter,
    UTCPoolAllocator<8, LISTER_BUFFER *> >;
