// Library tree member from vect.obj.
#include "pool.h"
#include <map>

class Tuple;

typedef std::pair<const int, std::pair<Tuple *, Tuple *> > TuplePair;
typedef std::_Tree_node<TuplePair, void *> TupleNode;

// A map from an id to a pair of tuples, kept in pool 33.
typedef std::map<int, std::pair<Tuple *, Tuple *>, std::less<int>,
    UTCPoolAllocator<33, std::pair<int, std::pair<Tuple *, Tuple *> > > > TuplePairMap;

// The head node of an empty tree.
// @ 0x10168d00 forced inline ?allocate@?$_Wrap_alloc@V?$UTCPoolAllocator@$0CB@U?$_Tree_node@U?$pair@$$CBHU?$pair@PAVTuple@@PAV1@@std@@@std@@PAX@std@@@@@std@@QAEPAU?$_Tree_node@U?$pair@$$CBHU?$pair@PAVTuple@@PAV1@@std@@@std@@PAX@2@I@Z#1/?allocate@?$UTCPoolAllocator@$0CB@U?$_Tree_node@U?$pair@$$CBHU?$pair@PAVTuple@@PAV1@@std@@@std@@PAX@std@@@@QBEPAU?$_Tree_node@U?$pair@$$CBHU?$pair@PAVTuple@@PAV1@@std@@@std@@PAX@std@@I@Z no; conv ?allocate@?$UTCPoolAllocator@$0CB@U?$_Tree_node@U?$pair@$$CBHU?$pair@PAVTuple@@PAV1@@std@@@std@@PAX@std@@@@QBEPAU?$_Tree_node@U?$pair@$$CBHU?$pair@PAVTuple@@PAV1@@std@@@std@@PAX@std@@I@Z dead=0,1; frame align pad
template class std::map<int, std::pair<Tuple *, Tuple *>, std::less<int>,
    UTCPoolAllocator<33, std::pair<int, std::pair<Tuple *, Tuple *> > > >;
