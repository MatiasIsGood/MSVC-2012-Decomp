// build: ltcg /Ob0 /Zc:wchar_t-
// std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>,
//     UTCPoolAllocator<48, unsigned short> >::_Tidy from context.obj.
// /Ob0 keeps the streambuf accessors (pptr, epptr, egptr, eback, setg, setp)
// as calls through the import table, as in the original. Pool 48 is the
// ordinary heap, so the buffer goes back through free.
// @ 0x101bd2a0 exact
#include <sstream>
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

    pointer allocate(size_type n) const { return (pointer)malloc(n * sizeof(T)); }
    pointer allocate(size_type n, const void *) const { return (pointer)malloc(n * sizeof(T)); }
    void deallocate(pointer p, size_type) const { free(p); }
    size_type max_size() const { return (size_type)-1 / sizeof(T); }
    pointer address(reference r) const { return &r; }
    const_pointer address(const_reference r) const { return &r; }
    void construct(pointer p, const T &v) const { new ((void *)p) T(v); }
    template <class U> void construct(pointer p, U &&v) const { new ((void *)p) T(std::forward<U>(v)); }
    template <class U> void destroy(U *p) const { p->~U(); }
};

template <int P, class T, int Q, class U>
inline bool operator==(const UTCPoolAllocator<P, T> &, const UTCPoolAllocator<Q, U> &) { return true; }
template <int P, class T, int Q, class U>
inline bool operator!=(const UTCPoolAllocator<P, T> &, const UTCPoolAllocator<Q, U> &) { return false; }

typedef std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> > ShortBuf;

namespace std {
// The count expression is kept for its calls alone; its value is discarded
// because the allocator's deallocate only frees the pointer.
template<> __declspec(noinline) void ShortBuf::_Tidy()
{
    if (_Mystate & _Allocated)
        {
        size_t _Count = (_Mysb::pptr() != 0 ? _Mysb::epptr() : _Mysb::egptr()) - _Mysb::eback();
        free(_Mysb::eback());
        (void)_Count;
        }
    _Mysb::setg(0, 0, 0);
    _Mysb::setp(0, 0);
    _Seekhigh = 0;
    _Mystate &= ~_Allocated;
}
}

struct ShortBufAccess : ShortBuf {
    void Tidy() { _Tidy(); }
};

void UseTidy(ShortBufAccess *b) { b->Tidy(); }
