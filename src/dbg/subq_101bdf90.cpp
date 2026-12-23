// build: ltcg
// @ 0x101bdf90 exact
// std::_Alloc_construct::_Fn constructing a symbol-name map node (dbg.obj).
// The std pieces are declared here so that the pair converting constructor stays
// a call, as in the original; only what this one instantiation needs is declared.
#include <new>

struct tagSYMBOL;

namespace std {

template <class T> class allocator {
public:
    typedef T value_type;
    typedef T *pointer;
    typedef const T *const_pointer;
    typedef T &reference;
    typedef const T &const_reference;
    typedef unsigned int size_type;
    typedef int difference_type;
    template <class U> struct rebind { typedef allocator<U> other; };
    allocator() {}
    template <class U> allocator(const allocator<U> &) {}
};

template <class T, class A = allocator<T> > class vector {
public:
    vector() {}
    vector(const vector &) {}
    vector(vector &&) {}
    ~vector() {}
    vector &operator=(const vector &) { return *this; }
};

template <class T1, class T2> struct pair {
    T1 first;
    T2 second;
    pair() : first(), second() {}
    pair(const pair &) {}
    template <class O1, class O2>
    __declspec(noinline)
    pair(pair<O1, O2> &&_Right, void ** = 0)
        : first(static_cast<O1 &&>(_Right.first)), second(static_cast<O2 &&>(_Right.second)) {}
};

template <class _Value_type, class _Voidptr = void *> struct _Tree_node {
    _Value_type _Myval;
};

struct _Alloc_construct {
    template <class _Alloc, class _Ty, class _Ty2>
    static void _Fn(_Wrap_int, _Alloc &, _Ty *_Ptr, _Ty2 &&_Val) {
        if (_Ptr)
            ::new (static_cast<void *>(_Ptr)) _Ty(static_cast<_Ty2 &&>(_Val));
    }
};

}

template <int Pool, class T> class UTCPoolAllocator {
public:
    typedef T value_type;
    typedef T *pointer;
    UTCPoolAllocator() {}
    template <class U> UTCPoolAllocator(const UTCPoolAllocator<Pool, U> &) {}
};

typedef UTCPoolAllocator<4, std::_Tree_node<std::pair<tagSYMBOL *const, std::vector<unsigned long> >, void *> > NodeAlloc;
typedef std::pair<tagSYMBOL *const, std::vector<unsigned long> > NodeValue;
typedef std::pair<tagSYMBOL *, std::vector<unsigned long> > PairValue;

template void std::_Alloc_construct::_Fn<NodeAlloc, NodeValue, PairValue>(std::_Wrap_int, NodeAlloc &, NodeValue *, PairValue &&);
