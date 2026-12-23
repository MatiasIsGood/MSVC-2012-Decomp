// build: ltcg
// @ 0x101a8800 exact
// Library map member from vect_dd.obj: the node maker (rvalue pair) of the
// map keyed by (unsigned long, __int64). Pool 33 comes from the mangled name ($0CB).
#include "pool.h"
#include <map>
#include <utility>

class Tuple;

typedef std::pair<unsigned long, __int64> ModKey;
typedef std::map<ModKey, Tuple *, std::less<ModKey>,
                 UTCPoolAllocator<33, std::pair<ModKey, Tuple *> > > TupleMap;

namespace std {
template<>
__declspec(noinline) void _Alloc_construct::_Fn<
    UTCPoolAllocator<33, _Tree_node<std::pair<ModKey const, Tuple *>, void *> >,
    std::pair<ModKey const, Tuple *>,
    std::pair<ModKey, Tuple *> >(
        _Wrap_int,
        UTCPoolAllocator<33, _Tree_node<std::pair<ModKey const, Tuple *>, void *> > &,
        std::pair<ModKey const, Tuple *> *_Ptr,
        std::pair<ModKey, Tuple *> &&_Val)
{   // construct the value at _Ptr; never throws
    ::new (static_cast<void *>(_Ptr)) std::pair<ModKey const, Tuple *>(std::move(_Val));
}
} // namespace std

template class std::map<ModKey, Tuple *, std::less<ModKey>,
                        UTCPoolAllocator<33, std::pair<ModKey, Tuple *> > >;
