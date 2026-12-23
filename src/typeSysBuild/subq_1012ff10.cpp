// @ 0x1012ff10 exact
// std::_List_buy::_Buynode (rvalue pair) from typeSysBuild.obj.
// The std pieces are declared here by hand so that _Alloc_construct::_Fn stays
// an out-of-line call, as in the original.
// build: ltcg
#include "pool.h"

namespace std {

template<class _Ty, class _Void>
struct _List_node
{
    _List_node *_Next;
    _List_node *_Prev;
    _Ty _Myval;
};

template<class _Ty, class _Alloc>
struct _List_base_types
{
    typedef _Alloc _Alloc_type;
    typedef _List_node<_Ty, void *> _Node;
    typedef _Node *_Nodeptr;
    typedef typename _Alloc::template rebind<_Node>::other _Alnod_type;
};

template<bool _Const, class _Alloc_types>
class _List_alloc
{
public:
    typedef typename _Alloc_types::_Nodeptr _Nodeptr;

    _Nodeptr _Buynode0(_Nodeptr _Next, _Nodeptr _Prev);
};

template<class _Ty, class _Alloc>
class _List_buy : public _List_alloc<false, _List_base_types<_Ty, _Alloc> >
{
public:
    typedef _List_node<_Ty, void *> *_Nodeptr;
    typedef typename _Alloc::template rebind<_List_node<_Ty, void *> >::other _Alty;

    _Alty &_Getal() { return *(_Alty *)this; }
    _Ty &_Myval(_Nodeptr _Pnode) { return _Pnode->_Myval; }

    template<class _Valty>
    _Nodeptr _Buynode(_Nodeptr _Next, _Nodeptr _Prev, _Valty &&_Val);
};

struct _Alloc_construct
{
    template<class _Ty, class _Objty, class _Uty>
    static __declspec(noinline) void _Fn(_Wrap_int, _Ty &, _Objty *, _Uty &&);
};

template<class _Ty, class _Objty, class _Uty>
__declspec(noinline) void _Alloc_construct::_Fn(_Wrap_int, _Ty &, _Objty *_Ptr, _Uty &&_Val)
{
    ::new ((void *)_Ptr) _Objty(static_cast<_Uty &&>(_Val));
}

} // namespace std

typedef std::pair<const unsigned int, std::pair<int, long> > UIntPair;
typedef std::pair<unsigned int, std::pair<int, long> > UplPair;

template<bool _Const, class _Alloc_types>
__declspec(noinline)
typename std::_List_alloc<_Const, _Alloc_types>::_Nodeptr
std::_List_alloc<_Const, _Alloc_types>::_Buynode0(_Nodeptr _Next, _Nodeptr _Prev)
{
    _Nodeptr _Pnode = (_Nodeptr)getmem(36, sizeof(*_Pnode));
    if (_Next == _Nodeptr())
    {
        _Next = _Pnode;
        _Prev = _Pnode;
    }
    _Pnode->_Next = _Next;
    _Pnode->_Prev = _Prev;
    return (_Pnode);
}

template<class _Ty, class _Alloc>
template<class _Valty>
typename std::_List_buy<_Ty, _Alloc>::_Nodeptr
std::_List_buy<_Ty, _Alloc>::_Buynode(typename std::_List_buy<_Ty, _Alloc>::_Nodeptr _Next,
    typename std::_List_buy<_Ty, _Alloc>::_Nodeptr _Prev, _Valty &&_Val)
{
    _Nodeptr _Pnode = this->_Buynode0(_Next, _Prev);
    std::_Alloc_construct::_Fn(0, this->_Getal(), &this->_Myval(_Pnode), static_cast<_Valty &&>(_Val));
    return (_Pnode);
}

template std::_List_node<UIntPair, void *> *
std::_List_buy<UIntPair, UTCPoolAllocator<36, UplPair> >::_Buynode<UIntPair>(
    std::_List_node<UIntPair, void *> *, std::_List_node<UIntPair, void *> *, UIntPair &&);
