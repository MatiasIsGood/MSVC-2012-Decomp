// build: ltcg
// @ 0x1023c850 exact
// Library map member from dpcdbg.obj.
#include "pool.h"
#include <map>
#include <utility>

typedef std::map<unsigned int, unsigned int, std::less<unsigned int>,
                 UTCPoolAllocator<0, std::pair<unsigned int, unsigned int> > > UIntMap;

namespace std {
template<>
__declspec(noinline) void _Alloc_construct::_Fn<
    UTCPoolAllocator<0, _Tree_node<std::pair<unsigned int const, unsigned int>, void *> >,
    std::pair<unsigned int const, unsigned int>,
    std::pair<unsigned int, unsigned int> >(
        _Wrap_int,
        UTCPoolAllocator<0, _Tree_node<std::pair<unsigned int const, unsigned int>, void *> > &,
        std::pair<unsigned int const, unsigned int> *_Ptr,
        std::pair<unsigned int, unsigned int> &&_Val)
{   // construct the value at _Ptr; never throws
    ::new (static_cast<void *>(_Ptr)) std::pair<unsigned int const, unsigned int>(std::move(_Val));
}
}

template class std::map<unsigned int, unsigned int, std::less<unsigned int>,
                        UTCPoolAllocator<0, std::pair<unsigned int, unsigned int> > >;
