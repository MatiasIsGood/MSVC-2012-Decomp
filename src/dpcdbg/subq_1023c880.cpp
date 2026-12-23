// build: ltcg /EHs-c-
// std::_Tree_buy::_Buynode (rvalue pair) for the LocalSymInfo map from dpcdbg.obj.
// The std classes are declared here by hand so that the pair constructor and
// _Alloc_construct::_Fn stay out-of-line calls, as in the original.
#include <new>

struct LocalSymInfo {
    unsigned field_0;
    void *ranges[3];
    LocalSymInfo();
    LocalSymInfo(const LocalSymInfo &);
};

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

template<class _Ty1, class _Ty2> struct pair {
    _Ty1 first;
    _Ty2 second;
    template<class _Other1, class _Other2>
    __declspec(noinline) __declspec(nothrow) pair(pair<_Other1, _Other2> &&, void ** = 0);
};

template<class _Ty1, class _Ty2>
template<class _Other1, class _Other2>
__declspec(noinline) pair<_Ty1, _Ty2>::pair(pair<_Other1, _Other2> &&_Right, void **)
    : first(_Right.first), second(_Right.second)
{
}

struct _Alloc_construct {
    template<class _Ty, class _Objty, class _Uty>
    static __declspec(noinline) void _Fn(_Wrap_int, _Ty &, _Objty *, _Uty &&);
};

template<class _Ty, class _Objty, class _Uty>
__declspec(noinline) void _Alloc_construct::_Fn(_Wrap_int, _Ty &, _Objty *_Ptr, _Uty &&_Val)
{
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

typedef UTCPoolAllocator<8, std::_Tree_node<std::pair<const unsigned char * const, LocalSymInfo>, void *> > LocalSymNodeAlloc;

template<class _Val, class _Alloc>
typename std::_Tree_buy<_Val, _Alloc>::_Nodeptr std::_Tree_buy<_Val, _Alloc>::_Buynode0()
{
    _Nodeptr _Pnode = (_Nodeptr)getmem(8, sizeof(*_Pnode));
    _Pnode->_Left = _Pnode;
    _Pnode->_Parent = _Pnode;
    _Pnode->_Right = _Pnode;
    return (_Pnode);
}

// @ 0x1023c880 exact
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

template std::_Tree_node<std::pair<const unsigned char * const, LocalSymInfo>, void *> *
std::_Tree_buy<std::pair<const unsigned char * const, LocalSymInfo>,
    UTCPoolAllocator<8, std::pair<const unsigned char *, LocalSymInfo> > >::_Buynode<std::pair<const unsigned char *, LocalSymInfo> >(
        std::pair<const unsigned char *, LocalSymInfo> &&);
