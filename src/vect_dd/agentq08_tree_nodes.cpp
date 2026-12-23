// Library tree node members from vect_dd.obj.
#include "pool.h"
#include <map>
#include <utility>

class Tuple;
struct tagDDSortedReferences;

// @ 0x10168cc0 forced inline ?allocate@?$_Wrap_alloc@V?$UTCPoolAllocator@$0CB@U?$_Tree_node@U?$pair@$$CBHU?$pair@PAVTuple@@PAV1@@std@@@std@@PAX@std@@@@@std@@QAEPAU?$_Tree_node@U?$pair@$$CBHU?$pair@PAVTuple@@PAV1@@std@@@std@@PAX@2@I@Z#1/?allocate@?$UTCPoolAllocator@$0CB@U?$_Tree_node@U?$pair@$$CBHU?$pair@PAVTuple@@PAV1@@std@@@std@@PAX@std@@@@QBEPAU?$_Tree_node@U?$pair@$$CBHU?$pair@PAVTuple@@PAV1@@std@@@std@@PAX@std@@I@Z no; conv ?allocate@?$UTCPoolAllocator@$0CB@U?$_Tree_node@U?$pair@$$CBHU?$pair@PAVTuple@@PAV1@@std@@@std@@PAX@std@@@@QBEPAU?$_Tree_node@U?$pair@$$CBHU?$pair@PAVTuple@@PAV1@@std@@@std@@PAX@std@@I@Z dead=0,1; frame align pad
// forcing inline:...=no makes the call but gives 57 bytes with a different frame
typedef std::pair<Tuple *, Tuple *> TuplePair;
typedef std::pair<tagDDSortedReferences *, std::pair<int, int> > SortedPair;

template class std::map<int, TuplePair, std::less<int>, UTCPoolAllocator<33, std::pair<int, TuplePair> > >;
template class std::map<tagDDSortedReferences *, std::pair<int, int>, std::less<tagDDSortedReferences *>, UTCPoolAllocator<33, SortedPair> >;
