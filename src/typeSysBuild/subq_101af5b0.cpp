// @ 0x101af5b0 forced 0,1,3/2
// std::_Hash<std::_Umap_traits<unsigned short *, TypeSystem::PdbTRP *, std::_Uhash_compare<...>,
//     UTCPoolAllocator<37, std::pair<unsigned short *, TypeSystem::PdbTRP *> >, false> >::_End(unsigned int)
// from typeSysBuild.obj: the end iterator of one bucket of an unordered_map's element list.
// The original link folded the list iterator's operator== with
// _String_const_iterator<_String_val<_Simple_types<char>>>'s, so the list iterator derives from
// that declaration and the comparison carries the folded name.
#include "pool.h"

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

template<class _Ty> struct _List_node {
    _List_node *_Next;
    _List_node *_Prev;
    _Ty _Myval;
};

template<class _Ty> struct _List_simple_types : public _Simple_types<_Ty> {
    typedef _List_node<_Ty> _Node;
    typedef _Node *_Nodeptr;
};

template<class _Val_types> class _List_val : public _Val_types {
public:
    typedef typename _Val_types::value_type value_type;
    typedef typename _Val_types::_Nodeptr _Nodeptr;
};

template<class _Mylist> class _List_unchecked_const_iterator
    : public _String_const_iterator<_String_val<_Simple_types<char> > > {
public:
    typedef _List_unchecked_const_iterator<_Mylist> _Myiter;
    typedef _String_const_iterator<_String_val<_Simple_types<char> > > _Mybase;
    typedef typename _Mylist::_Nodeptr _Nodeptr;

    _List_unchecked_const_iterator() { }

    _List_unchecked_const_iterator(_Nodeptr _Pnode, const _Mylist *)
        { _Mybase::_Ptr = _Pnode; }

    _Myiter &operator++()
        { _Mybase::_Ptr = ((_Nodeptr)_Mybase::_Ptr)->_Next; return (*this); }
};

template<class _Mylist> class _List_unchecked_iterator
    : public _List_unchecked_const_iterator<_Mylist> {
public:
    typedef _List_unchecked_iterator<_Mylist> _Myiter;
    typedef _List_unchecked_const_iterator<_Mylist> _Mybase;
    typedef typename _Mylist::_Nodeptr _Nodeptr;

    _List_unchecked_iterator() { }

    _List_unchecked_iterator(_Nodeptr _Pnode, const _Mylist *_Plist)
        : _Mybase(_Pnode, _Plist) { }

    _List_unchecked_iterator(const _Mybase &_Right)
        : _Mybase(_Right) { }

    _Myiter &operator++()
        { ++(*(_Mybase *)this); return (*this); }
};

template<class _Ty> class _Vector {
public:
    _Ty &operator[](unsigned int _Pos)
        { return (_Myfirst[_Pos]); }

    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
};

template<class _Kty, class _Hasher, class _Keyeq> class _Uhash_compare {
public:
    size_t operator()(const _Kty &_Keyval) const
        { return ((size_t)_Hasher()(_Keyval)); }

    bool operator()(const _Kty &_Keyval1, const _Kty &_Keyval2) const
        { return (!_Keyeq()(_Keyval1, _Keyval2)); }
};

template<class _Kty, class _Ty, class _Tr, class _Alloc, bool _Mfl> class _Umap_traits
    : public _Tr {
public:
    typedef _Kty key_type;
    typedef pair<const _Kty, _Ty> value_type;
    typedef _Tr key_compare;
    typedef _Alloc allocator_type;
    enum { _Multi = _Mfl };
};

template<class _Traits> class _Hash : public _Traits {
public:
    typedef _Hash<_Traits> _Myt;
    typedef typename _Traits::value_type value_type;
    typedef unsigned int size_type;
    typedef _List_val<_List_simple_types<value_type> > _Mylist;
    typedef _List_unchecked_iterator<_Mylist> _Unchecked_iterator;
    typedef _List_unchecked_const_iterator<_Mylist> _Unchecked_const_iterator;

    _Unchecked_const_iterator _Unchecked_end() const
        { return (_Unchecked_const_iterator(_Myhead, 0)); }

    _Unchecked_iterator &_Vec_lo(size_type _Bucket)
        { return (_Vec[2 * _Bucket]); }

    _Unchecked_iterator &_Vec_hi(size_type _Bucket)
        { return (_Vec[2 * _Bucket + 1]); }

protected:
    _Unchecked_iterator _End(size_type _Bucket)
        {   // return end iterator for bucket _Bucket
        if (_Vec_lo(_Bucket) == _Unchecked_end())
            return (_Unchecked_end());
        else
            {   // point past last element
            _Unchecked_iterator _Ans = _Vec_hi(_Bucket);
            return (++_Ans);
            }
        }

    typename _Mylist::_Nodeptr _Myhead;
    size_type _Mysize;
    _Vector<_Unchecked_iterator> _Vec;
};

template class _Hash<_Umap_traits<unsigned short *, TypeSystem::PdbTRP *,
    _Uhash_compare<unsigned short *, hash<unsigned short *>, equal_to<unsigned short *> >,
    UTCPoolAllocator<37, pair<unsigned short *, TypeSystem::PdbTRP *> >, false> >;

} // namespace std
