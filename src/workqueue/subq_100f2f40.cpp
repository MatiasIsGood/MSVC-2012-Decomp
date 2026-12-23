// Library member from workqueue.obj: std::deque<tagSYMBOL *, UTCPoolAllocator<48, tagSYMBOL *> >::_Tidy.
// Only the parts of std::deque this member reaches are declared (the same way queue.cpp models it);
// empty() and pop_back() are declared but not defined, so _Tidy keeps them as calls like the original.
#include <cstddef>
#include <cstdlib>

struct tagSYMBOL;
char *getmem(unsigned pool, unsigned size);

// The allocator as this member sees it (same public name and arguments as pool.h's). Its deallocate
// gives the block back: the original calls _free on every map entry and on the map itself.
template <int Pool, class T>
class UTCPoolAllocator {
public:
    typedef T value_type;
    typedef T *pointer;
    typedef const T *const_pointer;
    typedef T &reference;
    typedef const T &const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef UTCPoolAllocator<Pool, U> other; };

    UTCPoolAllocator() {}
    template <class U> UTCPoolAllocator(const UTCPoolAllocator<Pool, U> &) {}
    pointer allocate(size_type n) const { return (pointer)getmem(Pool, n * sizeof(T)); }
    void deallocate(pointer p, size_type) const { free(p); }
    size_type max_size() const { return (size_type)-1 / sizeof(T); }
    void construct(pointer p, const T &v) const { new ((void *)p) T(v); }
    void destroy(pointer p) const { p->~T(); }
};

template <int P, class T, int Q, class U>
inline bool operator==(const UTCPoolAllocator<P, T> &, const UTCPoolAllocator<Q, U> &) { return true; }
template <int P, class T, int Q, class U>
inline bool operator!=(const UTCPoolAllocator<P, T> &, const UTCPoolAllocator<Q, U> &) { return false; }

namespace std {
struct _Container_base12 {
    void *proxy;            // 0x00
};
template <class T> struct _Deque_simple_types;
template <class Types> struct _Deque_val : _Container_base12 {
    void *map;              // 0x04
    unsigned mapSize;       // 0x08
    unsigned first;         // 0x0c
    unsigned count;         // 0x10
};
template <class T, class Alloc> struct _Deque_base_types;
template <bool, class Types> class _Deque_alloc;

template <class T, class Alloc>
class _Deque_alloc<false, _Deque_base_types<T, Alloc> >
    : public _Deque_val<_Deque_simple_types<T> > {
};

template <class T, class Alloc>
class deque : public _Deque_alloc<false, _Deque_base_types<T, Alloc> > {
public:
    typedef typename Alloc::size_type size_type;
    typedef T *pointer;
protected:
    void _Tidy();
public:
    bool empty() const;
    void pop_back();
};

template <class T, class Alloc>
void deque<T, Alloc>::_Tidy()
{
    UTCPoolAllocator<48, T *> _Almap;
    for (;;) {
        if (empty())
            break;
        pop_back();
    }
    for (size_type _Block = this->mapSize; 0 < _Block; )
    {
        if (((T **)this->map)[--_Block] != pointer())
            _Almap.deallocate(&((T **)this->map)[_Block], 4);
    }
    if (this->map != 0)
        _Almap.deallocate((T **)this->map, this->mapSize);
    this->mapSize = 0;
    this->map = 0;
}

// @ 0x100f2f40 open 77% layout: profiled original keeps the while/for tests at the top and pop_back cold; c2 rotates both loops here (also lea CSE and push edi delayed)
template class deque<tagSYMBOL *, UTCPoolAllocator<48, tagSYMBOL *> >;
}
