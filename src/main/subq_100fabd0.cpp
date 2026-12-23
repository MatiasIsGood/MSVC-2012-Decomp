// build: ltcg
// @ 0x100fabd0 forced 0,2,3,4/1; frame align pad
// std::vector<MEMALLO *, UTCPoolAllocator<48, MEMALLO *> >::resize(unsigned int) from main.obj.
// The original c2.dll was built with exceptions off in the STL. Its resize calls go to the
// ICF-kept vector<unsigned int, UTCPoolAllocator<8, unsigned int> > COMDATs, so the body below
// spells them out through that instantiation (as in src/vect_cg/subq_101b1de0.cpp).
#include "pool.h"

struct MEMALLO;

namespace std {

struct _Iterator_base0 {
    };

struct _Nonscalar_ptr_iterator_tag {
    };

template<class _Alloc> struct _Wrap_alloc : public _Alloc {
    template<class _Ty> void construct(_Ty *_Ptr) { ::new ((void *)_Ptr) _Ty(); }
    };

template<class _FwdIt, class _Diff, class _Alloc, class _Valty>
void _Uninit_def_fill_n(_FwdIt, _Diff, _Wrap_alloc<_Alloc> &, _Valty *,
    _Nonscalar_ptr_iterator_tag);

// Kept out of line: the original calls it from resize.
template <>
__declspec(noinline)
void _Uninit_def_fill_n<unsigned int *, unsigned, UTCPoolAllocator<8, unsigned int>, unsigned int>(
    unsigned int *_First, unsigned _Count, _Wrap_alloc<UTCPoolAllocator<8, unsigned int> > &_Al,
    unsigned int *, _Nonscalar_ptr_iterator_tag)
    {
    unsigned int *_Next = _First;
    for (; 0 < _Count; --_Count, ++_First)
        _Al.construct(_First);
    }

template<class _Ty> struct _Simple_types {
    typedef _Ty value_type;
    typedef _Ty *pointer;
    typedef unsigned int size_type;
    };

template<class _Val_types> class _Vector_val {
public:
    typedef _Vector_val<_Val_types> _Myt;
    typedef typename _Val_types::value_type value_type;
    typedef typename _Val_types::pointer pointer;

    pointer _Myfirst;
    pointer _Mylast;
    pointer _Myend;
    };

template<class _Myvec> class _Vector_const_iterator : public _Iterator_base0 {
public:
    typedef _Vector_const_iterator<_Myvec> _Myiter;
    typedef typename _Myvec::pointer pointer;

    _Vector_const_iterator() : _Ptr(0) { }
    _Vector_const_iterator(pointer _Parg) : _Ptr(_Parg) { }

    __declspec(noinline) bool operator==(const _Myiter &) const;
    __declspec(noinline) bool operator!=(const _Myiter &) const;

    pointer _Ptr;
    };

template<class _Myvec>
bool _Vector_const_iterator<_Myvec>::operator==(const _Myiter &_Right) const
    {
    return (_Ptr == _Right._Ptr);
    }

template<class _Myvec>
bool _Vector_const_iterator<_Myvec>::operator!=(const _Myiter &_Right) const
    {
    return (!(*this == _Right));
    }

template<class _Myvec> class _Vector_iterator : public _Vector_const_iterator<_Myvec> {
public:
    typedef _Vector_iterator<_Myvec> _Myiter;
    typedef _Vector_const_iterator<_Myvec> _Mybase;
    typedef typename _Myvec::pointer pointer;

    _Vector_iterator() { }
    _Vector_iterator(pointer _Parg) : _Mybase(_Parg) { }

    _Myiter operator+(unsigned int _Off) const
        { return (_Myiter(this->_Ptr + _Off)); }
    _Myiter &operator++()
        { ++this->_Ptr; return (*this); }
    };

template<class _Ty, class _Alloc> class vector {
public:
    typedef _Vector_val<_Simple_types<_Ty> > _Myt;
    typedef _Vector_iterator<_Myt> iterator;
    typedef _Vector_const_iterator<_Myt> const_iterator;
    typedef _Ty *pointer;
    typedef _Alloc _Alty;
    typedef unsigned int size_type;

    iterator begin()
        { return (iterator(_Myfirst)); }

    iterator end()
        { return (iterator(_Mylast)); }

    iterator _Make_iter(const_iterator _Where)
        { return (iterator(_Where._Ptr)); }

    size_type size() const
        { return (_Mylast - _Myfirst); }

    _Alloc &_Getal()
        { return (_Alval); }

protected:
    void _Reserve(size_type);

public:
    iterator erase(const_iterator, const_iterator);

    void resize(size_type);

    pointer _Myfirst;
    pointer _Mylast;
    pointer _Myend;
    _Alloc _Alval;
    };

typedef vector<unsigned int, UTCPoolAllocator<8, unsigned int> > UintVec;

// Kept out of line: the original's cold erase is a call under this COMDAT name.
template <>
__declspec(noinline) UintVec::iterator UintVec::erase(UintVec::const_iterator _First_arg,
    UintVec::const_iterator _Last_arg)
    {
    if (_First_arg != _Last_arg)
        {
        iterator _First = _Make_iter(_First_arg);
        iterator _Last = _Make_iter(_Last_arg);
        pointer _Ptr = _Last._Ptr;
        for (; _First._Ptr != _Ptr; ++_First)
            *_First._Ptr = 0;
        }
    return (_Make_iter(_First_arg));
    }

template <>
void vector<MEMALLO *, UTCPoolAllocator<48, MEMALLO *> >::resize(size_type _Newsize)
    {
    if (_Newsize < size())
        ((UintVec *)this)->erase(((UintVec *)this)->begin() + _Newsize, ((UintVec *)this)->end());
    else if (size() < _Newsize)
        {
        _Alty _Alval(this->_Getal());
        _Reserve(_Newsize - size());
        _Uninit_def_fill_n<unsigned int *, unsigned, UTCPoolAllocator<8, unsigned int>, unsigned int>(
            (unsigned int *)_Mylast, _Newsize - size(),
            *(_Wrap_alloc<UTCPoolAllocator<8, unsigned int> > *)&_Alval, (unsigned int *)_Mylast,
            _Nonscalar_ptr_iterator_tag());
        this->_Mylast += _Newsize - size();
        }
    }

} // namespace std
