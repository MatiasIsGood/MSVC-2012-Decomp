// Library container member from ReachingName.obj.
// _Hash<_Umap_traits<unsigned int, unsigned int, ...> >::_End(unsigned int),
// hand-declared because the original keeps the list iterator's operator==
// out of line while the VC11 header would inline it.
#include "pool.h"
#include <utility>

namespace std {

struct _Iterator_base0 {};

template<class T> struct hash;
template<class T> struct equal_to;

template<class K, class H, class Eq> class _Uhash_compare {};

template<class K, class T, class H, class A, bool Multi> class _Umap_traits {
public:
    typedef K key_type;
    typedef T mapped_type;
};

template<class _Ty> struct _List_simple_types {
    typedef _Ty value_type;
};

template<class _Val_types> class _List_val {
public:
    typedef typename _Val_types::value_type value_type;
    struct _Node {
        _Node *_Next;
        _Node *_Prev;
        value_type _Myval;
    };
    typedef _Node *_Nodeptr;
    _Nodeptr _Myhead;
    unsigned _Mysize;
};

template<class _Mylist, class _Base> class _List_unchecked_const_iterator {
public:
    typedef _List_unchecked_const_iterator<_Mylist, _Base> _Myiter;
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    __declspec(noinline) bool operator==(const _Myiter &_Right) const
    {
        return (_Ptr == _Right._Ptr);
    }
    _Myiter &operator++()
    {
        _Ptr = _Ptr->_Next;
        return (*this);
    }
    _Nodeptr _Ptr;
};

template<class _Mylist> class _List_unchecked_iterator
    : public _List_unchecked_const_iterator<_Mylist, _Iterator_base0> {
public:
    typedef _List_unchecked_iterator<_Mylist> _Myiter;
    typedef _List_unchecked_const_iterator<_Mylist, _Iterator_base0> _Mybase;
    _List_unchecked_iterator() {}
    _List_unchecked_iterator(typename _Mylist::_Nodeptr _P) { this->_Ptr = _P; }
    _List_unchecked_iterator(const _Mybase &_Right) : _Mybase(_Right) {}
};

template<class _Traits> class _Hash {
public:
    typedef typename _Traits::key_type key_type;
    typedef typename _Traits::mapped_type mapped_type;
    typedef pair<const key_type, mapped_type> value_type;
    typedef unsigned int size_type;
    typedef _List_val<_List_simple_types<value_type> > _List_val_type;
    typedef _List_unchecked_const_iterator<_List_val_type, _Iterator_base0> _Unchecked_const_iterator;
    typedef _List_unchecked_iterator<_List_val_type> _Unchecked_iterator;

    struct _Vec_type {
        _Unchecked_const_iterator *_Myfirst;
        _Unchecked_const_iterator *_Mylast;
        _Unchecked_const_iterator *_Myend;
        _Unchecked_const_iterator &operator[](size_type _Pos)
        {
            return (_Myfirst[_Pos]);
        }
    };

    _Unchecked_iterator _Unchecked_end()
    {
        return (_Unchecked_iterator(_List._Myhead));
    }
    _Unchecked_const_iterator &_Vec_lo(size_type _Bucket)
    {
        return (_Vec[2 * _Bucket]);
    }
    _Unchecked_const_iterator &_Vec_hi(size_type _Bucket)
    {
        return (_Vec[2 * _Bucket + 1]);
    }

protected:
    _Unchecked_iterator _End(size_type _Bucket)
    {
        if (_Vec[2 * _Bucket] == _Unchecked_end())
            return (_Unchecked_end());
        _Unchecked_const_iterator _Ans = _Vec[2 * _Bucket + 1];
        return (++_Ans);
    }

public:
    _List_val_type _List;
    _Vec_type _Vec;
};

} // namespace std

typedef std::_Umap_traits<unsigned int, unsigned int,
    std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
    UTCPoolAllocator<35, std::pair<unsigned int, unsigned int> >, false> UIntUIntTraits;

// @ 0x101e1bb0 exact
template class std::_Hash<UIntUIntTraits>;
