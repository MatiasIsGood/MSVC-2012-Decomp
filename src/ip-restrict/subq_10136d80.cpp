// @ 0x10136d80 exact
// std::_Tree<std::_Tmap_traits<unsigned long, RestrictnessNode *,
//     std::less<unsigned long>,
//     UTCPoolAllocator<45, std::pair<unsigned long, RestrictnessNode *> >, false> >::equal_range
// from ip-restrict.obj.
#include "pool.h"
#include <map>

namespace InterProceduralRestrictAnalysis { class RestrictnessNode; }

template class std::_Tree<std::_Tmap_traits<unsigned long,
    InterProceduralRestrictAnalysis::RestrictnessNode *, std::less<unsigned long>,
    UTCPoolAllocator<45, std::pair<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *> >,
    false> >;
