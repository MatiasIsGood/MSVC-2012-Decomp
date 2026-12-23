// Library container member from dbg.obj.
#include <list>
#include <utility>
#include "pool.h"

typedef std::pair<const char *const, unsigned int> Pair;
typedef UTCPoolAllocator<4, std::pair<const char *, unsigned int> > PairAlloc;

// The whole list class cannot be instantiated (the pair key has no assignment), only the allocator base the
// original has.
// @ 0x100fe6f0 forced frame align pad
template class std::_List_alloc<false, std::_List_base_types<Pair, PairAlloc> >;
