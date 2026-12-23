// @ 0x1012e270 forced frame align pad
// Library list member from typeSysBuild.obj:
// std::_List_alloc<0, std::_List_base_types<std::pair<unsigned int const, unsigned int>,
//     UTCPoolAllocator<35, std::pair<unsigned int, unsigned int> > > >::_List_alloc(allocator const&)
// build: ltcg
#include <list>
#include <utility>
#include "pool.h"

template class std::_List_alloc<false, std::_List_base_types<std::pair<const unsigned int, unsigned int>,
    UTCPoolAllocator<35, std::pair<unsigned int, unsigned int> > > >;
