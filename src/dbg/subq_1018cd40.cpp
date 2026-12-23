// build: ltcg
// @ 0x1018cd40 open 89% layout: profile's block placement (splice out of line); frame needs align pad, _Bucket/_Begin temp slots swapped (sswap refused) 89%
// Library unordered_map member from dbg.obj:
// std::_Hash<std::_Umap_traits<const char *, unsigned int,
//     std::_Uhash_compare<const char *, Stl::ByteStringHash, Stl::ByteStringEqualTo>,
//     UTCPoolAllocator<4, std::pair<const char *, unsigned int> >, false> >
//     ::template _Insert<std::pair<const char *const, unsigned int>, std::_Nil>
//
// Hand-declared like subq_10132380.cpp (the same _Hash shape): the compiler's own
// <xhash>/<list> define the iterator operators and _Unchecked_splice inline; these declarations
// shape the identical mangled names and keep the calls the original keeps. Nothing here runs.
#include "pool.h"
#include <utility>

namespace Stl {
class ByteStringHash {
    };
struct ByteStringEqualTo {
    };
} // namespace Stl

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

    void push_front(value_type &&);
    void erase(_Nodeptr);

    __forceinline void _Unchecked_splice(_Nodeptr _Where, _Nodeptr _First, _Nodeptr _Last)
        {	// splice [_First, _Last) before _Where
        _First->_Prev->_Next = _Last;
        _Last->_Prev->_Next = _Where;
        _Where->_Prev->_Next = _First;

        _Nodeptr _Pnode = _Where->_Prev;
        _Where->_Prev = _Last->_Prev;
        _Last->_Prev = _First->_Prev;
        _First->_Prev = _Pnode;
        }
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

    _List_unchecked_iterator() { }
    _List_unchecked_iterator(_Nodeptr _Pnode, const _Mylist *_Plist)
        : _Mybase(_Pnode, _Plist) { }

    _Myiter &operator++()
        { _Ptr = _Ptr->_Next; return (*this); }
    _Myiter &operator--()
        { _Ptr = _Ptr->_Prev; return (*this); }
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
    {   // kept a call, as in the original
    return (_Keyval1 == _Keyval2);
    }

template<class _Kty, class _Ty, class _Hasher, class _Alloc, bool _Multi>
class _Umap_traits : public _Hasher {
public:
    enum { _Multi_flag = _Multi };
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
    typedef pair<iterator, bool> _Pairib;
    enum { _Multi = _Traits::_Multi_flag };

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

    _Unchecked_iterator _Unchecked_begin()
        { return (_Unchecked_iterator(_List._Myhead->_Next, &_List)); }

    iterator _Make_iter(_Unchecked_const_iterator _Where) const
        { return (iterator(_Where._Ptr, &_List)); }

    template<class _Valty>
    __declspec(noinline) _Unchecked_iterator _Buynode_if_nil(_Valty &&, _Unchecked_iterator _Plist)
        {	// node exists, just return it
        return (_Plist);
        }

    template<class _Valty>
    __declspec(noinline) _Unchecked_iterator _Buynode_if_nil(_Valty &&_Val, _Nil)
        {	// node doesn't exist, make it
        _List.push_front(std::forward<_Valty>(_Val));
        return (_Unchecked_begin());
        }

    void _Destroy_if_not_nil(_Unchecked_iterator _Plist)
        {	// node exists, destroy it
        _List.erase(_Plist._Ptr);
        }

    void _Destroy_if_not_nil(_Nil)
        {	// node doesn't exist, do nothing
        }

    __declspec(noinline) void _Insert_bucket(_Unchecked_iterator _Plist,
        _Unchecked_iterator _Where, size_type _Bucket);
    __declspec(noinline) void _Check_size();

    template<class _Valty, class _Nodety>
    _Pairib _Insert(_Valty &&_Val, _Nodety _Pnode)
        {	// try to insert existing node with value _Val
        size_type _Bucket;
        _Unchecked_iterator _Where;

        _Bucket = _Hashval(this->_Kfn(_Val));
        _Where = _End(_Bucket);
        for (; _Where != _Begin(_Bucket); )
            if (((_Traits &)*this)(this->_Kfn(_Val), this->_Kfn(*--_Where)))
                ;	// still too high in bucket list
            else if (_Multi
                || ((_Traits &)*this)(this->_Kfn(*_Where), this->_Kfn(_Val)))
                {	// found insertion point, back up to it
                ++_Where;
                break;
                }
            else
                {	// discard new list element and return existing
                _Destroy_if_not_nil(_Pnode);
                return (_Pairib(_Make_iter(_Where), false));
                }

        _Unchecked_iterator _Plist =
            _Buynode_if_nil(std::forward<_Valty>(_Val), _Pnode);
        _Unchecked_iterator _Next = _Plist;

        if (_Where != ++_Next)	// move element into place
            _List._Unchecked_splice(_Where._Ptr, _Plist._Ptr, _Next._Ptr);

        _Insert_bucket(_Plist, _Where, _Bucket);
        _Check_size();
        return (_Pairib(_Make_iter(_Plist), true));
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

template<class _Traits>
void _Hash<_Traits>::_Insert_bucket(_Unchecked_iterator _Plist,
    _Unchecked_iterator _Where, size_type _Bucket)
    {   // stand-in body; kept a call
    if (_Vec_lo(_Bucket) == _Unchecked_end())
        {
        _Vec_lo(_Bucket) = _Plist;
        _Vec_hi(_Bucket) = _Plist;
        }
    else if (_Vec_lo(_Bucket) == _Where)
        _Vec_lo(_Bucket) = _Plist;
    else if (++_Vec_hi(_Bucket) != _Plist)
        --_Vec_hi(_Bucket);
    }

template<class _Traits>
void _Hash<_Traits>::_Check_size()
    {   // stand-in body; kept a call
    if (_Maxidx <= _List._Mysize)
        _Maxidx = _List._Mysize;
    }

} // namespace std

typedef std::_Umap_traits<const char *, unsigned int,
    std::_Uhash_compare<const char *, Stl::ByteStringHash, Stl::ByteStringEqualTo>,
    UTCPoolAllocator<4, std::pair<const char *, unsigned int> >, false> StringOffsetTraits;
typedef std::_Hash<StringOffsetTraits> StringOffsetHash;
typedef std::pair<const char *const, unsigned int> StringOffsetValue;

template std::_Hash<StringOffsetTraits>::_Pairib
StringOffsetHash::_Insert<StringOffsetValue, std::_Nil>(StringOffsetValue &&, std::_Nil);
