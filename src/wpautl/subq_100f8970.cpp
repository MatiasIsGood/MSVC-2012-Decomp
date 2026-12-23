// build: ltcg
// @ 0x100f8970 open 59% inline: the original calls less, the iterator compare/_Insert_at/_Insert_nohint out of line and has a profile-split cold area; ours inlines them
// Library tree member from wpautl.obj: _Tree<_Tmap_traits<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
//     UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> >, false> >::_Insert_hint (hint insert of a
// const lvalue pair).
#define _Nil_obj g_103fa8fa
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <map>
#include <utility>

struct tagMOD;
class WARNING_TABLE { public: int data[631]; };

typedef std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> > > WarningMap;

template class std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> > >;

void InsertHintConst(WarningMap &m, WarningMap::const_iterator where, const WarningMap::value_type &v)
{
    m.insert(where, v);
}
