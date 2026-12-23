// build: ltcg
// @ 0x101be5b0 forced frame align pad
// std::_Tree<_Tmap_traits<tagSYMBOL *, pair<unsigned long, unsigned long>,
//     less<tagSYMBOL *>, UTCPoolAllocator<4, ...>, false>>::insert(_Valty&&)
// from dbg.obj.
#include "pool.h"
#include <map>

struct tagSYMBOL;

typedef std::pair<tagSYMBOL *, std::pair<unsigned long, unsigned long> > SymbolEntry;
typedef std::_Tree<std::_Tmap_traits<tagSYMBOL *, std::pair<unsigned long, unsigned long>,
    std::less<tagSYMBOL *>, UTCPoolAllocator<4, SymbolEntry>, false> > SymbolTree;

template std::pair<SymbolTree::iterator, bool>
SymbolTree::insert<SymbolEntry>(SymbolEntry &&);
