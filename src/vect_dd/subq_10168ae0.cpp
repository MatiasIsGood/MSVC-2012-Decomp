// build: ltcg
// @ 0x10168ae0 open 93% layout: profile moved the exception/rebalance blocks; rotate and _Xlen calls carry other instantiations' folded names
// Library tree member from vect_dd.obj: _Tree<_Tmap_traits<tagDDSortedReferences *, std::pair<int, int>,
//     std::less<tagDDSortedReferences *>, UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, std::pair<int, int> > >,
//     false> >::_Insert_at (insert next to a node and rebalance).
#define _Nil_obj g_103fa8fa
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <map>
#include <utility>

struct tagDDSortedReferences;

typedef std::map<tagDDSortedReferences *, std::pair<int, int>, std::less<tagDDSortedReferences *>,
    UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, std::pair<int, int> > > > DdMap;

template class std::map<tagDDSortedReferences *, std::pair<int, int>, std::less<tagDDSortedReferences *>,
    UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, std::pair<int, int> > > >;

void InsertAt(DdMap &m, DdMap::iterator where, DdMap::value_type &v)
{
    m.insert(where, v);
}
