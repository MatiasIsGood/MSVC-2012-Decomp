// @ 0x101af480 forced 0,3,1/2
// Library unordered_map member from typeSysBuild.obj:
// std::_Hash<std::_Umap_traits<unsigned short *, TypeSystem::PdbTRP *,
//     std::_Uhash_compare<unsigned short *, std::hash<unsigned short *>, std::equal_to<unsigned short *> >,
//     UTCPoolAllocator<37, std::pair<unsigned short *, TypeSystem::PdbTRP *> >, false> >::_Reinsert
//
// Hand-declared like subq_10134a70.cpp: the compiler's own <xhash> defines the list iterator
// operators and _Insert inline; these declarations shape the identical mangled names and keep
// them calls, as in the original. Only the names and the list layout matter; nothing here runs.
#include "pool.h"

namespace TypeSystem { class PdbTRP; }

namespace std {

struct _Iterator_base0 {
    };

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

template<class _Mylist, class _Base = _Iterator_base0>
class _List_unchecked_const_iterator : public _Base {
public:
    typedef _List_unchecked_const_iterator<_Mylist, _Base> _Myiter;
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    typedef typename _Mylist::value_type &reference;

    _List_unchecked_const_iterator() { }
    _List_unchecked_const_iterator(_Nodeptr _Pnode, const _Mylist *)
        { _Ptr = _Pnode; }                       // unchecked iterators do not adopt the list

    reference operator*() const
        { return (_Ptr->_Myval); }

    __declspec(noinline) bool operator==(const _Myiter &) const;
    __declspec(noinline) bool operator!=(const _Myiter &) const;

    _Nodeptr _Ptr;                              // pointer to node
    };

template<class _Mylist, class _Base>
bool _List_unchecked_const_iterator<_Mylist, _Base>::operator==(
    const _List_unchecked_const_iterator<_Mylist, _Base> &_Right) const
    {   // test for iterator equality; kept a call, as in the original
    return (_Ptr == _Right._Ptr);
    }

template<class _Mylist, class _Base>
bool _List_unchecked_const_iterator<_Mylist, _Base>::operator!=(
    const _List_unchecked_const_iterator<_Mylist, _Base> &_Right) const
    {   // test for iterator inequality; kept a call, as in the original
    return (!(*this == _Right));
    }

template<class _Mylist>
class _List_unchecked_iterator
    : public _List_unchecked_const_iterator<_Mylist> {
public:
    typedef _List_unchecked_iterator<_Mylist> _Myiter;
    typedef _List_unchecked_const_iterator<_Mylist> _Mybase;
    typedef typename _Mylist::_Nodeptr _Nodeptr;

    _Myiter(_Nodeptr _Pnode, const _Mylist *_Plist)
        : _Mybase(_Pnode, _Plist) { }

    _Myiter &operator--()
        { _Ptr = _Ptr->_Prev; return (*this); }
    };

template<class _Mylist>
class _List_iterator
    : public _List_unchecked_const_iterator<_Mylist> {
public:
    _List_iterator() { }
    };

template<class _Kty, class _Hasher, class _Keyeq>
class _Uhash_compare {
    };

template<class _Kty, class _Ty, class _Hasher, class _Alloc, bool _Multi>
class _Umap_traits {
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
    typedef _List_unchecked_const_iterator<_Mylist> _Unchecked_const_iterator;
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

typedef std::_Umap_traits<unsigned short *, TypeSystem::PdbTRP *,
    std::_Uhash_compare<unsigned short *, std::hash<unsigned short *>, std::equal_to<unsigned short *> >,
    UTCPoolAllocator<37, std::pair<unsigned short *, TypeSystem::PdbTRP *> >, false> Updb37_traits;
typedef std::_Hash<Updb37_traits> Updb37_hash;

template void Updb37_hash::_Reinsert();
