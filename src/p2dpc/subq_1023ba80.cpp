// build: ltcg
// The original c2.dll was built with exceptions off in the STL.
#define _HAS_EXCEPTIONS 0
#include <vector>

namespace std {
// Element of the loop-value vector (loops.h): 8 bytes, trivially copyable.
struct _Loop_vals_t {
    int field_0;
    int field_4;
};

// Kept out of line: the original calls it from resize.
template <>
__declspec(noinline)
void _Uninit_def_fill_n<_Loop_vals_t *, unsigned, allocator<_Loop_vals_t>, _Loop_vals_t>(
    _Loop_vals_t *_First, unsigned _Count,
    _Wrap_alloc<allocator<_Loop_vals_t> > &_Al, _Loop_vals_t *, _Nonscalar_ptr_iterator_tag)
{
    _Loop_vals_t *_Next = _First;
    for (; 0 < _Count; --_Count, ++_First)
        _Al.construct(_First);
}
}

// @ 0x1023ba80 exact
template class std::vector<std::_Loop_vals_t, std::allocator<std::_Loop_vals_t> >;
