// @ 0x101bd330 open 92%
// std::_Tree<...>::erase(const_iterator) for the diagnostic stream map in
// context.obj: map<_iobuf *, basic_stringstream<unsigned short,
// char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> >,
// less<_iobuf *>, UTCPoolAllocator<48, pair<_iobuf *,
// basic_stringstream<...> > > >.
#include <stdlib.h>
#include <sstream>
#include <map>
#include "pool.h"

// Pool 48 is the ordinary heap in context.obj: what it hands out goes back
// through free.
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

typedef std::basic_stringstream<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> > Stream;

typedef std::map<_iobuf *, Stream, std::less<_iobuf *>,
    UTCPoolAllocator<48, std::pair<_iobuf *, Stream> > > StreamMap;

void subq_101bd330_probe(StreamMap *m, StreamMap::const_iterator it)
{
    m->erase(it);
}
