// build: /EHs-c-
// @ 0x1018ca60 forced 0,1,5/2,3,4
// std::_Uninit_move (nonscalar tag) for vector<unsigned long, UTCPoolAllocator<4, unsigned long> >
// elements from dbg.obj. The pool allocator's construct has a null check and is
// inlined here, so the loop body is the vector move ctor call.
#include <new>
#include <utility>

namespace std {

struct _Nonscalar_ptr_iterator_tag {};

template <class T> class allocator;

template <class T, class A> class vector {
public:
    T *_Myfirst;
    T *_Mylast;
    T *_Myend;
    vector(vector &&_Right);
};

template <class _Alloc>
struct _Wrap_alloc : public _Alloc {};

} // namespace std

template <int Pool, class T>
class UTCPoolAllocator {
public:
    template <class U>
    void construct(T *const p, U &&value) const
    {
        if (p != 0)
            ::new ((void *)p) T(std::forward<U>(value));
    }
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

} // namespace std

typedef std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > PoolVector;

template PoolVector *std::_Uninit_move<PoolVector *, PoolVector *, UTCPoolAllocator<4, PoolVector>, PoolVector>(
    PoolVector *, PoolVector *, PoolVector *, std::_Wrap_alloc<UTCPoolAllocator<4, PoolVector> > &, PoolVector *,
    std::_Nonscalar_ptr_iterator_tag);
