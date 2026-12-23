// build: /D_HAS_EXCEPTIONS=0
// @ 0x1018aa80 forced inline ??0?$_List_buy@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@QAE@ABV?$UTCPoolAllocator@$07PAVTuple@@@@@Z#1/??0?$_List_alloc@$0A@U?$_List_base_types@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@std@@QAE@ABV?$UTCPoolAllocator@$07PAVTuple@@@@@Z no; conv ??0?$_List_alloc@$0A@U?$_List_base_types@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@std@@QAE@ABV?$UTCPoolAllocator@$07PAVTuple@@@@@Z dead=1
// std::list<Tuple *, UTCPoolAllocator<8, Tuple *> >: its copy constructor is a member of this
// instantiation (the pool allocator and the node type decide its code).
#include "call_types.h"
#include "pool.h"

// The original kept the base constructor and insert() calls out of line.
#pragma inline_depth(0)
#include <list>
template class std::list<Tuple *, UTCPoolAllocator<8, Tuple *> >;
#pragma inline_depth()
