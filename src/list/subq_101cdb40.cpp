// build: ltcg /EHs-c-
// @ 0x101cdb40 exact
// std::_Alloc_construct::_Fn for the ListerMap tree node (list.obj).
#include "fleet/list_s050.h"
#include <set>
#include <map>

typedef std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> > ListerSet;
typedef std::map<tagMOD *, ListerSet, std::less<tagMOD *>, UTCPoolAllocator<8, std::pair<tagMOD *, ListerSet> > > ListerMap;
typedef std::pair<tagMOD *const, ListerSet> ModNodePair;
typedef UTCPoolAllocator<8, std::_Tree_node<ModNodePair, void *> > NodeAlloc;

namespace std {
// The pair converting constructor is a call in the original; its defaulted dummy argument
// cannot be used through an explicit specialization, so it is passed here.
template <> template <> __declspec(noinline)
pair<tagMOD *const, ListerSet>::pair(std::pair<tagMOD *, ListerSet> &&_Right, void **)
    : first(std::forward<tagMOD *>(_Right.first)), second(std::forward<ListerSet>(_Right.second)) {}

template <> __declspec(noinline)
void _Alloc_construct::_Fn<NodeAlloc, ModNodePair, std::pair<tagMOD *, ListerSet> >(
    _Wrap_int, NodeAlloc &, ModNodePair *_Ptr, std::pair<tagMOD *, ListerSet> &&_Val)
{
    ::new ((void *)_Ptr) ModNodePair(std::forward<std::pair<tagMOD *, ListerSet> >(_Val), (void **)0);
}
}

template class std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> >;
template class std::map<tagMOD *, ListerSet, std::less<tagMOD *>, UTCPoolAllocator<8, std::pair<tagMOD *, ListerSet> > >;
