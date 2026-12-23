// build: ltcg
// @ 0x102383e0 exact
#include <string>

template <int Pool, class T> class UTCPoolAllocator {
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
    void deallocate(pointer, size_type) const {}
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

// The original keeps _Tidy out of line in this instantiation.
template <> __declspec(noinline) void
std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<8, char> >::_Tidy(bool, unsigned);

template class std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<8, char> >;
