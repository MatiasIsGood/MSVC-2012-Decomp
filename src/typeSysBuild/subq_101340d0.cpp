// build: ltcg
// @ 0x101340d0 forced frame align pad
// std::list<std::pair<unsigned long const, std::pair<tagMOD *, tagSYMBOL *> >,
//     UTCPoolAllocator<34, std::pair<unsigned long, std::pair<tagMOD *, tagSYMBOL *> > > >::_Insert
// (typeSysBuild.obj). Hand-declared: the original calls the count-1 clone of _Incsize that
// the linker folded with list<pair<unsigned int const, pair<int, long> >, pool 36>::_Incsize,
// so the std pieces are declared here with the library's mangled names.
#include <stdexcept>
#include <utility>
#include "pool.h"

struct tagMOD;
struct tagSYMBOL;

namespace std {

template<class _Ty>
struct _List_simple_types
{
    typedef _Ty value_type;
    typedef _Ty *pointer;
    typedef _Ty &reference;
};

template<class _Ty, class _Voidptr>
struct _List_node
{
    _List_node *_Next;
    _List_node *_Prev;
    _Ty _Myval;
};

template<class _Val_types>
class _List_val
{
public:
    typedef typename _Val_types::value_type value_type;
    typedef typename _Val_types::pointer pointer;
    typedef typename _Val_types::reference reference;
    typedef unsigned int size_type;
    typedef _List_node<value_type, void *> _Node;
    typedef _Node *_Nodeptr;

    _List_val() : _Myhead(0), _Mysize(0) { }

    _Nodeptr &_Nextnode(_Nodeptr _Pnode) { return (_Pnode->_Next); }
    _Nodeptr &_Prevnode(_Nodeptr _Pnode) { return (_Pnode->_Prev); }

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

template<class _Ty, class _Alloc>
class _List_buy : public _List_val<_List_simple_types<_Ty> >
{
public:
    typedef _List_val<_List_simple_types<_Ty> > _Mybase;
    typedef typename _Mybase::_Nodeptr _Nodeptr;

    template<class _V0_t>
    __declspec(noinline)
    _Nodeptr _Buynode(_Nodeptr _Next, _Nodeptr _Prev, _V0_t &&_Val)
    {
        typedef typename _Alloc::template rebind<_List_node<_Ty, void *> >::other _Alnod;
        _Nodeptr _Pnode = _Alnod().allocate(1);
        _Pnode->_Next = _Next;
        _Pnode->_Prev = _Prev;
        ::new (static_cast<void *>(&_Pnode->_Myval)) _Ty(std::forward<_V0_t>(_Val));
        return (_Pnode);
    }
};

template<class _Ty, class _Alloc>
class list : public _List_buy<_Ty, _Alloc>
{
public:
    typedef _List_buy<_Ty, _Alloc> _Mybase;
    typedef typename _Mybase::_Nodeptr _Nodeptr;
    typedef typename _Mybase::size_type size_type;
    typedef _List_unchecked_const_iterator<_List_val<_List_simple_types<_Ty> >, _Iterator_base0> _Unchecked_const_iterator;

    size_type max_size() const { return ((size_type)-1 / sizeof(_Ty)); }

    void _Incsize(size_type _Count)
    {
        if (max_size() - this->_Mysize - 1 < _Count)
            _Xlength_error("list<T> too long");
        this->_Mysize += _Count;
    }

    template<class _V0_t>
    void _Insert(_Unchecked_const_iterator _Where, _V0_t &&_Val)
    {
        _Nodeptr _Pnode = _Where._Mynode();
        _Nodeptr _Newnode = this->_Buynode(_Pnode, this->_Prevnode(_Pnode), std::forward<_V0_t>(_Val));
        ((list<pair<unsigned int const, pair<int, long> >, UTCPoolAllocator<36, pair<unsigned int, pair<int, long> > > > *)this)->_Incsize(1);
        this->_Prevnode(_Pnode) = _Newnode;
        this->_Nextnode(this->_Prevnode(_Newnode)) = _Newnode;
    }
};

// The count-1 clone, under the folded name the original call keeps.
template<>
__declspec(noinline)
void list<pair<unsigned int const, pair<int, long> >, UTCPoolAllocator<36, pair<unsigned int, pair<int, long> > > >::_Incsize(size_type)
{
    if (max_size() - this->_Mysize - 1 < 1)
        _Xlength_error("list<T> too long");
    this->_Mysize += 1;
}

} // namespace std

typedef std::list<std::pair<unsigned long const, std::pair<tagMOD *, tagSYMBOL *> >,
                  UTCPoolAllocator<34, std::pair<unsigned long, std::pair<tagMOD *, tagSYMBOL *> > > > ModSymList;

template void ModSymList::_Insert(ModSymList::_Unchecked_const_iterator,
                                 std::pair<unsigned long const, std::pair<tagMOD *, tagSYMBOL *> > &&);
