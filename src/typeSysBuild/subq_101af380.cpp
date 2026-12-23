// @ 0x101af380 forced 0,1,6,7/2,3,4,5
// Library unordered_map member from typeSysBuild.obj:
// std::_Hash<std::_Umap_traits<unsigned short *, TypeSystem::PdbTRP *,
//     std::_Uhash_compare<unsigned short *, std::hash<unsigned short *>, std::equal_to<unsigned short *> >,
//     UTCPoolAllocator<37, std::pair<unsigned short *, TypeSystem::PdbTRP *> >, false> >::_Insert_bucket
//
// The std pieces are declared by hand so the calls keep the original's shape: the iterator
// comparisons are calls that carry the ICF-folded _String_const_iterator names (as in
// src/ecg/subq_1018ab60.cpp), while _Vec_lo/_Vec_hi and the iterator ++/-- inline.
#include "pool.h"
#include <utility>

namespace TypeSystem { class PdbTRP; }

namespace std {

struct _Iterator_base0 { };

template<class _Ty> struct _Simple_types {
    typedef _Ty value_type;
    typedef _Ty *pointer;
    typedef _Ty &reference;
    typedef const _Ty *const_pointer;
    typedef const _Ty &const_reference;
    typedef unsigned int size_type;
    typedef int difference_type;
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
{   // the original link kept one body for the list and the string iterators
    return (_Ptr == _Right._Ptr);
}

template<class _Myval>
bool _String_const_iterator<_Myval>::operator!=(const _Myiter &_Right) const
{
    return (!(*this == _Right));
}

template<class _Ty> struct _List_simple_types {
    typedef _Ty value_type;
};

template<class _Ty> class _List_val {
public:
    typedef typename _Ty::value_type value_type;
    typedef void *_Nodeptr;
    _Nodeptr _Myhead;                           // the list node before begin(), its end()
    unsigned int _Mysize;
};

template<class _Mylist, class _Base = _Iterator_base0>
class _List_unchecked_const_iterator
    : public _String_const_iterator<_String_val<_Simple_types<char> > > {
public:
    typedef _List_unchecked_const_iterator<_Mylist, _Base> _Myiter;
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    typedef _String_const_iterator<_String_val<_Simple_types<char> > > _Mybase;

    _List_unchecked_const_iterator() { }

    _List_unchecked_const_iterator(_Nodeptr _Pnode, const _Mylist *)
        { _Mybase::_Ptr = _Pnode; }
};

template<class _Mylist>
class _List_unchecked_iterator
    : public _List_unchecked_const_iterator<_Mylist> {
public:
    typedef _List_unchecked_iterator<_Mylist> _Myiter;
    typedef _List_unchecked_const_iterator<_Mylist> _Mybase;
    typedef typename _Mylist::_Nodeptr _Nodeptr;

    _Myiter(_Nodeptr _Pnode, const _Mylist *_Plist)
        : _Mybase(_Pnode, _Plist) { }

    _Myiter &operator++()
        { this->_Ptr = *(void **)this->_Ptr; return (*this); }
    _Myiter &operator--()
        { this->_Ptr = ((void **)this->_Ptr)[1]; return (*this); }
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
    typedef unsigned int size_type;
    typedef _List_val<_List_simple_types<value_type> > _Mylist;
    typedef _List_unchecked_iterator<_Mylist> _Unchecked_iterator;
    typedef _List_unchecked_const_iterator<_Mylist> _Unchecked_const_iterator;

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

    _Unchecked_iterator _Unchecked_end()
        { return (_Unchecked_iterator(_List._Myhead, &_List)); }

    void _Insert_bucket(_Unchecked_iterator _Plist,
        _Unchecked_iterator _Where, size_type _Bucket)
        {   // fix iterators after inserting _Plist before _Where
        if (_Vec_lo(_Bucket) == _Unchecked_end())
            {   // make bucket non-empty
            _Vec_lo(_Bucket) = _Plist;
            _Vec_hi(_Bucket) = _Plist;
            }
        else if (_Vec_lo(_Bucket) == _Where)
            _Vec_lo(_Bucket) = _Plist;           // move beginning back one element
        else if (++_Vec_hi(_Bucket) != _Plist)   // move end up one element
            --_Vec_hi(_Bucket);                 // or not
        }
};

} // namespace std

typedef std::_Umap_traits<unsigned short *, TypeSystem::PdbTRP *,
    std::_Uhash_compare<unsigned short *, std::hash<unsigned short *>, std::equal_to<unsigned short *> >,
    UTCPoolAllocator<37, std::pair<unsigned short *, TypeSystem::PdbTRP *> >, false> Updb37_traits;
typedef std::_Hash<Updb37_traits> Updb37_hash;

template void Updb37_hash::_Insert_bucket(Updb37_hash::_Unchecked_iterator,
    Updb37_hash::_Unchecked_iterator, unsigned int);
