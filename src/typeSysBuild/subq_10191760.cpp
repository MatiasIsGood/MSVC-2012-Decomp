// Library list members from typeSysBuild.obj.
#include <list>
#include <utility>
#include "pool.h"

struct tagMOD;
struct tagSYMBOL;

// @ 0x10191760 forced frame align pad
template class std::_List_alloc<false, std::_List_base_types<
    std::pair<const unsigned long, std::pair<tagMOD *, tagSYMBOL *> >,
    UTCPoolAllocator<34, std::pair<unsigned long, std::pair<tagMOD *, tagSYMBOL *> > > > >;
