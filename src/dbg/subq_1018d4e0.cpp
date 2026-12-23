// build: ltcg
// @ 0x1018d4e0 exact
// std::list<std::pair<const char *const, unsigned int>,
//     UTCPoolAllocator<4, std::pair<const char *, unsigned int> > >::_Buynode
// from dbg.obj: allocates a node, then constructs the value through the
// allocator's fallback _Alloc_construct::_Fn (the node allocator cannot
// construct the pair).
#include <list>
#include <utility>
#include "pool.h"

typedef std::pair<const char *const, unsigned int> NameIndex;
typedef std::pair<const char *, unsigned int> NameIndexArg;
typedef UTCPoolAllocator<4, NameIndexArg> NameIndexAlloc;
typedef std::_List_node<NameIndex, void *> NameIndexNode;
typedef UTCPoolAllocator<4, NameIndexNode> NameIndexNodeAlloc;

namespace std {
template<>
__declspec(noinline)
void _Alloc_construct::_Fn<NameIndexNodeAlloc, NameIndex, NameIndex>(
    _Wrap_int,
    NameIndexNodeAlloc &,
    NameIndex *_Ptr,
    NameIndex &&_Val)
{   // construct the value at _Ptr
    ::new (static_cast<void *>(_Ptr)) NameIndex(std::move(_Val));
}
}

template class std::_List_alloc<false, std::_List_base_types<NameIndex, NameIndexAlloc> >;
template NameIndexNode *std::_List_buy<NameIndex, NameIndexAlloc>::_Buynode<NameIndex>(
    NameIndexNode *, NameIndexNode *, NameIndex &&);
