// Library member from list.obj.
#include "pool.h"
#include <set>

class LISTER_BUFFER;
typedef std::set<LISTER_BUFFER *, std::less<LISTER_BUFFER *>, UTCPoolAllocator<8, LISTER_BUFFER *> > ListerSet;

// @ 0x101d0bf0 forced frame align pad
template class std::set<LISTER_BUFFER *, std::less<LISTER_BUFFER *>, UTCPoolAllocator<8, LISTER_BUFFER *> >;
