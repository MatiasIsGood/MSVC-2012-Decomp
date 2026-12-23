// @ 0x100f8b70 forced frame align pad
// std::_Tree_alloc constructor for the pool map of dbg.obj.
#include "pool.h"
#include <map>
#include <utility>

struct tagMOD;

template class std::map<tagMOD *, unsigned long, std::less<tagMOD *>,
    UTCPoolAllocator<4, std::pair<tagMOD *, unsigned long> > >;
