// @ 0x10137480 forced 0,2,4,6,3,7,5,1
// Library map member from ip-restrict.obj.
#include "pool.h"
#include <map>

namespace InterProceduralRestrictAnalysis { class RestrictnessNode; }

template class std::map<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *, std::less<unsigned long>,
    UTCPoolAllocator<45, std::pair<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *> > >;
