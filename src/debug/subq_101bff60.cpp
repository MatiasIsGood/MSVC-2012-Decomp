// Library tree-node cleanup from debug.obj: destroy the mapped stream, then release the node.
// build: ltcg /Zc:wchar_t-
#include <map>
#include <sstream>
#include "pool.h"

// Pool 48 is the ordinary heap: what it hands out goes back through free.
template<class T> class UTCPoolAllocator<48, T> {
public:
    typedef T value_type;
    typedef T *pointer;
    typedef const T *const_pointer;
    typedef T &reference;
    typedef const T &const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template<class U> struct rebind { typedef UTCPoolAllocator<48, U> other; };
    UTCPoolAllocator() {}
    template<class U> UTCPoolAllocator(const UTCPoolAllocator<48, U> &) {}
    pointer allocate(size_type n) const { return (pointer)malloc(n * sizeof(T)); }
    pointer allocate(size_type n, const void *) const { return (pointer)malloc(n * sizeof(T)); }
    void deallocate(pointer p, size_type) const { free(p); }
    size_type max_size() const { return (size_type)-1 / sizeof(T); }
    pointer address(reference r) const { return &r; }
    const_pointer address(const_reference r) const { return &r; }
    template<class U> void construct(pointer p, U &&v) const { new ((void *)p) T(std::forward<U>(v)); }
    template<class U> void destroy(U *p) const { p->~U(); }
};

struct _iobuf;

typedef std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, UTCPoolAllocator<48, wchar_t> > WStream;
typedef std::_Tree<std::_Tmap_traits<_iobuf *, WStream, std::less<_iobuf *>,
    UTCPoolAllocator<48, std::pair<_iobuf *, WStream> >, false> > StreamTree;
typedef void (StreamTree::*DestroyNodeFn)(StreamTree::_Nodeptr);

// The original leaves the value pair's destructor out of line (a call to its deleting
// destructor with a dead flags argument); this inlining limit is what keeps it out of line.
#pragma inline_depth(4)
// @ 0x101bff60 exact
template<> void StreamTree::_Destroy_if_not_nil(StreamTree::_Nodeptr _Newnode)
{
    this->_Getal().destroy(std::addressof(this->_Myval(_Newnode)));
    this->_Getal().deallocate(_Newnode, 1);
}

// The original object has this member out of line; taking its address keeps it.
struct StreamTreeAccess : StreamTree
{
    static DestroyNodeFn DestroyNode()
    {
        return static_cast<DestroyNodeFn>(&StreamTreeAccess::_Destroy_if_not_nil);
    }
};
DestroyNodeFn volatile g_destroy_node = StreamTreeAccess::DestroyNode();
