// @ 0x100ced90 open 72% layout: the original's rare blocks are moved to a cold area (120 of 305 bytes) and its frame is 12 bytes; ours keeps the extra iterator path inline with an 8-byte frame
// build: ltcg
// Library map member from globopt.obj: _Tree::_Insert_hint for the tagBV map.
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <map>
#include <utility>

struct tagBV;

template class std::map<unsigned int, tagBV *, std::less<unsigned int>,
    UTCPoolAllocator<13, std::pair<unsigned int, tagBV *> > >;
