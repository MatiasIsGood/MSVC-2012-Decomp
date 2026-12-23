// Library tree member from ip-restrict.obj.
#include <map>
#include <iterator>

namespace InterProceduralRestrictAnalysis { class RestrictnessNode; }

typedef std::map<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *> SymbolMap;

// The number of entries between two positions in a map.
// @ 0x10136e40 forced 0,2,3,1; inline ??9?$_Tree_const_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@$$CBKPAVRestrictnessNode@InterProceduralRestrictAnalysis@@@std@@@std@@@std@@@std@@QBE_NABV01@@Z no
unsigned CountEntries(SymbolMap::const_iterator first, SymbolMap::const_iterator last)
{
    unsigned count = 0;
    std::_Distance(first, last, count);
    return count;
}
