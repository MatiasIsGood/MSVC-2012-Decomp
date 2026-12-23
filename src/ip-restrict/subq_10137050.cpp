// build: ltcg /D_HAS_EXCEPTIONS=0
// Library tree members from ip-restrict.obj.
#include "pool.h"
#include <map>
#include <utility>

namespace InterProceduralRestrictAnalysis {
class RestrictnessNode;
}

typedef std::pair<const unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *> SymbolEntry;
typedef std::_Tree_val<std::_Tree_simple_types<SymbolEntry> > SymbolTree;

// @ 0x10137050 open 98%
template class std::map<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *, std::less<unsigned long>,
    UTCPoolAllocator<45, std::pair<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *> > >;
