// build: ltcg
// @ 0x101c0160 forced shrinkwrap off
// std::basic_string<unsigned short, std::char_traits<unsigned short>,
// UTCPoolAllocator<48, unsigned short> >::_Tidy, from debug.obj.
#include <string>
#include <cstdlib>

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

    pointer allocate(size_type) const { return (pointer)0; }
    void deallocate(pointer p, size_type) const { free(p); }
    size_type max_size() const { return (size_type)-1 / sizeof(T); }
    pointer address(reference r) const { return &r; }
    const_pointer address(const_reference r) const { return &r; }
    template <class U> void construct(U *p, U &&v) const
    {
        if (p != 0)
            ::new ((void *)p) U(std::forward<U>(v));
    }
    template <class U> void destroy(U *p) const { p->~U(); }
};

template <int P, class T, int Q, class U>
inline bool operator==(const UTCPoolAllocator<P, T> &, const UTCPoolAllocator<Q, U> &) { return true; }
template <int P, class T, int Q, class U>
inline bool operator!=(const UTCPoolAllocator<P, T> &, const UTCPoolAllocator<Q, U> &) { return false; }

typedef std::basic_string<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> > UString;

// Odr-use keeps the out-of-line _Tidy in the linked image.
void (UString::*g_tidy)(bool, unsigned) = &UString::_Tidy;
