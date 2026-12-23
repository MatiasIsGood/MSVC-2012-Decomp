// @ 0x101d1510 exact
// build: ltcg
// _Tree<...>::insert(value_type&&) for the ListerSet tree, from list.obj.
#include "fleet/list_s050.h"
#include <set>

typedef std::_Tree<std::_Tset_traits<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *>, false> > ListerTree;

// _Nil_obj is a file-static empty tag in the original TU; it is named by its linked address.
extern std::_Nil g_103fa94c;

namespace std {
template<>
pair<ListerTree::const_iterator, bool> ListerTree::insert(LISTER_BUFFER *&& _Val)
{
    return (_Insert_nohint(false, forward<LISTER_BUFFER *>(_Val), g_103fa94c));
}
}

typedef std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> > ListerSet;
template class std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> >;
