// @ 0x101cdae0 forced frame align pad
// build: /D_HAS_EXCEPTIONS=0
#include "fleet/list_s050.h"
#include <set>
#include <utility>

typedef std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> > ListerSet;

ListerSet *ListerSetMove_use(ListerSet *s)
{
    return new ListerSet(std::move(*s));
}
