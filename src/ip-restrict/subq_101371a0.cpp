// build: ltcg
// @ 0x101371a0 exact
// Library map member from ip-restrict.obj: the node maker (rvalue pair) of the
// map keyed by unsigned long.  Pool 45 comes from the mangled name ($0CN).
#include "pool.h"
#include <map>
#include <utility>

namespace InterProceduralRestrictAnalysis {
class RestrictnessNode;
}

typedef std::map<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *, std::less<unsigned long>,
                 UTCPoolAllocator<45, std::pair<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *> > >
    RestrictedMap;

namespace std {
template<>
__declspec(noinline) void _Alloc_construct::_Fn<
    UTCPoolAllocator<45, _Tree_node<std::pair<unsigned long const, InterProceduralRestrictAnalysis::RestrictnessNode *>, void *> >,
    std::pair<unsigned long const, InterProceduralRestrictAnalysis::RestrictnessNode *>,
    std::pair<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *> >(
        _Wrap_int,
        UTCPoolAllocator<45, _Tree_node<std::pair<unsigned long const, InterProceduralRestrictAnalysis::RestrictnessNode *>, void *> > &,
        std::pair<unsigned long const, InterProceduralRestrictAnalysis::RestrictnessNode *> *_Ptr,
        std::pair<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *> &&_Val)
{   // construct the value at _Ptr; never throws
    ::new (static_cast<void *>(_Ptr))
        std::pair<unsigned long const, InterProceduralRestrictAnalysis::RestrictnessNode *>(std::move(_Val));
}
} // namespace std

template class std::map<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *, std::less<unsigned long>,
                        UTCPoolAllocator<45, std::pair<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *> > >;
