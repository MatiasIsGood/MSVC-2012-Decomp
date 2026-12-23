// build: ltcg /EHs-c-
// std::_Uninit_copy for _Vector_const_iterator<_Grp_t<_Tgt_state_t<const char *> *> >
// from p2dpc.obj. The std pieces are hand-declared so the vector iterator's
// operator!= and the allocator's construct stay out of line, as in the original.
namespace std {

template <class _BidIt> class _Tgt_state_t {
public:
    struct _Grp_t {
        _BidIt _Begin;
        _BidIt _End;
    };
};

template <class _Ty> struct _Simple_types {
    typedef _Ty value_type;
    typedef _Ty *pointer;
};

template <class _Val> class _Vector_val {
public:
    typedef typename _Val::value_type value_type;
};

template <class _Iter> class _Vector_const_iterator {
public:
    typedef typename _Iter::value_type value_type;

    _Vector_const_iterator(value_type *_Ptr) : _Ptr(_Ptr) {}
    _Vector_const_iterator(const _Vector_const_iterator &_Right) : _Ptr(_Right._Ptr) {} // nontrivial: passed in memory
    __forceinline _Vector_const_iterator &operator++() { ++_Ptr; return *this; }
    __forceinline value_type &operator*() const { return *_Ptr; }
    __declspec(noinline) bool operator!=(const _Vector_const_iterator &_Right) const { return _Ptr != _Right._Ptr; }
private:
    value_type *_Ptr;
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
    __declspec(noinline) void construct(T *const p, const T &value) const;
    void destroy(T *const p) const { p->~T(); }
};

template <class T> void UTCPoolAllocatorBase<T>::construct(T *const p, const T &value) const
{
    new (p) T(value);
}

namespace std {

template <class _InIt, class _FwdIt, class _Alloc>
_FwdIt _Uninit_copy(_InIt _First, _InIt _Last, _FwdIt _Dest,
    _Wrap_alloc<_Alloc> &_Al, _Nonscalar_ptr_iterator_tag)
{    // copy [_First, _Last) to raw _Dest
    for (;;) {
        if (!(_First != _Last))
            break;
        UTCPoolAllocatorBase<TypeSystem::OriginalTR>().construct(
            (TypeSystem::OriginalTR *)_Dest,
            (const TypeSystem::OriginalTR &)*_First);
        ++_Dest;
        ++_First;
    }
    return (_Dest);
}

}

template std::_Tgt_state_t<const char *>::_Grp_t *
std::_Uninit_copy(std::_Vector_const_iterator<
        std::_Vector_val<std::_Simple_types<std::_Tgt_state_t<const char *>::_Grp_t> > >,
    std::_Vector_const_iterator<
        std::_Vector_val<std::_Simple_types<std::_Tgt_state_t<const char *>::_Grp_t> > >,
    std::_Tgt_state_t<const char *>::_Grp_t *,
    std::_Wrap_alloc<std::allocator<std::_Tgt_state_t<const char *>::_Grp_t> > &,
    std::_Nonscalar_ptr_iterator_tag);

// @ 0x10229130 forced 0,1,3,2; counts entry=1000 bi@5.0=0:0:0 fill; speed off
