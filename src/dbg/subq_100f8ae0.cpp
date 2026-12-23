// Pool-allocator node allocation from dbg.obj, ICF-shared by several debug symbol maps.
#include "pool.h"
#include <map>

struct tagSYMBOL;

typedef std::pair<unsigned long, unsigned long> OffsetPair;
typedef std::pair<tagSYMBOL *, OffsetPair> SymbolValue;
typedef std::_Tree_node<std::pair<tagSYMBOL *const, OffsetPair>, void *> SymbolNode;

// @ 0x100f8ae0 exact
// The original keeps this allocate out of line; its count was folded to one, so it
// allocates a single node and never reads the argument.
template <> __declspec(noinline) SymbolNode *UTCPoolAllocator<4, SymbolNode>::allocate(size_type) const
{
    return (pointer)getmem(4, sizeof(SymbolNode));
}

typedef std::map<tagSYMBOL *, OffsetPair, std::less<tagSYMBOL *>, UTCPoolAllocator<4, SymbolValue> > SymbolMap;
template class std::map<tagSYMBOL *, OffsetPair, std::less<tagSYMBOL *>, UTCPoolAllocator<4, SymbolValue> >;
