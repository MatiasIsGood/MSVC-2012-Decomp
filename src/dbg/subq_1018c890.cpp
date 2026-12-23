// @ 0x1018c890 exact
// Library map member from dbg.obj.
// build: ltcg
#include "pool.h"
#include <map>
#include <utility>

struct tagMOD;

typedef std::map<tagMOD *, unsigned long, std::less<tagMOD *>,
                 UTCPoolAllocator<4, std::pair<tagMOD *, unsigned long> > > ModMap;

namespace std {
template<>
__declspec(noinline) void _Alloc_construct::_Fn<
    UTCPoolAllocator<4, _Tree_node<std::pair<tagMOD * const, unsigned long>, void *> >,
    std::pair<tagMOD * const, unsigned long>,
    std::pair<tagMOD *, int> >(
        _Wrap_int,
        UTCPoolAllocator<4, _Tree_node<std::pair<tagMOD * const, unsigned long>, void *> > &,
        std::pair<tagMOD * const, unsigned long> *_Ptr,
        std::pair<tagMOD *, int> &&_Val)
{   // construct the value at _Ptr; never throws
    ::new (static_cast<void *>(_Ptr)) std::pair<tagMOD * const, unsigned long>(std::move(_Val));
}
}

template class std::map<tagMOD *, unsigned long, std::less<tagMOD *>,
                        UTCPoolAllocator<4, std::pair<tagMOD *, unsigned long> > >;

void ModMapInsert(ModMap &m, tagMOD *mod)
{
    m.insert(std::pair<tagMOD *, int>(mod, 0));
}
