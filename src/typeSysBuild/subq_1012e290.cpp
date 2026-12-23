// build: ltcg
// @ 0x1012e290 forced frame align pad
// Library list node members from typeSysBuild.obj.
#include "pool.h"
#include <list>
#include <utility>

typedef std::pair<unsigned int const, unsigned int> UIntPair;

// The list of a map's elements, whose pair is not assignable, so only the node allocator is instantiated.
template class std::_List_alloc<false, std::_List_base_types<UIntPair,
    UTCPoolAllocator<35, std::pair<unsigned int, unsigned int> > > >;
