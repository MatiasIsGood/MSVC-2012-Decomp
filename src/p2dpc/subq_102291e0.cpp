// build: ltcg
// @ 0x102291e0 exact
// std::_Uninit_move for sub_match<const char *> with UTCPoolAllocator<8, sub_match>, from p2dpc.obj.
// The library pieces are hand-declared so the allocator's construct stays out of line.
#include <new>
#include <utility>

namespace std {

template <class _BidIt> class sub_match {
public:
    _BidIt first;
    _BidIt second;
    bool matched;
};

struct _Nonscalar_ptr_iterator_tag {};

template <class _Alloc> struct _Wrap_alloc {
    template <class _Ty, class _T0>
    void construct(_Ty *_Ptr, _T0 &&_Arg0)
    {
        _Myalloc.construct(_Ptr, std::forward<_T0>(_Arg0));
    }
    _Alloc _Myalloc;
};

}

template <class T> class UTCPoolAllocatorBase {
public:
    template <class U> __declspec(noinline) void construct(T *const p, U &&value) const;
};

template <class T> template <class U>
void UTCPoolAllocatorBase<T>::construct(T *const p, U &&value) const
{
    ::new ((void *)p) T(std::forward<U>(value));
}

template <int Pool, class T> class UTCPoolAllocator : public UTCPoolAllocatorBase<T> {
public:
    typedef T value_type;
    typedef T *pointer;
    UTCPoolAllocator() {}
};

namespace std {

template <class _InIt, class _FwdIt, class _Alloc, class _Valty>
_FwdIt _Uninit_move(_InIt _First, _InIt _Last, _FwdIt _Dest,
    _Wrap_alloc<_Alloc> &_Al, _Valty *, _Nonscalar_ptr_iterator_tag)
{
    for (; _First != _Last; ++_Dest, ++_First)
        _Al.construct(_Dest, (_Valty &&)*_First);
    return _Dest;
}

template sub_match<const char *> *_Uninit_move<sub_match<const char *> *, sub_match<const char *> *,
    UTCPoolAllocator<8, sub_match<const char *> >, sub_match<const char *> >(
    sub_match<const char *> *, sub_match<const char *> *, sub_match<const char *> *,
    _Wrap_alloc<UTCPoolAllocator<8, sub_match<const char *> > > &, sub_match<const char *> *,
    _Nonscalar_ptr_iterator_tag);

}
