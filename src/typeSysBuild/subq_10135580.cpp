// Library list members from typeSysBuild.obj.
#include <list>
#include <utility>
#include "pool.h"

struct tagRICHTYPE;

typedef std::pair<unsigned int const, tagRICHTYPE *> RichTypePair;

// @ 0x10135580 forced frame align pad
template class std::_List_alloc<false, std::_List_base_types<RichTypePair, UTCPoolAllocator<35, std::pair<unsigned int, tagRICHTYPE *> > > >;
