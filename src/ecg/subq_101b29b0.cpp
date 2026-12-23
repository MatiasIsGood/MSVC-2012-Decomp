// @ 0x101b29b0 forced frame align pad
// Library list member from ecg.obj:
// std::_List_alloc<0, std::_List_base_types<WorkItem, UTCPoolAllocator<41, WorkItem> > >::_List_alloc(allocator const&)
#include <list>
#include "pool.h"

struct WorkItem { unsigned long field_0, field_4; };

template class std::_List_alloc<false, std::_List_base_types<WorkItem, UTCPoolAllocator<41, WorkItem> > >;
