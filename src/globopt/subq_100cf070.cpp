// @ 0x100cf070 open 91% regalloc: _Lbound/_Buynode are inlined as in the original, but the key pointer is hoisted to ebx and constants use mov/lea instead of the push/pop pairs
// build: /O2
// Library map member from globopt.obj: map<unsigned int, tagBV *>::operator[].
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <map>
#include <utility>

struct tagBV;

#pragma optimize("s", on)
template class std::map<unsigned int, tagBV *, std::less<unsigned int>,
    UTCPoolAllocator<13, std::pair<unsigned int, tagBV *> > >;
#pragma optimize("", on)
