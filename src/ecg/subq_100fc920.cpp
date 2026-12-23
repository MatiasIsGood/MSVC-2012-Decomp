// build: ltcg
// @ 0x100fc920 forced frame align pad
// std::list<WorkItem, UTCPoolAllocator<41, WorkItem> >::_Insert (ecg.obj).
// Hand-declared: the original calls _Buynode0 and the count-1 clone of _Incsize that
// reads no argument, so the std pieces are declared here with the library's mangled
// names and _Insert has the value construction inlined as the header's _Buynode does.
#include <stdexcept>
#include "pool.h"

// ecg's work item is 8 bytes; only its size and copy show in this function.
struct WorkItem
{
    unsigned int field_0;
    unsigned int field_4;
};

namespace std {

template<class _Ty>
struct _List_simple_types
{
    typedef _Ty value_type;
    typedef _Ty *pointer;
    typedef _Ty &reference;
    typedef unsigned int size_type;
    typedef int difference_type;
    typedef _Ty const *const_pointer;
    typedef _Ty const &const_reference;
};

template<class _Ty, class _Voidptr>
struct _List_node
{
    _List_node *_Next;
    _List_node *_Prev;
    _Ty _Myval;
};

template<class _Ty, class _Alloc>
struct _List_base_types
{
    typedef _List_simple_types<_Ty> _Val_types;
    typedef _List_node<_Ty, void *> _Node;
    typedef typename _Alloc::template rebind<_Node>::other _Alnod_type;
    typedef typename _Alnod_type::pointer _Nodeptr;
};

template<class _Val_types>
class _List_val
{
public:
    typedef typename _Val_types::value_type value_type;
    typedef typename _Val_types::pointer pointer;
    typedef typename _Val_types::reference reference;
    typedef typename _Val_types::size_type size_type;
    typedef _List_node<value_type, void *> _Node;
    typedef _Node *_Nodeptr;

    _List_val() : _Myhead(0), _Mysize(0) { }

    _Nodeptr &_Nextnode(_Nodeptr _Pnode) { return (_Pnode->_Next); }
    _Nodeptr &_Prevnode(_Nodeptr _Pnode) { return (_Pnode->_Prev); }
    value_type &_Myval(_Nodeptr _Pnode) { return (_Pnode->_Myval); }

    _Nodeptr _Myhead;
    size_type _Mysize;
};

template<class _Mylist, class _Base = _Iterator_base0>
class _List_unchecked_const_iterator
{
public:
    typedef typename _Mylist::_Nodeptr _Nodeptr;

    _List_unchecked_const_iterator() : _Ptr(0) { }
    explicit _List_unchecked_const_iterator(_Nodeptr _Pnode) : _Ptr(_Pnode) { }

    _Nodeptr _Mynode() const { return (_Ptr); }

    _Nodeptr _Ptr;
};

template<bool _Al_has_storage, class _Alloc_types>
class _List_alloc : public _List_val<typename _Alloc_types::_Val_types>
{
public:
    typedef _List_val<typename _Alloc_types::_Val_types> _Mybase;
    typedef typename _Mybase::_Nodeptr _Nodeptr;
    typedef typename _Alloc_types::_Alnod_type _Alty;

    _Alty _Alnod;

    __declspec(noinline)
    _Nodeptr _Buynode0(_Nodeptr _Next, _Nodeptr _Prev)
    {	// allocate a node and set links
        _Nodeptr _Pnode = _Alnod.allocate(1);
        this->_Nextnode(_Pnode) = _Next;
        this->_Prevnode(_Pnode) = _Prev;
        return (_Pnode);
    }
};

template<class _Ty, class _Alloc>
class _List_buy
    : public _List_alloc<false, _List_base_types<_Ty, _Alloc> >
{
public:
    typedef _List_alloc<false, _List_base_types<_Ty, _Alloc> > _Mybase;
    typedef typename _Mybase::_Nodeptr _Nodeptr;
    typedef UTCPoolAllocator<41, _Ty> _Alty;

    _Alty _Getal() const { return (_Alty()); }
};

template<class _Ty, class _Alloc>
class list : public _List_buy<_Ty, _Alloc>
{
public:
    typedef _List_buy<_Ty, _Alloc> _Mybase;
    typedef typename _Mybase::_Nodeptr _Nodeptr;
    typedef typename _List_val<_List_simple_types<_Ty> >::size_type size_type;
    typedef _List_unchecked_const_iterator<_List_val<_List_simple_types<_Ty> >, _Iterator_base0> _Unchecked_const_iterator;

    size_type max_size() const { return ((size_type)-1 / sizeof(_Ty)); }

    void _Incsize(size_type _Count)
    {
        if (max_size() - this->_Mysize - 1 < _Count)
            _Xlength_error("list<T> too long");
        this->_Mysize += _Count;
    }

    template<class _Valty>
    void _Insert(_Unchecked_const_iterator _Where, _Valty &&_Val)
    {
        _Nodeptr _Pnode = _Where._Mynode();
        _Nodeptr _Newnode = this->_Buynode0(_Pnode, this->_Prevnode(_Pnode));
        this->_Getal().construct(&_Newnode->_Myval, std::forward<_Valty>(_Val));
        this->_Incsize(1);
        this->_Prevnode(_Pnode) = _Newnode;
        this->_Nextnode(this->_Prevnode(_Newnode)) = _Newnode;
    }
};

// The count-1 clone: reads no argument.
template<>
__declspec(noinline)
void list<WorkItem, UTCPoolAllocator<41, WorkItem> >::_Incsize(size_type)
{
    if (max_size() - this->_Mysize - 1 < 1)
        _Xlength_error("list<T> too long");
    this->_Mysize += 1;
}

} // namespace std

typedef std::list<WorkItem, UTCPoolAllocator<41, WorkItem> > WorkList;

template void WorkList::_Insert(WorkList::_Unchecked_const_iterator, WorkItem &&);
