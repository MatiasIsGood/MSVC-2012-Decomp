// std::_Tree_buy::_Buynode (lvalue pointer) from rgn.obj.
// The std classes are declared by hand so that _Buynode0 stays an out-of-line
// call while the pool allocator's construct inlines to a null-checked copy.
#include <new>

template<int Pool, class T> class UTCPoolAllocator {
public:
    template<class U> struct rebind { typedef UTCPoolAllocator<Pool, U> other; };
};

char *getmem(unsigned pool, unsigned size);

namespace std {

template<class _Value, class _Void> struct _Tree_node {
    _Tree_node *_Left;
    _Tree_node *_Parent;
    _Tree_node *_Right;
    char _Color;
    char _Isnil;
    _Value _Myval;
};

struct _Alloc_construct {
    template<class _Ty, class _Objty, class _Uty>
    static void _Fn(_Wrap_int, _Ty &, _Objty *, _Uty &&);
};

template<class _Ty, class _Objty, class _Uty>
void _Alloc_construct::_Fn(_Wrap_int, _Ty &, _Objty *_Ptr, _Uty &&_Val)
{
    if (_Ptr != 0)
        ::new ((void *)_Ptr) _Objty(static_cast<_Uty &&>(_Val));
}

template<class _Val, class _Alloc> class _Tree_buy {
public:
    typedef _Tree_node<_Val, void *> *_Nodeptr;
    typedef typename _Alloc::template rebind<_Tree_node<_Val, void *> >::other _Node_alloc;

    _Nodeptr _Buynode0();

    template<class _Valty>
    _Nodeptr _Buynode(_Valty &&_Val);

    _Node_alloc &_Getal() { return *(_Node_alloc *)this; }
    char &_Color(_Nodeptr _Pnode) { return _Pnode->_Color; }
    char &_Isnil(_Nodeptr _Pnode) { return _Pnode->_Isnil; }
    _Val &_Myval(_Nodeptr _Pnode) { return _Pnode->_Myval; }
    enum { _Red = 0 };
};

} // namespace std

struct tagLOCBLK;

template<class _Val, class _Alloc>
typename std::_Tree_buy<_Val, _Alloc>::_Nodeptr std::_Tree_buy<_Val, _Alloc>::_Buynode0()
{
    _Nodeptr _Pnode = (_Nodeptr)getmem(0, sizeof(*_Pnode));
    _Pnode->_Left = _Pnode;
    _Pnode->_Parent = _Pnode;
    _Pnode->_Right = _Pnode;
    return (_Pnode);
}

// @ 0x100fe110 forced frame align pad
template<class _Val, class _Alloc>
template<class _Valty>
typename std::_Tree_buy<_Val, _Alloc>::_Nodeptr
std::_Tree_buy<_Val, _Alloc>::_Buynode(_Valty &&_Val)
{
    _Nodeptr _Pnode = this->_Buynode0();
    this->_Color(_Pnode) = this->_Red;
    this->_Isnil(_Pnode) = false;
    std::_Alloc_construct::_Fn(0, this->_Getal(), &_Pnode->_Myval, static_cast<_Valty &&>(_Val));
    return (_Pnode);
}

template std::_Tree_node<tagLOCBLK *, void *> *
std::_Tree_buy<tagLOCBLK *, UTCPoolAllocator<0, tagLOCBLK *> >::_Buynode<tagLOCBLK * const &>(
        tagLOCBLK * const &);
