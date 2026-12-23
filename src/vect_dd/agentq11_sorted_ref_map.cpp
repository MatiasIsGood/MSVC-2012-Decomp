// Tree members from vect_dd.obj (the sorted-reference map).
#include <map>
#include <utility>
#include "pool.h"

struct tagDDSortedReferences;

// @ 0x10168980 forced 0,3,4,1,2,5; inline ??R?$less@PAUtagDDSortedReferences@@@std@@QBE_NABQAUtagDDSortedReferences@@0@Z no; conv ??R?$less@PAUtagDDSortedReferences@@@std@@QBE_NABQAUtagDDSortedReferences@@0@Z dead=0
template class std::map<tagDDSortedReferences *, std::pair<int, int>, std::less<tagDDSortedReferences *>,
                        UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, std::pair<int, int> > > >;

template class std::_Tree<std::_Tmap_traits<tagDDSortedReferences *, std::pair<int, int>,
                                           std::less<tagDDSortedReferences *>,
                                           UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, std::pair<int, int> > >,
                                           false> >;
