// @ 0x100fe930 exact
// std::_Uninit_fill_n filling the bucket vector of dbg.obj's string-offset hash table
// (vector<_List_unchecked_iterator<...>, _Wrap_alloc<UTCPoolAllocator<4, ...>>>).
// The library is built with exceptions off, and the pool allocator's construct is kept out
// of line at 0x100f2610 (shared with allocator<unsigned int>::construct), so it forwards there.
#define _HAS_EXCEPTIONS 0
#include <unordered_map>
#include <utility>

__declspec(noinline) void __stdcall sub_100f2610(unsigned *dest, const unsigned &value)
{
    *dest = value;
}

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
    pointer allocate(size_type n) const { return (pointer)::operator new(n * sizeof(T)); }
    void deallocate(pointer p, size_type) const { ::operator delete(p); }
    size_type max_size() const { return (size_type)-1 / sizeof(T); }
    pointer address(reference r) const { return &r; }
    const_pointer address(const_reference r) const { return &r; }
    void construct(pointer p, const T &v) const { sub_100f2610((unsigned *)p, *(const unsigned *)&v); }
    void destroy(pointer p) const { p->~T(); }
};

template <int P, class T, int Q, class U>
inline bool operator==(const UTCPoolAllocator<P, T> &, const UTCPoolAllocator<Q, U> &) { return true; }
template <int P, class T, int Q, class U>
inline bool operator!=(const UTCPoolAllocator<P, T> &, const UTCPoolAllocator<Q, U> &) { return false; }

namespace Stl {
class ByteStringHash {
public:
    size_t operator()(const char *text) const { return (size_t)text; }
};
struct ByteStringEqualTo {
    bool operator()(const char *left, const char *right) const { return left == right; }
};
} // namespace Stl

template class std::unordered_map<const char *, unsigned, Stl::ByteStringHash, Stl::ByteStringEqualTo,
    UTCPoolAllocator<4, std::pair<const char *, unsigned> > >;
