// build: ltcg
// @ 0x101eb7d0 forced frame align pad
// Library list _Insert from vect_diagnostic.obj.
#include "pool.h"
#include <list>

typedef std::list<unsigned short *, UTCPoolAllocator<33, unsigned short *> > USList;

// LTCG constant-argument clone: _Incsize is always called with 1 and reads no argument.
template <> void USList::_Incsize(USList::size_type)
{
    if (max_size() - _Mysize - 1 < 1)
        _Xlength_error("list<T> too long");
    _Mysize += 1;
}

template void USList::_Insert<unsigned short *>(USList::_Unchecked_const_iterator,
    unsigned short * &&);
