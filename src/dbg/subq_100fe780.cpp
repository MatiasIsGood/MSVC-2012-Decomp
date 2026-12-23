// @ 0x100fe780 forced 0,1,2,7/3,4,5,6
// std::vector<std::_List_unchecked_iterator<...>, std::_Wrap_alloc<UTCPoolAllocator<4, ...> > >::erase
// from dbg.obj.
//
// The original link folded identical COMDATs: the iterator comparisons in this erase carry the
// std::_String_const_iterator<char> names, its clear the vector<unsigned char> one and its move
// the std::_List_unchecked_iterator one. These minimal declarations give the same mangled names,
// and the tiny bodies stay calls as in the original; nothing here runs.
#include "pool.h"
#include <utility>

namespace std {

struct _Iterator_base0 {
    };

template<class _Ty> struct _Simple_types {
    typedef _Ty value_type;
    typedef _Ty *pointer;
    typedef unsigned int size_type;
    };

template<class _Ty> class _String_val {
public:
    typedef _Ty value_type;
    };

template<class _Myval> class _String_const_iterator : public _Iterator_base0 {
public:
    typedef _String_const_iterator<_Myval> _Myiter;
    typedef typename _Myval::value_type value_type;

    _String_const_iterator(value_type *_Ptrarg = 0) : _Ptr(_Ptrarg) { }

    __declspec(noinline) bool operator==(const _Myiter &) const;
    __declspec(noinline) bool operator!=(const _Myiter &) const;

    value_type *_Ptr;
    };

template<class _Myval>
bool _String_const_iterator<_Myval>::operator==(const _Myiter &_Right) const
    {   // the original link kept one body for the vector and the string iterators
    return (_Ptr == _Right._Ptr);
    }

template<class _Myval>
bool _String_const_iterator<_Myval>::operator!=(const _Myiter &_Right) const
    {   // the original link kept one body for the vector and the string iterators
    return (!(*this == _Right));
    }

template<class _Ty> struct _List_simple_types {
    typedef _Ty value_type;
    };

template<class _Ty> class _List_val {
public:
    typedef _Ty value_type;
    };

template<class _Iter> class _List_unchecked_const_iterator : public _Iterator_base0 {
public:
    typedef _List_unchecked_const_iterator<_Iter> _Myiter;
    typedef typename _Iter::value_type value_type;

    _List_unchecked_const_iterator(value_type *_Ptrarg = 0) : _Ptr(_Ptrarg) { }

    __declspec(noinline) bool operator==(const _Myiter &) const;
    __declspec(noinline) bool operator!=(const _Myiter &) const;

    value_type *_Ptr;
    };

template<class _Iter>
bool _List_unchecked_const_iterator<_Iter>::operator==(const _Myiter &_Right) const
    {
    return (_Ptr == _Right._Ptr);
    }

template<class _Iter>
bool _List_unchecked_const_iterator<_Iter>::operator!=(const _Myiter &_Right) const
    {
    return (!(*this == _Right));
    }

template<class _Iter> class _List_unchecked_iterator
    : public _List_unchecked_const_iterator<_Iter> {
public:
    typedef _List_unchecked_iterator<_Iter> _Myiter;
    typedef _List_unchecked_const_iterator<_Iter> _Mybase;

    _List_unchecked_iterator(typename _Mybase::value_type *_Ptrarg = 0)
        : _Mybase(_Ptrarg) { }
    };

template<class _Alloc> struct _Wrap_alloc : public _Alloc {
public:
    typedef _Alloc _Mybase;

    _Wrap_alloc(const _Alloc &_Al = _Alloc()) : _Alloc(_Al) { }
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

    __forceinline bool operator==(const _Myiter &_Right) const
        {   // folded with _Folded::operator== in the original link
        return ((const _Folded &)*this == (const _Folded &)_Right);
        }

    __forceinline bool operator!=(const _Myiter &_Right) const
        {   // folded with _Folded::operator!= in the original link
        return ((const _Folded &)*this != (const _Folded &)_Right);
        }

    typedef _String_const_iterator<_String_val<_Simple_types<char> > > _Folded;

    pointer _Ptr;
    };

template<class _Myvec> class _Vector_iterator : public _Vector_const_iterator<_Myvec> {
public:
    typedef _Vector_iterator<_Myvec> _Myiter;
    typedef _Vector_const_iterator<_Myvec> _Mybase;
    typedef typename _Myvec::pointer pointer;

    _Vector_iterator() { }
    _Vector_iterator(pointer _Parg) : _Mybase(_Parg) { }
    };

struct _Nonscalar_ptr_iterator_tag {
    };

template<class _InIt, class _OutIt>
_OutIt _Move(_InIt, _InIt, _OutIt, _Nonscalar_ptr_iterator_tag);

template<class _Iter>
_Nonscalar_ptr_iterator_tag _Iter_cat(const _Iter &)
    {   // the tag is an uninitialized local, so no store is made for it
    _Nonscalar_ptr_iterator_tag _Cat;
    return (_Cat);
    }

template<class _InIt, class _OutIt>
_OutIt _Move(_InIt _First, _InIt _Last, _OutIt _Dest)
    {   // move [_First, _Last) to [_Dest, ...)
    return (_Move(_First, _Last, _Dest, _Iter_cat(_First)));
    }

template<class _InIt, class _OutIt>
__declspec(noinline) _OutIt _Move(_InIt _First, _InIt _Last, _OutIt _Dest,
    _Nonscalar_ptr_iterator_tag)
    {   // move [_First, _Last) to [_Dest, ...), scalar pointers
    for (; _First != _Last; ++_Dest, ++_First)
        *_Dest = *_First;
    return (_Dest);
    }

template<class _Ty, class _Alloc> class vector {
public:
    typedef _Vector_val<_Simple_types<_Ty> > _Myt;
    typedef _Vector_iterator<_Myt> iterator;
    typedef _Vector_const_iterator<_Myt> const_iterator;
    typedef _Ty *pointer;

    iterator begin()
        { return (iterator(_Myfirst)); }

    iterator end()
        { return (iterator(_Mylast)); }

    iterator _Make_iter(const_iterator _Where)
        { return (iterator(_Where._Ptr)); }

    void clear();

    iterator erase(const_iterator _First_arg, const_iterator _Last_arg);

    pointer _Myfirst;
    pointer _Mylast;
    pointer _Myend;
    };

typedef _List_unchecked_iterator<_List_val<_List_simple_types<std::pair<char const * const, unsigned int> > > > BucketIter;
typedef vector<BucketIter, _Wrap_alloc<UTCPoolAllocator<4, BucketIter> > > BucketVec;
typedef vector<unsigned char, UTCPoolAllocator<8, unsigned char> > Vuc8;

template<>
__declspec(noinline) void Vuc8::clear()
    {   // the body the original link kept for both clear COMDATs
    _Mylast = _Myfirst;
    }

template<>
__declspec(noinline) BucketVec::iterator BucketVec::erase(BucketVec::const_iterator _First_arg, BucketVec::const_iterator _Last_arg)
    {   // erase [_First, _Last)
    if (_First_arg == begin() && _Last_arg == end())
        ((Vuc8 *)this)->clear();
    else if (_First_arg != _Last_arg)
        {   // clear partial
        iterator _First = _Make_iter(_First_arg);
        iterator _Last = _Make_iter(_Last_arg);

        if (_First != _Last)
            {   // worth doing, copy down over hole
            pointer _Ptr = _Move(_Last._Ptr, this->_Mylast, _First._Ptr);
            this->_Mylast = _Ptr;
            }
        }
    return (_Make_iter(_First_arg));
    }

} // namespace std

void UseErase(std::BucketVec *v, std::BucketVec::const_iterator _First, std::BucketVec::const_iterator _Last)
    {   // odr-use the erase specialization so the COMDAT is emitted
    std::BucketVec::iterator (std::BucketVec::*_Erase)(std::BucketVec::const_iterator, std::BucketVec::const_iterator) = &std::BucketVec::erase;
    (v->*_Erase)(_First, _Last);
    }
