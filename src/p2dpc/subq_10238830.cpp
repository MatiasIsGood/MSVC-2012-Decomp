// build: ltcg
// std::_Tree_alloc<0, ...>::_Buyheadnode for the p2dpc map, hand-declared so the
// node allocator's allocate() stays out of line as in the original.
#include <new>

struct ptrInfo;

namespace std {
template<class K, class V> struct pair;
template<class T, class A> struct _Tree_base_types { typedef T value_type; };
template<class T, class P> struct _Tree_node {
    _Tree_node *_Left;
    _Tree_node *_Parent;
    _Tree_node *_Right;
    char _Color;
    char _Isnil;
};
template<bool, class Types> class _Tree_alloc;
template<class T, class A> class _Tree_alloc<false, _Tree_base_types<T, A> > {
public:
    typedef _Tree_node<T, void *> *_Nodeptr;
    _Nodeptr _Buyheadnode();
};
}

char *getmem(unsigned pool, unsigned size);

template<int Pool, class T>
class UTCPoolAllocator {
public:
    typedef T value_type;
    template <class U> struct rebind { typedef UTCPoolAllocator<Pool, U> other; };
    __declspec(noinline) T *allocate(unsigned n) const;
    void deallocate(T *, unsigned) const {}
    template <class U, class V> void construct(U *p, V &&v) const { ::new ((void *)p) U(static_cast<V &&>(v)); }
};

template<int Pool, class T>
__declspec(noinline) T *UTCPoolAllocator<Pool, T>::allocate(unsigned n) const
{
    return (T *)getmem(Pool, n * sizeof(T));
}

template<class T, class A>
std::_Tree_node<T, void *> *std::_Tree_alloc<false, std::_Tree_base_types<T, A> >::_Buyheadnode()
{
    typedef _Tree_node<T, void *> _Node;
    typedef typename A::template rebind<_Node>::other _Alnod;
    _Node *_Pnode = _Alnod().allocate(1);
    _Alnod().construct(&_Pnode->_Left, _Pnode);
    _Alnod().construct(&_Pnode->_Parent, _Pnode);
    _Alnod().construct(&_Pnode->_Right, _Pnode);
    _Pnode->_Color = 1;
    _Pnode->_Isnil = 1;
    return _Pnode;
}

typedef std::_Tree_alloc<false, std::_Tree_base_types<
    std::pair<const unsigned, ptrInfo>,
    UTCPoolAllocator<0, std::pair<unsigned, ptrInfo> > > > HeadAlloc;

template std::_Tree_node<std::pair<const unsigned, ptrInfo>, void *> *
HeadAlloc::_Buyheadnode();

// @ 0x10238830 forced frame align pad
