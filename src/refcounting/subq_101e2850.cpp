// build: ltcg
// @ 0x101e2850 forced inline ?_Min@?$_Tree_val@U?$_Tree_simple_types@U?$pair@$$CBHPAURefLifetimeInfo@@@std@@@std@@@std@@SIPAU?$_Tree_node@U?$pair@$$CBHPAURefLifetimeInfo@@@std@@PAX@2@PAU32@@Z#1 no; inline ?_Max@?$_Tree_val@U?$_Tree_simple_types@U?$pair@$$CBHPAURefLifetimeInfo@@@std@@@std@@@std@@SIPAU?$_Tree_node@U?$pair@$$CBHPAURefLifetimeInfo@@@std@@PAX@2@PAU32@@Z#1 no
// Library map erase member from refcounting.obj.
#include "pool.h"
#include <map>
struct RefLifetimeInfo { char field_0[0x24]; };
template class std::map<int, RefLifetimeInfo *, std::less<int>, UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> > >;
