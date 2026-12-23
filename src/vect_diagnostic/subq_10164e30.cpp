// Library container member from vect_diagnostic.obj.
#include <list>
#include <utility>
#include "pool.h"

typedef unsigned short *Elem;
typedef UTCPoolAllocator<33, Elem> ElemAlloc;

// @ 0x10164e30 forced frame align pad
template class std::_List_alloc<false, std::_List_base_types<Elem, ElemAlloc> >;
