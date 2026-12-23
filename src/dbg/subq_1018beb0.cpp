// build: ltcg
// @ 0x1018beb0 exact
// Library map member from dbg.obj.
#include "pool.h"
#include <map>
#include <utility>

struct tagSYMBOL;

typedef std::pair<unsigned long, unsigned long> SymbolIdPair;
typedef std::map<tagSYMBOL *, SymbolIdPair, std::less<tagSYMBOL *>,
                 UTCPoolAllocator<4, std::pair<tagSYMBOL *, SymbolIdPair> > > SymbolPairMap;

namespace std {
template<>
__declspec(noinline) void _Alloc_construct::_Fn<
    UTCPoolAllocator<4, _Tree_node<std::pair<tagSYMBOL * const, SymbolIdPair>, void *> >,
    std::pair<tagSYMBOL * const, SymbolIdPair>,
    std::pair<tagSYMBOL *, SymbolIdPair> >(
        _Wrap_int,
        UTCPoolAllocator<4, _Tree_node<std::pair<tagSYMBOL * const, SymbolIdPair>, void *> > &,
        std::pair<tagSYMBOL * const, SymbolIdPair> *_Ptr,
        std::pair<tagSYMBOL *, SymbolIdPair> &&_Val)
{   // construct the value at _Ptr; never throws
    ::new (static_cast<void *>(_Ptr)) std::pair<tagSYMBOL * const, SymbolIdPair>(std::move(_Val));
}
}

template class std::map<tagSYMBOL *, SymbolIdPair, std::less<tagSYMBOL *>,
                        UTCPoolAllocator<4, std::pair<tagSYMBOL *, SymbolIdPair> > >;
