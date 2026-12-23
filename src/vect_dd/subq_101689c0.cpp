// @ 0x101689c0 open 93% layout: all code inline here vs the profiled original's 93-byte cold fixup piece; prove_layout cannot map the blocks (different orderings) 93%
// std::_Tree<std::_Tmap_traits<tagDDSortedReferences *, Coefficient *, std::less<tagDDSortedReferences *>,
//     UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, Coefficient *> >, false> >::_Insert_at
// from vect_dd.obj (the red-black insert fixup).
#include "pool.h"
#include <map>
#include <utility>

struct tagDDSortedReferences;
struct Coefficient;

typedef std::map<tagDDSortedReferences *, Coefficient *, std::less<tagDDSortedReferences *>,
    UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, Coefficient *> > > CoefficientMap;

template class std::map<tagDDSortedReferences *, Coefficient *, std::less<tagDDSortedReferences *>,
    UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, Coefficient *> > >;
