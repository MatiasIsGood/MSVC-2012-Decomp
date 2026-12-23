// build: ltcg
// @ 0x101cddb0 open 88% regalloc: 350/353 bytes; the remaining call targets are ICF-folded aliases (less<unsigned int> for less<tagMOD*>)
// std::map<tagMOD *, ListerSet>::_Insert_hint from list.obj.
#define _HAS_EXCEPTIONS 0
#include "fleet/list_s050.h"
#include <map>
#include <set>

typedef std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> > ListerSet;
typedef std::pair<tagMOD *const, ListerSet> ModEntry;
typedef std::_Tree_val<std::_Tree_simple_types<ModEntry> > ModTreeVal;

// The original keeps both of these as calls instead of inlining them.
namespace std {
template <> __declspec(noinline) bool less<tagMOD *>::operator()(
    tagMOD *const &left, tagMOD *const &right) const
{
    return left < right;
}

template <> __declspec(noinline) bool _Tree_const_iterator<ModTreeVal>::operator==(
    const _Tree_const_iterator<ModTreeVal> &right) const
{
    return this->_Ptr == right._Ptr;
}
}

template class std::map<tagMOD *, ListerSet, std::less<tagMOD *>, UTCPoolAllocator<8, std::pair<tagMOD *, ListerSet> > >;
