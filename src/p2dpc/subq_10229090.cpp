// @ 0x10229090 exact
// std::_Uninit_copy<_Tgt_state_t<const char *>::_Grp_t *, ...> from p2dpc.obj.
// The original's element-construct call resolves to
// UTCPoolAllocatorBase<TypeSystem::OriginalTR>::construct (ICF-merged with
// std::allocator<_Grp_t>::construct in the original DLL), so the copy loop
// calls that symbol.
// build: ltcg
namespace std {

template <class _BidIt> class _Tgt_state_t {
public:
    struct _Grp_t {
        _BidIt _Begin;
        _BidIt _End;
    };
};

template <class _Alloc> struct _Wrap_alloc;

template <class _Ty> class allocator;

struct _Nonscalar_ptr_iterator_tag {};

template <class _InIt, class _FwdIt, class _Alloc>
_FwdIt _Uninit_copy(_InIt _First, _InIt _Last, _FwdIt _Dest,
    _Wrap_alloc<_Alloc> &_Al, _Nonscalar_ptr_iterator_tag);

}

namespace TypeSystem {
struct OriginalTR {
    int field_0;
    int field_4;
};
}

inline void *operator new(unsigned, void *p)
{
    return p;
}

template <class T> class UTCPoolAllocatorBase {
public:
    void construct(T *const p, const T &value) const;
};

template <class T> void UTCPoolAllocatorBase<T>::construct(T *const p, const T &value) const
{
    new (p) T(value);
}

namespace std {

#pragma inline_depth(0)
template <class _InIt, class _FwdIt, class _Alloc>
_FwdIt _Uninit_copy(_InIt _First, _InIt _Last, _FwdIt _Dest,
    _Wrap_alloc<_Alloc> &, _Nonscalar_ptr_iterator_tag)
{    // copy [_First, _Last) to raw _Dest
    for (; _First != _Last; ++_Dest, ++_First)
        UTCPoolAllocatorBase<TypeSystem::OriginalTR>().construct(
            (TypeSystem::OriginalTR *)_Dest,
            *(const TypeSystem::OriginalTR *)_First);
    return (_Dest);
}

}

template std::_Tgt_state_t<const char *>::_Grp_t *
std::_Uninit_copy(std::_Tgt_state_t<const char *>::_Grp_t *,
    std::_Tgt_state_t<const char *>::_Grp_t *,
    std::_Tgt_state_t<const char *>::_Grp_t *,
    std::_Wrap_alloc<std::allocator<std::_Tgt_state_t<const char *>::_Grp_t> > &,
    std::_Nonscalar_ptr_iterator_tag);
