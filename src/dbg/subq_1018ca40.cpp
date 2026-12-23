// build: ltcg
// @ 0x1018ca40 forced 0,1,3/2
// std::_Uninit_move for vector<tagLocalIdAndGlobalIdPair, UTCPoolAllocator<8, ...> > from dbg.obj.
// The std pieces are hand-declared so the allocator's construct stays out of line.
#include <new>
#include <utility>

namespace CodeViewInfo {
struct tagLocalIdAndGlobalIdPair {
    unsigned localId;
    unsigned globalId;
};
} // namespace CodeViewInfo

namespace std {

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

template CodeViewInfo::tagLocalIdAndGlobalIdPair *
_Uninit_move<CodeViewInfo::tagLocalIdAndGlobalIdPair *, CodeViewInfo::tagLocalIdAndGlobalIdPair *,
    UTCPoolAllocator<8, CodeViewInfo::tagLocalIdAndGlobalIdPair>, CodeViewInfo::tagLocalIdAndGlobalIdPair>(
    CodeViewInfo::tagLocalIdAndGlobalIdPair *, CodeViewInfo::tagLocalIdAndGlobalIdPair *,
    CodeViewInfo::tagLocalIdAndGlobalIdPair *,
    _Wrap_alloc<UTCPoolAllocator<8, CodeViewInfo::tagLocalIdAndGlobalIdPair> > &,
    CodeViewInfo::tagLocalIdAndGlobalIdPair *, _Nonscalar_ptr_iterator_tag);

}
