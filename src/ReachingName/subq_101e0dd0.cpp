// @ 0x101e0dd0 exact
// std::unordered_map<std::pair<unsigned long, unsigned long>, tagBV *, SymRegPairHash,
//     std::equal_to<...>, UTCPoolAllocator<9, ...> >::operator[] from ReachingName.obj.
// The original link folded the hash iterator's operator== with
// _String_const_iterator<_String_val<_Simple_types<char>>>'s, so the map's iterator
// derives from that declaration and the comparison carries the folded name.
#include <utility>
#include "pool.h"

struct tagBV;

namespace ReachingName {
class ReachingNameAnalyzer {
public:
    class SymRegPairHash {
    public:
        size_t operator()(const std::pair<unsigned long, unsigned long> &p) const
        {
            return p.first + (p.second << 16);
        }
    };
};
}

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

    _String_const_iterator(void *_Ptrarg = 0) : _Ptr(_Ptrarg) { }

    __declspec(noinline) bool operator==(const _Myiter &) const;
    __declspec(noinline) bool operator!=(const _Myiter &) const;

    void *_Ptr;
    };

template<class _Myval>
bool _String_const_iterator<_Myval>::operator==(const _Myiter &_Right) const
    {   // the original link kept one body for the hash and the string iterators
    return (_Ptr == _Right._Ptr);
    }

template<class _Myval>
bool _String_const_iterator<_Myval>::operator!=(const _Myiter &_Right) const
    {   // the original link kept one body for the hash and the string iterators
    return (!(*this == _Right));
    }

template<class Val> struct _List_simple_types {
    typedef Val value_type;
    };

template<class Val> class _List_val {
public:
    typedef Val _Val_types;
    typedef typename _Val_types::value_type value_type;
    struct _Node {
        _Node *_Next;
        _Node *_Prev;
        value_type _Myval;
        };
    };

template<class _Mylist> class _List_iterator : public _String_const_iterator<_String_val<_Simple_types<char> > > {
    typedef _String_const_iterator<_String_val<_Simple_types<char> > > _Mybase;
public:
    typedef typename _Mylist::value_type value_type;
    typedef typename _Mylist::_Node *_Nodeptr;

    _List_iterator() { }
    _List_iterator(_Nodeptr _Node) { _Mybase::_Ptr = _Node; }

    value_type *operator->() const { return (&static_cast<_Nodeptr>(_Mybase::_Ptr)->_Myval); }
    };

template<class K, class H, class Keq> class _Uhash_compare {
    };

template<class K, class T, class H, class A, bool Multi> class _Umap_traits {
public:
    typedef K key_type;
    typedef pair<const K, T> value_type;
    typedef _List_val<_List_simple_types<value_type> > _Mylist;
    };

template<class _Traits> class _Hash {
public:
    typedef typename _Traits::key_type key_type;
    typedef typename _Traits::value_type value_type;
    typedef typename _Traits::_Mylist _Mylist;
    typedef _List_iterator<_Mylist> iterator;
    typedef pair<iterator, bool> _Pairib;

    typename _Mylist::_Node *_Myhead;

    iterator end() const { return iterator(_Myhead); }

    __declspec(noinline) iterator lower_bound(const key_type &);

    template<class _Valty> __declspec(noinline) _Pairib insert(_Valty &&);
    };

template<class _Traits>
typename _Hash<_Traits>::iterator _Hash<_Traits>::lower_bound(const key_type &_Keyval)
    {   // stand-in: the real body is a separate function
    iterator _It = end();
    if (_Keyval.first != 0)
        _It = iterator(_Myhead->_Next);
    return (_It);
    }

template<class K, class T, class H, class Eq, class Alloc> class unordered_map
    : public _Hash<_Umap_traits<K, T, _Uhash_compare<K, H, Eq>, Alloc, false> > {
    typedef _Hash<_Umap_traits<K, T, _Uhash_compare<K, H, Eq>, Alloc, false> > _Mybase;
public:
    typedef typename _Mybase::key_type key_type;
    typedef typename _Mybase::iterator iterator;
    typedef T mapped_type;

    mapped_type &operator[](const key_type &_Keyval)
        {   // find element matching _Keyval or insert with default mapped
        iterator _Where = this->lower_bound(_Keyval);
        if (_Where == this->end())
            _Where = this->insert(pair<key_type, mapped_type>(_Keyval, mapped_type())).first;
        return (_Where->second);
        }
    };

typedef unordered_map<pair<unsigned long, unsigned long>, tagBV *,
    ReachingName::ReachingNameAnalyzer::SymRegPairHash, equal_to<pair<unsigned long, unsigned long> >,
    UTCPoolAllocator<9, pair<pair<unsigned long, unsigned long>, tagBV *> > > MustOwnershipMap;

template tagBV *&MustOwnershipMap::operator[](const pair<unsigned long, unsigned long> &);

} // namespace std
