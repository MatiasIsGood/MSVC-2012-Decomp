// @ 0x101cda20 forced frame align pad
// std::_Tree_buy::_Buynode (rvalue pointer) for the LISTER_BUFFER set from list.obj.
#include <new>

class LISTER_BUFFER;

template <int Pool, class T> class UTCPoolAllocator {
public:
    template <class U> struct rebind { typedef UTCPoolAllocator<Pool, U> other; };
    // The original allocator's construct checks for a null pointer.
    template <class U> void construct(U *p, U &&v) const {
        if (p != 0)
            ::new ((void *)p) U(static_cast<U &&>(v));
    }
};

namespace std {

template <class _Value, class _Void> struct _Tree_node {
    _Tree_node *_Left;
    _Tree_node *_Parent;
    _Tree_node *_Right;
    char _Color;
    char _Isnil;
    _Value _Myval;
};

template <class _Val, class _Alloc> class _Tree_buy {
public:
    typedef _Tree_node<_Val, void *> *_Nodeptr;
    typedef typename _Alloc::template rebind<_Tree_node<_Val, void *> >::other _Node_alloc;

    _Nodeptr _Buynode0();

    template <class _Valty> _Nodeptr _Buynode(_Valty &&_Val);

    _Node_alloc &_Getal() { return *(_Node_alloc *)this; }
    char &_Color(_Nodeptr _Pnode) { return _Pnode->_Color; }
    char &_Isnil(_Nodeptr _Pnode) { return _Pnode->_Isnil; }
    _Val &_Myval(_Nodeptr _Pnode) { return _Pnode->_Myval; }
    enum { _Red = 0 };
};

} // namespace std

template <class _Val, class _Alloc>
template <class _Valty>
typename std::_Tree_buy<_Val, _Alloc>::_Nodeptr
std::_Tree_buy<_Val, _Alloc>::_Buynode(_Valty &&_Val)
{
    _Nodeptr _Pnode = this->_Buynode0();
    this->_Color(_Pnode) = this->_Red;
    this->_Isnil(_Pnode) = false;
    this->_Getal().construct(&_Pnode->_Myval, static_cast<_Valty &&>(_Val));
    return (_Pnode);
}

template std::_Tree_node<LISTER_BUFFER *, void *> *
std::_Tree_buy<LISTER_BUFFER *, UTCPoolAllocator<8, LISTER_BUFFER *> >::_Buynode<LISTER_BUFFER *>(LISTER_BUFFER *&&);
