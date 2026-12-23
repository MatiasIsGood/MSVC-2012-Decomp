// @ 0x1018b700 open 78% inline: _Uninitialized_copy/_Uninitialized_move wrappers stayed out of line and _Orphan_all was inlined away (real headers at debug level 0); frame needs align pad
// std::vector<unsigned long, UTCPoolAllocator<8, unsigned long> >::_Insert<iterator>(
//     const_iterator, iterator, iterator, forward_iterator_tag) from dbg.obj, from the
// compiler's own <vector>. The original has no EH setup, so the STL's exceptions are off.
#define _HAS_EXCEPTIONS 0
#include <vector>
#include "pool.h"

typedef std::vector<unsigned long, UTCPoolAllocator<8, unsigned long> > ULongVec;

template void ULongVec::_Insert<ULongVec::iterator>(
    ULongVec::const_iterator, ULongVec::iterator, ULongVec::iterator, std::forward_iterator_tag);
