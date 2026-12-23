// build: ltcg
// @ 0x1018bc00 open 93% layout: the _Lrotate/_Rrotate calls keep this map's COMDAT name instead of set<unsigned long>'s folded one, the _Xlen throw block is placed inline instead of after the epilogue, and the profile moved the rebalance loop to the cold area
// std::_Tree<_Tmap_traits<pair<tagMOD *, unsigned long>, unsigned long, ...> >::_Insert_at
// from dbg.obj: the red-black fixup after inserting into the module-stamp map.
#include "pool.h"
#include <map>
#include <utility>

struct tagMOD;

typedef std::pair<tagMOD *, unsigned long> ModStamp;

template class std::map<ModStamp, unsigned long, std::less<ModStamp>,
    UTCPoolAllocator<4, std::pair<ModStamp, unsigned long> > >;
