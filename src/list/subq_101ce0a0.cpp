// build: ltcg
// Library tree member from list.obj: map<tagMOD *, set<LISTER_BUFFER *, ...>>::insert(pair &&).
#include "fleet/list_s050.h"
#include <set>
#include <map>

typedef std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> > ListerSet;
typedef std::pair<tagMOD *, ListerSet> ModPair;
typedef std::map<tagMOD *, ListerSet, std::less<tagMOD *>, UTCPoolAllocator<8, ModPair> > ModMap;

template class std::map<tagMOD *, ListerSet, std::less<tagMOD *>, UTCPoolAllocator<8, ModPair> >;

// @ 0x101ce0a0 forced frame align pad
template std::pair<ModMap::iterator, bool>
std::_Tree<std::_Tmap_traits<tagMOD *, ListerSet, std::less<tagMOD *>,
    UTCPoolAllocator<8, ModPair>, false> >::insert<ModPair>(ModPair &&);
