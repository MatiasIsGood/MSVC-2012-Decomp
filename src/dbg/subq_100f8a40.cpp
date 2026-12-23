// @ 0x100f8a40 forced frame align pad
// std::_Tree_alloc constructor for the pool set of dbg.obj.
#include "pool.h"
#include <set>

template class std::set<unsigned long, std::less<unsigned long>,
    UTCPoolAllocator<4, unsigned long> >;
