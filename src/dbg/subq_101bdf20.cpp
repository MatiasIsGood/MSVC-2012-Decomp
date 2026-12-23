// build: ltcg
// @ 0x101bdf20 exact
// Library map member from dbg.obj.
#include "pool.h"
#include <map>
#include <utility>
#include <vector>

struct tagSYMBOL;

typedef std::vector<unsigned long> SymbolOffsets;
typedef std::map<tagSYMBOL *, SymbolOffsets, std::less<tagSYMBOL *>,
                 UTCPoolAllocator<4, std::pair<tagSYMBOL *, SymbolOffsets> > > SymbolOffsetsMap;

namespace std {
template<>
__declspec(noinline) void _Alloc_construct::_Fn<
    UTCPoolAllocator<4, _Tree_node<std::pair<tagSYMBOL * const, SymbolOffsets>, void *> >,
    std::pair<tagSYMBOL * const, SymbolOffsets>,
    std::pair<tagSYMBOL *, SymbolOffsets> >(
        _Wrap_int,
        UTCPoolAllocator<4, _Tree_node<std::pair<tagSYMBOL * const, SymbolOffsets>, void *> > &,
        std::pair<tagSYMBOL * const, SymbolOffsets> *_Ptr,
        std::pair<tagSYMBOL *, SymbolOffsets> &&_Val)
{   // construct the value at _Ptr; never throws
    ::new (static_cast<void *>(_Ptr)) std::pair<tagSYMBOL * const, SymbolOffsets>(std::move(_Val));
}
}

template class std::map<tagSYMBOL *, SymbolOffsets, std::less<tagSYMBOL *>,
                        UTCPoolAllocator<4, std::pair<tagSYMBOL *, SymbolOffsets> > >;
