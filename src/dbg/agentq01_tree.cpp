// Library tree member from dbg.obj.
#include "pool.h"
#include <map>

struct tagMOD;

// A map from a module and an offset to another offset, kept in pool 4.
typedef std::pair<tagMOD *, unsigned long> ModuleKey;
typedef std::pair<const ModuleKey, unsigned long> ModuleValue;
typedef std::_Tree_node<ModuleValue, void *> ModuleNode;

typedef std::map<ModuleKey, unsigned long, std::less<ModuleKey>,
    UTCPoolAllocator<4, std::pair<ModuleKey, unsigned long> > > ModuleMap;

// The head node of an empty tree.
// @ 0x100f8ab0 forced inline ?allocate@?$_Wrap_alloc@V?$UTCPoolAllocator@$03U?$_Tree_node@U?$pair@$$CBU?$pair@PAUtagMOD@@K@std@@K@std@@PAX@std@@@@@std@@QAEPAU?$_Tree_node@U?$pair@$$CBU?$pair@PAUtagMOD@@K@std@@K@std@@PAX@2@I@Z#1/?allocate@?$UTCPoolAllocator@$03U?$_Tree_node@U?$pair@$$CBU?$pair@PAUtagMOD@@K@std@@K@std@@PAX@std@@@@QBEPAU?$_Tree_node@U?$pair@$$CBU?$pair@PAUtagMOD@@K@std@@K@std@@PAX@std@@I@Z no; conv ?allocate@?$UTCPoolAllocator@$03U?$_Tree_node@U?$pair@$$CBU?$pair@PAUtagMOD@@K@std@@K@std@@PAX@std@@@@QBEPAU?$_Tree_node@U?$pair@$$CBU?$pair@PAUtagMOD@@K@std@@K@std@@PAX@std@@I@Z dead=0,1; frame align pad
template class std::map<ModuleKey, unsigned long, std::less<ModuleKey>,
    UTCPoolAllocator<4, std::pair<ModuleKey, unsigned long> > >;
