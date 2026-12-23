// build: ltcg
// @ 0x101be5f0 forced frame align pad
// Library tree member from dbg.obj: map<tagSYMBOL *, vector<unsigned long>>::insert(pair &&).
#include "pool.h"
#include <map>
#include <vector>

struct tagSYMBOL;

typedef std::vector<unsigned long> SymbolVector;
typedef std::pair<tagSYMBOL *, SymbolVector> SymbolPair;
typedef std::map<tagSYMBOL *, SymbolVector, std::less<tagSYMBOL *>,
    UTCPoolAllocator<4, SymbolPair> > SymbolMap;

template class std::map<tagSYMBOL *, SymbolVector, std::less<tagSYMBOL *>, UTCPoolAllocator<4, SymbolPair> >;

template std::pair<SymbolMap::iterator, bool>
std::_Tree<std::_Tmap_traits<tagSYMBOL *, SymbolVector, std::less<tagSYMBOL *>,
    UTCPoolAllocator<4, SymbolPair>, false> >::insert<SymbolPair>(SymbolPair &&);
