// @ 0x10130310 forced 0,3,4,1,5,7,8,10,2,6,9
// build: ltcg
// Library unordered_map member from typeSysBuild.obj:
// std::_Hash<std::_Umap_traits<unsigned int, std::pair<int, long>,
//     std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
//     UTCPoolAllocator<36, std::pair<unsigned int, std::pair<int, long> > >, false> >::lower_bound
//
// Hand-declared like subq_1012fc50.cpp: the compiler's own <xhash> inlines _End, the list iterator
// operator!= and _Uhash_compare::operator(); these declarations shape the identical mangled names
// and keep them calls, as in the original. Only the names and the layout matter; nothing runs.
#include "pool.h"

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

    _Myiter &operator++()
        { _Ptr = (_Nodeptr)_Ptr->_Next; return (*this); }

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

    _List_unchecked_iterator() { }
    _List_unchecked_iterator(_Nodeptr _Pnode, const _Mylist *_Plist)
        : _Mybase(_Pnode, _Plist) { }

    _Myiter &operator++()
        { ++(*(_Mybase *)this); return (*this); }
    };

template<class _Mylist>
class _List_iterator
    : public _List_unchecked_const_iterator<_Mylist> {
public:
    typedef _List_unchecked_const_iterator<_Mylist> _Mybase;
    typedef typename _Mylist::_Nodeptr _Nodeptr;

    _List_iterator() { }
    _List_iterator(_Nodeptr _Pnode, const _Mylist *_Plist)
        : _Mybase(_Pnode, _Plist) { }
    };

template<class _Ty> class _Hash_vec {
public:
    _Ty &operator[](unsigned int _Idx)
        { return (_Myfirst[_Idx]); }
    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
    };

template<class _Kty, class _Hasher, class _Keyeq>
class _Uhash_compare {
public:
    __declspec(noinline) bool operator()(const _Kty &, const _Kty &) const;
    };

template<class _Kty, class _Hasher, class _Keyeq>
bool _Uhash_compare<_Kty, _Hasher, _Keyeq>::operator()(
    const _Kty &_Keyval1, const _Kty &_Keyval2) const
    {   // kept a call, as in the original; never reads this
    return (_Keyval1 == _Keyval2);
    }

template<class _Kty, class _Ty, class _Uhash, class _Alloc, bool _Multi>
class _Umap_traits : public _Uhash {
public:
    typedef _Kty key_type;
    typedef pair<const _Kty, _Ty> value_type;

    static const _Kty &_Kfn(const value_type &_Val)
        { return (_Val.first); }
    };

template<class _Traits> class _Hash : public _Traits {
public:
    typedef typename _Traits::key_type key_type;
    typedef typename _Traits::value_type value_type;
    typedef unsigned int size_type;
    typedef _List_val<_List_simple_types<value_type> > _Mylist;
    typedef _List_unchecked_iterator<_Mylist> _Unchecked_iterator;
    typedef _List_unchecked_const_iterator<_Mylist> _Unchecked_const_iterator;
    typedef _List_iterator<_Mylist> iterator;

    _Mylist _List;                              // list of elements, must initialize before _Vec
    _Hash_vec<_Unchecked_iterator> _Vec;         // vector of list iterators, begin() then end()-1
    size_type _Mask;                            // the key mask
    size_type _Maxidx;                          // current maximum key value
    float _Max_bucket_size;                     // current maximum bucket size

protected:
    _Unchecked_iterator &_Vec_lo(size_type _Bucket)
        { return (_Vec[2 * _Bucket]); }

    _Unchecked_iterator &_Vec_hi(size_type _Bucket)
        { return (_Vec[2 * _Bucket + 1]); }

    _Unchecked_iterator _Begin(size_type _Bucket)
        { return (_Vec_lo(_Bucket)); }

    __declspec(noinline) _Unchecked_iterator _End(size_type _Bucket);

    __declspec(noinline) size_type _Hashval(const key_type &_Keyval) const;

    _Unchecked_iterator _Unchecked_end()
        { return (_Unchecked_iterator(_List._Myhead, &_List)); }

public:
    iterator end()
        { return (iterator(_List._Myhead, &_List)); }

    iterator _Make_iter(_Unchecked_const_iterator _Where) const
        { return (iterator(_Where._Ptr, &_List)); }

    iterator lower_bound(const key_type &_Keyval)
        {   // find leftmost not less than _Keyval in mutable hash table
        size_type _Bucket = _Hashval(_Keyval);
        for (_Unchecked_iterator _Where = _Begin(_Bucket);
            _Where != _End(_Bucket); ++_Where)
            if (!((_Traits&)*this)(this->_Kfn(*_Where), _Keyval))
                return (((_Traits&)*this)(_Keyval,
                    this->_Kfn(*_Where)) ? end() : _Make_iter(_Where));
        return (end());
        }
    };

template<class _Traits>
typename _Hash<_Traits>::_Unchecked_iterator _Hash<_Traits>::_End(size_type _Bucket)
    {   // stand-in body; kept a call
    if (_Vec_lo(_Bucket) == _Unchecked_end())
        return (_Unchecked_end());
    _Unchecked_iterator _Ans = _Vec_hi(_Bucket);
    return (++_Ans);
    }

template<class _Traits>
typename _Hash<_Traits>::size_type _Hash<_Traits>::_Hashval(const key_type &_Keyval) const
    {   // stand-in body; kept a call
    size_type _Num = (size_type)_Keyval & _Mask;
    if (_Maxidx <= _Num)
        _Num -= (_Mask >> 1) + 1;
    return (_Num);
    }

} // namespace std

typedef std::_Umap_traits<unsigned int, std::pair<int, long>,
    std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
    UTCPoolAllocator<36, std::pair<unsigned int, std::pair<int, long> > >, false> Upl36_traits;
typedef std::_Hash<Upl36_traits> Upl36_hash;

template Upl36_hash::iterator Upl36_hash::lower_bound(const unsigned int &);
