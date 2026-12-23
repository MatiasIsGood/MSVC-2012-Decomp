// @ 0x101eb3d0 exact
// _Tree::insert(hint, pair&&) from vect_dd.obj: the sorted-reference range map.
#include <map>
#include <utility>
#include "pool.h"

struct tagDDSortedReferences;

typedef std::_Tree<std::_Tmap_traits<tagDDSortedReferences *, std::pair<int, int>, std::less<tagDDSortedReferences *>,
                                    UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, std::pair<int, int> > >,
                                    false> >
    DdRangeTree;

template DdRangeTree::iterator DdRangeTree::insert<std::pair<tagDDSortedReferences *, std::pair<int, int> > >(
    DdRangeTree::const_iterator, std::pair<tagDDSortedReferences *, std::pair<int, int> > &&);
