// build: /D_HAS_EXCEPTIONS=0 ltcg
// @ 0x10238e00 forced frame align pad
// std::basic_string<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<8, unsigned short> >::_Copy
#include <string>
#include <utility>

char *__fastcall getmem(unsigned pool, unsigned size);

// p2dpc.obj's pool allocator allocates through getmem and its construct tests the target pointer.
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
    pointer allocate(size_type n, const void *) const { return (pointer)getmem(Pool, n * sizeof(T)); }
    void deallocate(pointer, size_type) const {}     // a pool is freed as a whole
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

typedef std::basic_string<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<8, unsigned short> > UString;

namespace std {
// The original keeps the _Tidy call; a noinline specialization stops the inliner from folding it in.
template<> __declspec(noinline) void UString::_Tidy(bool _Built, size_type _Newsize)
{   // initialize buffer, deallocating any storage
    if (!_Built)
        ;
    else if (this->_BUF_SIZE <= this->_Myres)
        {   // copy any leftovers to small buffer and deallocate
        pointer _Ptr = this->_Bx._Ptr;
        this->_Getal().destroy(&this->_Bx._Ptr);
        if (0 < _Newsize)
            traits_type::copy(this->_Bx._Buf, _Ptr, _Newsize);
        this->_Getal().deallocate(_Ptr, this->_Myres + 1);
        }
    this->_Myres = this->_BUF_SIZE - 1;
    _Eos(_Newsize);
}
}

template class std::basic_string<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<8, unsigned short> >;
