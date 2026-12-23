// Library tree members from fgopt.obj.
#include "pool.h"
#include <map>
#include <utility>
#include <vector>

class Tuple;
typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > TupleVector;
typedef std::map<Tuple *, TupleVector, std::less<Tuple *>,
    UTCPoolAllocator<8, std::pair<Tuple *, TupleVector> > > TupleMap;

// The tree's _Buynode for pair<Tuple *, TupleVector> is instantiated through a use like this one.
// @ 0x10166e90 forced inline ??$construct@U?$pair@QAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@std@@U?$pair@PAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@2@@?$_Wrap_alloc@V?$UTCPoolAllocator@$07U?$_Tree_node@U?$pair@QAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@std@@PAX@std@@@@@std@@QAEXPAU?$pair@QAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@1@$$QAU?$pair@PAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@1@@Z#1/??$construct@U?$pair@QAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@std@@U?$pair@PAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@2@@?$allocator_traits@V?$UTCPoolAllocator@$07U?$_Tree_node@U?$pair@QAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@std@@PAX@std@@@@@std@@SIXAAV?$UTCPoolAllocator@$07U?$_Tree_node@U?$pair@QAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@std@@PAX@std@@@@PAU?$pair@QAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@1@$$QAU?$pair@PAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@1@@Z#1/??$_Fn@V?$UTCPoolAllocator@$07U?$_Tree_node@U?$pair@QAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@std@@PAX@std@@@@U?$pair@QAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@std@@U?$pair@PAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@3@@_Alloc_construct@std@@SIXU_Wrap_int@1@AAV?$UTCPoolAllocator@$07U?$_Tree_node@U?$pair@QAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@std@@PAX@std@@@@PAU?$pair@QAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@1@$$QAU?$pair@PAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@1@@Z#1/??$?0PAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@?$pair@QAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@std@@QAE@$$QAU?$pair@PAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@1@PAPAX@Z no; conv ??$?0PAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@?$pair@QAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@std@@QAE@$$QAU?$pair@PAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@1@PAPAX@Z dead=2
void addTupleVector(TupleMap &map, Tuple *key, TupleVector &&value)
{
    map.insert(std::pair<Tuple *, TupleVector>(key, std::move(value)));
}
