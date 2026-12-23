// @ 0x101be3a0 open 78% inline: iterator == and _Destroy_if_not_nil inlined; LTCG whole-program choices differ
// std::_Tree::_Insert_nohint for the symbol offsets map (dbg.obj).
// build: ltcg
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <map>
#include <vector>

struct tagSYMBOL;

namespace std {
// The comparator stays an out-of-line call in the original.
template<> struct less<tagSYMBOL *> {
    __declspec(noinline) bool operator()(tagSYMBOL *const &, tagSYMBOL *const &) const;
};
}

typedef std::vector<unsigned long> SymbolOffsets;
typedef std::map<tagSYMBOL *, SymbolOffsets, std::less<tagSYMBOL *>,
                 UTCPoolAllocator<4, std::pair<tagSYMBOL *, SymbolOffsets> > > SymbolOffsetsMap;

// Instantiates _Insert_nohint<pair<tagSYMBOL *const, SymbolOffsets> &, _Tree_node *>
// through the value_type insert overload, as in the original.
void offsets_insert(SymbolOffsetsMap &_Map, tagSYMBOL *_Key, const SymbolOffsets &_Val)
{
    _Map.insert(std::make_pair(_Key, _Val));
}
