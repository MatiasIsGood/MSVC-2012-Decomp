// Library list members from typeSysBuild.obj.
#include <list>
#include <utility>
#include "pool.h"

// @ 0x1012ec70 forced frame align pad
template class std::_List_alloc<false, std::_List_base_types<
    std::pair<const unsigned int, std::pair<int, long> >,
    UTCPoolAllocator<36, std::pair<unsigned int, std::pair<int, long> > > > >;
