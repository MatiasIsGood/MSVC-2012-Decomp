// build: ltcg
// @ 0x1018b560 open 94% layout: the _Lrotate/_Rrotate calls keep this map's COMDAT name instead of the map<unsigned int, long> / set<unsigned long> folded ones (instantiating the donors did not flip the kept name), and the profile moved the whole rebalance loop to the cold area
// std::_Tree<_Tmap_traits<tagMOD *, unsigned long, ...> >::_Insert_at from dbg.obj:
// the red-black fixup after inserting a node into the warning table map.
// The _Lrotate/_Rrotate calls carry the map<unsigned int, long> and set<unsigned long>
// instantiations' folded names, so those containers are instantiated first.
#include "pool.h"
#include <map>
#include <set>

struct tagMOD;

template class std::map<tagMOD *, unsigned long, std::less<tagMOD *>,
    UTCPoolAllocator<4, std::pair<tagMOD *, unsigned long> > >;
template class std::map<unsigned int, long, std::less<unsigned int>,
    UTCPoolAllocator<8, std::pair<unsigned int, long> > >;
template class std::set<unsigned long, std::less<unsigned long>,
    UTCPoolAllocator<8, unsigned long> >;
