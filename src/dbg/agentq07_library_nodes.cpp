// Library container members from dbg.obj.
#include <list>
#include <map>
#include <utility>
#include "pool.h"

struct tagMOD;

// The node maker of std::list<std::pair<const char *const, unsigned int>,
// UTCPoolAllocator<4, std::pair<const char *, unsigned int> > >, instantiated on its own.
// @ 0x100fe440 forced 0,1,3,4,5,6,7,2
template class std::_List_alloc<false, std::_List_base_types<std::pair<const char *const, unsigned int>,
    UTCPoolAllocator<4, std::pair<const char *, unsigned int> > > >;

// The node maker of std::map<std::pair<tagMOD *, unsigned long>, unsigned long, std::less<std::pair<tagMOD *, unsigned long> >,
// UTCPoolAllocator<4, std::pair<std::pair<tagMOD *, unsigned long>, unsigned long> > >, instantiated on its own.
// @ 0x100f77e0 forced inline ?allocate@?$_Wrap_alloc@V?$UTCPoolAllocator@$03U?$_Tree_node@U?$pair@$$CBU?$pair@PAUtagMOD@@K@std@@K@std@@PAX@std@@@@@std@@QAEPAU?$_Tree_node@U?$pair@$$CBU?$pair@PAUtagMOD@@K@std@@K@std@@PAX@2@I@Z#1/?allocate@?$UTCPoolAllocator@$03U?$_Tree_node@U?$pair@$$CBU?$pair@PAUtagMOD@@K@std@@K@std@@PAX@std@@@@QBEPAU?$_Tree_node@U?$pair@$$CBU?$pair@PAUtagMOD@@K@std@@K@std@@PAX@std@@I@Z no; conv ?allocate@?$UTCPoolAllocator@$03U?$_Tree_node@U?$pair@$$CBU?$pair@PAUtagMOD@@K@std@@K@std@@PAX@std@@@@QBEPAU?$_Tree_node@U?$pair@$$CBU?$pair@PAUtagMOD@@K@std@@K@std@@PAX@std@@I@Z dead=0,1; frame align pad
template class std::_Tree_buy<std::pair<const std::pair<tagMOD *, unsigned long>, unsigned long>,
    UTCPoolAllocator<4, std::pair<std::pair<tagMOD *, unsigned long>, unsigned long> > >;
