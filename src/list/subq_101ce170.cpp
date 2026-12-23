// build: ltcg
// @ 0x101ce170 exact
// _Tree move constructor with allocator, for the lister buffer set. The base
// constructor, the allocator comparison, _Copy and _Assign_rv stay out of line.
#include "fleet/list_s050.h"
#include <set>

typedef std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> > ListerSet;
typedef std::_Tree<std::_Tset_traits<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *>, false> > ListerTree;
typedef std::_Tree_alloc<false, std::_Tree_base_types<LISTER_BUFFER *, UTCPoolAllocator<8, LISTER_BUFFER *> > > ListerTreeAlloc;
typedef UTCPoolAllocator<8, std::_Tree_node<LISTER_BUFFER *, void *> > NodeAlloc;

template <> __declspec(noinline) void ListerTree::_Assign_rv(ListerTree &&);

template <> __declspec(noinline)
std::_Tree_alloc<false, std::_Tree_base_types<LISTER_BUFFER *, UTCPoolAllocator<8, LISTER_BUFFER *> > >::_Tree_alloc(const UTCPoolAllocator<8, LISTER_BUFFER *> &)
{ this->_Myhead = this->_Buyheadnode(); }

namespace std {
template <> __declspec(noinline) bool operator!=<NodeAlloc, NodeAlloc>(const _Wrap_alloc<NodeAlloc> &_Left, const _Wrap_alloc<NodeAlloc> &_Right)
{ return !(_Left == _Right); }
}

template class std::_Tree<std::_Tset_traits<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *>, false> >;
