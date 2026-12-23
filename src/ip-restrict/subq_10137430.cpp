// @ 0x10137430 forced 0,2,3,7,4,6,5,1
// std::_Tree<...>::_Rrotate from ip-restrict.obj, emitted by the explicit
// instantiation below.
#include "pool.h"
#include <map>
#include <utility>

namespace InterProceduralRestrictAnalysis {
class RestrictnessNode;
}

typedef std::_Tmap_traits<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *, std::less<unsigned long>,
    UTCPoolAllocator<45, std::pair<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *> >, false>
    RestrictnessTraits;

template class std::_Tree<RestrictnessTraits>;
