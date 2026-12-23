// build: ltcg
// @ 0x102290c0 forced counts entry=1000 bi@9.0=0:0:0 fill; speed off
// std::_Uninit_copy for string iterators into raw char (p2dpc.obj). The library
// pieces are hand-declared so operator!= and allocator::construct stay out of line.
#include <new>
#include <utility>

namespace std {

struct _Nonscalar_ptr_iterator_tag {};

template<class _Ty> struct _Simple_types {
    typedef _Ty value_type;
};

template<class _Ty> class _String_val {
public:
    typedef typename _Ty::value_type value_type;
};

template<class _Val> class _String_const_iterator {
public:
    typedef _String_const_iterator<_Val> _Myiter;
    typedef typename _Val::value_type value_type;
    _String_const_iterator() : _Ptr(0) {}
    _String_const_iterator(char *_P) : _Ptr(_P) {}
    _String_const_iterator(const _Myiter &_Right) : _Ptr(_Right._Ptr) {}   // nontrivial: passed in memory
    __forceinline char &operator*() const { return *this->_Ptr; }
    __forceinline _Myiter &operator++() { ++this->_Ptr; return *this; }
    __declspec(noinline) bool operator!=(const _Myiter &_Right) const { return _Ptr != _Right._Ptr; }
    char *_Ptr;
};

template<class _Val> class _String_iterator : public _String_const_iterator<_Val> {
public:
    _String_iterator() {}
    _String_iterator(char *_P) : _String_const_iterator<_Val>(_P) {}
};

template<class _Ty> class allocator {
public:
    typedef _Ty value_type;
    allocator() {}
    template<class _Uty> allocator(const allocator<_Uty> &) {}
    void construct(_Ty *, const _Ty &);
    template<class _Uty, class _T0>
    __declspec(noinline) void construct(_Uty *_Ptr, _T0 &&_Arg0)
        { ::new ((void *)_Ptr) _Uty(std::forward<_T0>(_Arg0)); }
};

template<class _Alloc> struct _Wrap_alloc {
public:
    template<class _Ty, class _T0>
    __forceinline void construct(_Ty *_Ptr, _T0 &&_Arg0)
        { _Myalloc.construct(_Ptr, static_cast<_T0 &&>(_Arg0)); }
    _Alloc _Myalloc;
};

template<class _InIt, class _FwdIt, class _Alloc>
_FwdIt _Uninit_copy(_InIt _First, _InIt _Last, _FwdIt _Dest,
    _Wrap_alloc<_Alloc> &_Al, _Nonscalar_ptr_iterator_tag)
{
    for (; _First != _Last; ++_Dest, ++_First)
        _Al.construct(_Dest, *_First);
    return _Dest;
}

typedef _String_iterator<_String_val<_Simple_types<char> > > _String_iterator_char;

template char *_Uninit_copy<_String_iterator_char, char *, allocator<char> >(
    _String_iterator_char, _String_iterator_char, char *,
    _Wrap_alloc<allocator<char> > &, _Nonscalar_ptr_iterator_tag);

}
