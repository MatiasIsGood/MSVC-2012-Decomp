// build: ltcg
// @ 0x1004ead0 open 58% inline: the original calls less, the iterator compares, _Insert_at and _Insert_nohint out of line with a profile-split cold area; ours inlines them
// Library tree member from refcounting.obj: _Tree<_Tmap_traits<int, RefLifetimeInfo *, std::less<int>,
//     UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> >, false> >::_Insert_hint (hint insert of an
// lvalue pair, which first builds the node and then passes it).
#define _Nil_obj g_103fa8fa
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <map>
#include <utility>

struct RefLifetimeInfo;

typedef std::map<int, RefLifetimeInfo *, std::less<int>,
    UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> > > LifetimeMap;

template class std::map<int, RefLifetimeInfo *, std::less<int>,
    UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> > >;

void InsertHint(LifetimeMap &m, LifetimeMap::iterator where, LifetimeMap::value_type &v)
{
    m.insert(where, v);
}
