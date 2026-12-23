// build: ltcg
// Library vector member from typeSysInterface.obj.
// The original c2.dll was built with exceptions off in the STL.
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <vector>

namespace std {
// Kept out of line: the original calls it from resize (through the inlined scalar overload).
template <>
__declspec(noinline)
void _Uninit_def_fill_n<unsigned int *, unsigned, UTCPoolAllocator<8, unsigned int>, unsigned int>(
    unsigned int *_First, unsigned _Count,
    _Wrap_alloc<UTCPoolAllocator<8, unsigned int> > &_Al, unsigned int *, _Nonscalar_ptr_iterator_tag)
{
    unsigned int *_Next = _First;
    for (; 0 < _Count; --_Count, ++_First)
        _Al.construct(_First);
}
}

// @ 0x1018e680 forced 0,2,3,4/1; frame align pad
template class std::vector<unsigned int, UTCPoolAllocator<8, unsigned int> >;
