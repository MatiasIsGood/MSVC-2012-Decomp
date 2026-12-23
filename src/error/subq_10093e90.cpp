// build: ltcg
// @ 0x10093e90 open 56% inline: the original calls less, the iterator compares and _Insert_at out of line; ours inlines them and keeps this in edi
// Library tree member from error.obj: _Tree<std::_Tmap_traits<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
//     UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> >, false> >::_Insert_hint (hint insert of an
// lvalue pair, which first builds the node and then passes it).
#define _Nil_obj g_103fa8fa
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <map>
#include <utility>

struct tagMOD;
class WARNING_TABLE { public: short e[128][2]; };

typedef std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> > > WarningMap;

template class std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> > >;

void InsertWithHint(WarningMap &m, WarningMap::iterator where, WarningMap::value_type &v)
{
    m.insert(where, v);
}
