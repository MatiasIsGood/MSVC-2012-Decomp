// @ 0x10240580 forced frame align pad
// std::_Tree_alloc<false, ...>::_Buyheadnode for the LocalSymInfo map (dpcdbg.obj).
#include <map>
#include <vector>
#include "pool.h"

struct DEFRANGESYMHLSL;
typedef std::vector<const DEFRANGESYMHLSL *, UTCPoolAllocator<8, const DEFRANGESYMHLSL *> > DefRangeVec;
struct LocalSymInfo {
    unsigned field_0;
    DefRangeVec ranges;
};

typedef std::pair<const unsigned char *const, LocalSymInfo> LocalSymValue;
typedef std::_Tree_base_types<LocalSymValue, UTCPoolAllocator<8, std::pair<const unsigned char *, LocalSymInfo> > > LocalSymTypes;
typedef std::_Tree_alloc<false, LocalSymTypes> LocalSymTreeAlloc;

std::_Tree_node<LocalSymValue, void *> *(LocalSymTreeAlloc::*g_buyheadnode)() = &LocalSymTreeAlloc::_Buyheadnode;
