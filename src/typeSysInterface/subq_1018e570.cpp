// Library list node member from typeSysInterface.obj.
#include "pool.h"
#include <list>

struct tagRICHTYPE;

// @ 0x1018e570 forced frame align pad
template class std::list<tagRICHTYPE *, UTCPoolAllocator<8, tagRICHTYPE *> >;
