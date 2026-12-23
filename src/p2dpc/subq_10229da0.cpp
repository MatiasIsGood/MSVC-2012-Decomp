// build: ltcg
// @ 0x10229da0 exact
// std::vector<std::_Tgt_state_t<const char *>::_Grp_t, std::allocator<...> >::vector(const vector&)
// from p2dpc.obj. Hand-declared std pieces so _Buy and _Uninit_copy stay calls.
#include <new>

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
    _Vector_const_iterator &operator++() { ++_Ptr; return *this; }
    value_type &operator*() const { return *_Ptr; }
    bool operator!=(const _Vector_const_iterator &_Right) const { return _Ptr != _Right._Ptr; }
private:
    value_type *_Ptr;
};

template <class _Ty> class allocator {};

template <class _Alloc> struct _Wrap_alloc {
    _Alloc _Al;
    template <class _Objty>
    void construct(_Objty *_Ptr, const _Objty &_Val) { ::new ((void *)_Ptr) _Objty(_Val); }
};

struct _Nonscalar_ptr_iterator_tag {};

template <class _Ty, class _Alloc> class vector {
public:
    typedef unsigned size_type;
    vector(const vector &_Right);
    size_type size() const { return _Mylast - _Myfirst; }
    _Vector_const_iterator<_Vector_val<_Simple_types<_Ty> > > begin() const
    {
        return _Vector_const_iterator<_Vector_val<_Simple_types<_Ty> > >(_Myfirst);
    }
    _Vector_const_iterator<_Vector_val<_Simple_types<_Ty> > > end() const
    {
        return _Vector_const_iterator<_Vector_val<_Simple_types<_Ty> > >(_Mylast);
    }
protected:
    bool _Buy(size_type _Capacity);
    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
    _Wrap_alloc<_Alloc> _Alval;
    _Wrap_alloc<_Alloc> &_Getal() { return _Alval; }
};

template <class _InIt, class _FwdIt, class _Alloc>
__declspec(noinline)
_FwdIt _Uninit_copy(_InIt _First, _InIt _Last, _FwdIt _Dest,
    _Wrap_alloc<_Alloc> &_Al, _Nonscalar_ptr_iterator_tag)
{
    for (; _First != _Last; ++_Dest, ++_First)
        _Al.construct(_Dest, *_First);
    return _Dest;
}

template <class _Iter1, class _Iter2>
_Nonscalar_ptr_iterator_tag _Ptr_cat(_Iter1 &, _Iter2 &)
{
    _Nonscalar_ptr_iterator_tag _Cat;
    return _Cat;
}

} // namespace std

template <class _Ty, class _Alloc>
std::vector<_Ty, _Alloc>::vector(const std::vector<_Ty, _Alloc> &_Right)
{
    _Myfirst = 0;
    _Mylast = 0;
    _Myend = 0;
    if (_Buy(_Right.size()))
    {
        _Vector_const_iterator<_Vector_val<_Simple_types<_Ty> > > _First = _Right.begin();
        _Vector_const_iterator<_Vector_val<_Simple_types<_Ty> > > _Last = _Right.end();
        _Mylast = _Uninit_copy(_First, _Last, _Myfirst, _Getal(), _Ptr_cat(_First, _Myfirst));
    }
}

template class std::vector<std::_Tgt_state_t<const char *>::_Grp_t,
    std::allocator<std::_Tgt_state_t<const char *>::_Grp_t> >;
