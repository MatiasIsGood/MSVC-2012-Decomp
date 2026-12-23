// @ 0x101be2e0 exact
// build: ltcg
// std::_Tree::_Insert_nohint for the symbol offsets map (dbg.obj).
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <map>
#include <utility>

struct tagSYMBOL;

typedef std::pair<unsigned long, unsigned long> SymbolOffsets;
typedef std::pair<tagSYMBOL *, SymbolOffsets> SymbolPair;
typedef std::map<tagSYMBOL *, SymbolOffsets, std::less<tagSYMBOL *>,
    UTCPoolAllocator<4, SymbolPair> > SymbolMap;
typedef std::_Tree_val<std::_Tree_simple_types<SymbolMap::value_type> > SymbolTree;

namespace std {

// The comparator and the iterator comparison are real calls in the original.
template<>
__declspec(noinline) bool less<tagSYMBOL *>::operator()(
    tagSYMBOL *const &_Left, tagSYMBOL *const &_Right) const
{
    return _Left < _Right;
}

// Declared only: no body in the TU, so the call stays a call.
template<>
bool _Tree_const_iterator<SymbolTree>::operator==(
    const _Tree_const_iterator<SymbolTree> &_Right) const;

}

// Instantiates _Insert_nohint<SymbolPair &, _Tree_node *> through the
// perfect-forwarding insert overload, as in the original.
void offsets_insert(SymbolMap &_Map, SymbolPair &_Val)
{
    _Map.insert(_Val);
}

template class std::map<tagSYMBOL *, SymbolOffsets, std::less<tagSYMBOL *>,
    UTCPoolAllocator<4, SymbolPair> >;
