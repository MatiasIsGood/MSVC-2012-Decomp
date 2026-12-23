// build: ltcg
// @ 0x100fe7f0 forced 0,1,3/2
// std::_Uninit_move (nonscalar tag) for UTCPoolAllocator<8, unsigned int> from dbg.obj.
// The construct it calls is std::allocator<unsigned int>::construct (the pool
// allocator inherits it) and does not read `this`, so the original leaves ecx as
// it finds it. The profile moved the loop body to the cold area.
#include <new>

namespace std {

struct _Nonscalar_ptr_iterator_tag {};

template<class _Ty>
class allocator {
public:
    __declspec(noinline) void construct(_Ty *_Ptr, const _Ty &_Val)
    {
        ::new ((void *)_Ptr) _Ty(_Val);
    }
};

template<class _Alloc>
struct _Wrap_alloc : public _Alloc {};

}

template<int Pool, class T>
class UTCPoolAllocator : public std::allocator<T> {};

namespace std {

template<class _InIt, class _FwdIt, class _Alloc, class _Valty>
_FwdIt _Uninit_move(_InIt _First, _InIt _Last, _FwdIt _Dest,
    _Wrap_alloc<_Alloc> &_Al, _Valty *, _Nonscalar_ptr_iterator_tag)
{
    for (; _First != _Last; ++_Dest, ++_First)
        _Al.construct(_Dest, (_Valty &&)*_First);
    return _Dest;
}

} // namespace std

template unsigned int *std::_Uninit_move<unsigned int *, unsigned int *,
    UTCPoolAllocator<8, unsigned int>, unsigned int>(
    unsigned int *, unsigned int *, unsigned int *,
    std::_Wrap_alloc<UTCPoolAllocator<8, unsigned int> > &, unsigned int *,
    std::_Nonscalar_ptr_iterator_tag);
