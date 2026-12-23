// build: ltcg
// Library map member from ecg.obj.
#include "pool.h"
#include <map>
#include <utility>

typedef std::map<unsigned, long, std::less<unsigned>,
                 UTCPoolAllocator<8, std::pair<unsigned, long> > > UIntLongMap;

namespace std {
template<>
__declspec(noinline) void _Alloc_construct::_Fn<
    UTCPoolAllocator<8, _Tree_node<std::pair<unsigned const, long>, void *> >,
    std::pair<unsigned const, long>,
    std::pair<unsigned, long> >(
        _Wrap_int,
        UTCPoolAllocator<8, _Tree_node<std::pair<unsigned const, long>, void *> > &,
        std::pair<unsigned const, long> *_Ptr,
        std::pair<unsigned, long> &&_Val)
{   // construct the value at _Ptr; never throws
    ::new (static_cast<void *>(_Ptr)) std::pair<unsigned const, long>(std::move(_Val));
}
}

// @ 0x100fc870 exact
// The rvalue _Buynode is only emitted through a use; inserting a value does it.
#pragma inline_depth(0)
std::pair<UIntLongMap::iterator, bool> UIntLongMapInsert(UIntLongMap *map,
        std::pair<unsigned, long> &&value)
{
    return map->insert(std::move(value));
}
#pragma inline_depth()
