// build: ltcg
// @ 0x102291b0 exact
// std::_Uninit_move (nonscalar tag) for vector<_Loop_vals_t> growth in p2dpc.obj,
// where _Loop_vals_t is the regex engine's loop-administration record.
// The std pieces are hand-declared so the allocator's construct stays a call;
// the LTCG link then drops the unused allocator (`this`) argument of the call.
#include <new>

namespace std {

struct _Loop_vals_t {
    int _Loop_idx;
    void *_Loop_iter;
};

struct _Nonscalar_ptr_iterator_tag {};

template<class _Ty>
class allocator {
public:
    template<class _Objty, class _Valty>
    __declspec(noinline) void construct(_Objty *_Ptr, _Valty &&_Val)
    {
        ::new ((void *)_Ptr) _Objty((_Objty &&)_Val);
    }
};

template<class _Alloc>
struct _Wrap_alloc : public _Alloc {
    template<class _Objty, class _Valty>
    void construct(_Objty *_Ptr, _Valty &&_Val)
    {
        _Alloc::construct(_Ptr, (_Valty &&)_Val);
    }
};

template<class _InIt, class _FwdIt, class _Alloc, class _Valty>
_FwdIt _Uninit_move(_InIt _First, _InIt _Last, _FwdIt _Dest,
    _Wrap_alloc<_Alloc> &_Al, _Valty *, _Nonscalar_ptr_iterator_tag)
{
    _FwdIt _Next = _Dest;
    for (; _First != _Last; ++_Dest, ++_First)
        _Al.construct(_Dest, (_Valty &&)*_First);
    return _Dest;
}

} // namespace std

template std::_Loop_vals_t *std::_Uninit_move<std::_Loop_vals_t *, std::_Loop_vals_t *,
    std::allocator<std::_Loop_vals_t>, std::_Loop_vals_t>(
    std::_Loop_vals_t *, std::_Loop_vals_t *, std::_Loop_vals_t *,
    std::_Wrap_alloc<std::allocator<std::_Loop_vals_t> > &, std::_Loop_vals_t *,
    std::_Nonscalar_ptr_iterator_tag);
