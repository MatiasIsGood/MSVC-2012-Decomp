// @ 0x1018ab60 forced 0,1,3,2; counts entry=1000 bi@9.0=0:0:0 fill; speed off
// std::list<Tuple *, UTCPoolAllocator<8, Tuple *> >::_Insert_range<_List_const_iterator<...>>
// from ecg.obj: the forward-iterator overload, without exception handling. The std pieces are
// declared by hand so the calls keep the original's shape: the iterator test is a call that
// carries the ICF-folded _String_const_iterator name, *_First and ++_First inline, _Insert stays
// a call.
#include "pool.h"

class Tuple;

namespace std {

struct _Iterator_base0 { };
struct forward_iterator_tag { };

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

template<class _Mylist, class _Base = _Iterator_base0> class _List_unchecked_const_iterator
    : public _Base {
public:
    typedef _List_unchecked_const_iterator<_Mylist, _Base> _Myiter;
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    typedef typename _Mylist::value_type value_type;
    typedef const value_type &reference;

    _List_unchecked_const_iterator() { }

    _List_unchecked_const_iterator(_Nodeptr _Pnode, const _Mylist *)
        { this->_Ptr = _Pnode; }

    __forceinline reference operator*() const
        { return (((_Nodeptr)this->_Ptr)->_Myval); }

    __forceinline _Myiter &operator++()
        { this->_Ptr = ((_Nodeptr)this->_Ptr)->_Next; return (*this); }
};

template<class _Mylist> class _List_const_iterator
    : public _String_const_iterator<_String_val<_Simple_types<char> > > {
public:
    typedef _List_const_iterator<_Mylist> _Myiter;
    typedef _String_const_iterator<_String_val<_Simple_types<char> > > _Mybase;
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    typedef typename _Mylist::value_type value_type;
    typedef const value_type &reference;

    _List_const_iterator() { }

    _List_const_iterator(_Nodeptr _Pnode, const _Mylist *_Plist)
        { _Mybase::_Ptr = _Pnode; }

    __forceinline reference operator*() const
        { return (((_Nodeptr)_Mybase::_Ptr)->_Myval); }

    __forceinline _Myiter &operator++()
        { _Mybase::_Ptr = ((_Nodeptr)_Mybase::_Ptr)->_Next; return (*this); }
};

template<class _Ty, class _Alloc> class list {
public:
    typedef _List_val<_List_simple_types<_Ty> > _Mylist;
    typedef _List_unchecked_const_iterator<_Mylist> _Unchecked_const_iterator;
    typedef _List_const_iterator<_Mylist> const_iterator;

    template<class _Valty> __declspec(noinline)
    void _Insert(_Unchecked_const_iterator _Where, _Valty &&_Val);

    template<class _Iter>
    void _Insert_range(_Unchecked_const_iterator _Where, _Iter _First, _Iter _Last,
                       forward_iterator_tag)
    {
        for (; _First != _Last; ++_First)
            _Insert(_Where, *_First);
    }
};

template void list<Tuple *, UTCPoolAllocator<8, Tuple *> >::_Insert_range<
    _List_const_iterator<_List_val<_List_simple_types<Tuple *> > > >(
        _List_unchecked_const_iterator<_List_val<_List_simple_types<Tuple *> >,
                                       _Iterator_base0>,
        _List_const_iterator<_List_val<_List_simple_types<Tuple *> > >,
        _List_const_iterator<_List_val<_List_simple_types<Tuple *> > >,
        forward_iterator_tag);

} // namespace std
