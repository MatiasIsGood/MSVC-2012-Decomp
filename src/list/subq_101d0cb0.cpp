// build: /D_HAS_EXCEPTIONS=0 ltcg
// @ 0x101d0cb0 exact
// std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<48, char> >::_Copy
#include <string>
#include <utility>

void *__fastcall p2malloc(unsigned);

// list.obj's pool allocator allocates through p2malloc, and its construct tests the target pointer.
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
    pointer allocate(size_type n) const { return (pointer)p2malloc(n * sizeof(T)); }
    pointer allocate(size_type n, const void *) const { return (pointer)p2malloc(n * sizeof(T)); }
    void deallocate(pointer, size_type) const {}
    size_type max_size() const { return (size_type)-1 / sizeof(T); }
    pointer address(reference r) const { return &r; }
    const_pointer address(const_reference r) const { return &r; }
    void construct(pointer p, const T &v) const { if (p != 0) new ((void *)p) T(v); }
    template <class U> void construct(pointer p, U &&v) const { if (p != 0) new ((void *)p) T(std::forward<U>(v)); }
    void destroy(pointer p) const { p->~T(); }
};
template <int P, class T, int Q, class U>
inline bool operator==(const UTCPoolAllocator<P, T> &, const UTCPoolAllocator<Q, U> &) { return true; }
template <int P, class T, int Q, class U>
inline bool operator!=(const UTCPoolAllocator<P, T> &, const UTCPoolAllocator<Q, U> &) { return false; }

typedef std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<48, char> > ListerString;

// Keep _Tidy out of line, as it is in the original (its body is not compared here).
template <> __declspec(noinline) void ListerString::_Tidy(bool _Built, unsigned int _Newsize)
{
    if (_Built && this->_BUF_SIZE <= this->_Myres) {
        pointer _Ptr = this->_Bx._Ptr;
        this->_Getal().destroy(&this->_Bx._Ptr);
        if (0 < _Newsize)
            std::char_traits<char>::copy(this->_Bx._Buf, _Ptr, _Newsize);
        this->_Getal().deallocate(_Ptr, this->_Myres + 1);
    }
    this->_Myres = this->_BUF_SIZE - 1;
    _Eos(_Newsize);
}

template class std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<48, char> >;
