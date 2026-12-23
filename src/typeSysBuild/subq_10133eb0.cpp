// Library hash member from typeSysBuild.obj:
// std::_Hash<std::_Umap_traits<unsigned long, std::pair<tagMOD *, tagSYMBOL *>,
//     std::_Uhash_compare<unsigned long, std::hash<unsigned long>, std::equal_to<unsigned long> >,
//     UTCPoolAllocator<34, std::pair<unsigned long, std::pair<tagMOD *, tagSYMBOL *> > >, true> >::_Reinsert
//
// Hand-declared like subq_1012fc50.cpp: the original link folded the iterator comparisons
// into identical bodies of other iterator instantiations, so the base chain carries those
// names: == is _String_const_iterator<_String_val<_Simple_types<char>>>, and through it
// != is _Vector_const_iterator<_Vector_val<_Simple_types<tagRICHTYPE *>>>.
#include "pool.h"

struct tagMOD;
struct tagSYMBOL;
struct tagRICHTYPE;

namespace std {

template<class _Ty> struct _Simple_types {
    typedef _Ty value_type;
    };

template<class _Myvec> class _Vector_val {
    };

template<class _Myvec> class _Vector_const_iterator {
public:
    typedef _Vector_const_iterator<_Myvec> _Myiter;

    __declspec(noinline) bool operator!=(const _Myiter &) const;

    void *_Ptr;
    };

template<class _Myvec>
bool _Vector_const_iterator<_Myvec>::operator!=(const _Myiter &_Right) const
    {   // one body was kept for several iterator types by the original link
    return (_Ptr != _Right._Ptr);
    }

template<class _Ty> class _String_val {
public:
    typedef _Ty value_type;
    };

template<class _Myval> class _String_const_iterator
    : public _Vector_const_iterator<_Vector_val<_Simple_types<tagRICHTYPE *> > > {
public:
    typedef _String_const_iterator<_Myval> _Myiter;

    __declspec(noinline) bool operator==(const _Myiter &) const;
    };

template<class _Myval>
bool _String_const_iterator<_Myval>::operator==(const _Myiter &_Right) const
    {   // one body was kept for several iterator types by the original link
    return (this->_Ptr == _Right._Ptr);
    }

template<class _Ty> struct _List_simple_types {
    typedef _Ty value_type;
    };

template<class _Ty> struct _List_node {
    _List_node *_Next;
    _List_node *_Prev;
    _Ty _Myval;
    };

template<class _Ty> class _List_val {
public:
    typedef typename _Ty::value_type value_type;
    typedef _List_node<value_type> *_Nodeptr;
    _Nodeptr _Myhead;                           // the list node before begin(), its end()
    unsigned int _Mysize;
    };

template<class _Mylist>
class _List_unchecked_iterator
    : public _String_const_iterator<_String_val<_Simple_types<char> > > {
public:
    typedef _List_unchecked_iterator<_Mylist> _Myiter;
    typedef _String_const_iterator<_String_val<_Simple_types<char> > > _Mybase;
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    typedef typename _Mylist::value_type &reference;

    _List_unchecked_iterator() { }
    _List_unchecked_iterator(_Nodeptr _Pnode, const _Mylist *)
        { _Mybase::_Ptr = _Pnode; }              // unchecked iterators do not adopt the list

    reference operator*() const
        { return (((_Nodeptr)_Mybase::_Ptr)->_Myval); }

    _Myiter &operator--()
        { _Mybase::_Ptr = ((_Nodeptr)_Mybase::_Ptr)->_Prev; return (*this); }
    };

template<class _Mylist> class _List_iterator {
public:
    _List_iterator() { }
    void *_Ptr;
    };

template<class _Kty, class _Hasher, class _Keyeq> class _Uhash_compare {
    };

template<class _Kty, class _Ty, class _Hasher, class _Alloc, bool _Multi> class _Umap_traits {
public:
    typedef _Kty key_type;
    typedef pair<const _Kty, _Ty> value_type;
    };

template<class _Traits> class _Hash {
public:
    typedef typename _Traits::key_type key_type;
    typedef typename _Traits::value_type value_type;
    typedef _List_val<_List_simple_types<value_type> > _Mylist;
    typedef _List_unchecked_iterator<_Mylist> _Unchecked_iterator;
    typedef _List_iterator<_Mylist> iterator;
    typedef pair<iterator, bool> _Pairib;

protected:
    _Unchecked_iterator _Unchecked_begin()
        { return (_Unchecked_iterator(_List._Myhead->_Next, &_List)); }

    _Unchecked_iterator _Unchecked_end()
        { return (_Unchecked_iterator(_List._Myhead, &_List)); }

    template<class _Valty, class _Nodety>
    _Pairib _Insert(_Valty &&_Val, _Nodety _Pnode);

    void _Reinsert()
        {   // insert elements in [begin(), end())
        _Unchecked_iterator _Last = _Unchecked_end();
        if (_Unchecked_begin() != _Last)
            for (--_Last; ; )
                {   // reinsert elements in [begin(), _Last]
                _Unchecked_iterator _First = _Unchecked_begin();
                _Insert(*_First, _First);
                if (_First == _Last)
                    break;
                }
        }

    _Mylist _List;                              // list of elements, must initialize before _Vec
    };

} // namespace std

typedef std::_Umap_traits<unsigned long, std::pair<tagMOD *, tagSYMBOL *>,
    std::_Uhash_compare<unsigned long, std::hash<unsigned long>, std::equal_to<unsigned long> >,
    UTCPoolAllocator<34, std::pair<unsigned long, std::pair<tagMOD *, tagSYMBOL *> > >, true> Mmod34_traits;
typedef std::_Hash<Mmod34_traits> Mmod34_hash;

// @ 0x10133eb0 exact
template void Mmod34_hash::_Reinsert();
