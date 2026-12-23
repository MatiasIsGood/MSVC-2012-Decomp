// @ 0x101bdf50 forced conv ??_G?$vector@KV?$UTCPoolAllocator@$03K@@@std@@QAEPAXI@Z dead=1
#include <vector>
#include "pool.h"

typedef std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > InnerVector;
typedef std::_Wrap_alloc<UTCPoolAllocator<4, InnerVector> > OuterAlloc;

template void std::_Destroy_range<OuterAlloc>(InnerVector *, InnerVector *, OuterAlloc &,
                                              std::_Nonscalar_ptr_iterator_tag);
