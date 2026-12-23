// @ 0x1014ec20 exact
// build: ltcg
#include <new>
// std::_Uninit_fill_n<unsigned char *, unsigned, unsigned char, UTCPoolAllocator<8, unsigned char>, unsigned char>
// (nonscalar tag) from misc.obj: the fill loop of vector<unsigned char, UTCPoolAllocator<8, unsigned char> >.
// The construct the original keeps in the loop is std::allocator<char>::construct<char, char &>
// (misc/library_allocator.cpp, 0x1014ec40), declared here so the call site is that same symbol.
namespace std {

struct _Nonscalar_ptr_iterator_tag {};

template <class _Alloc> struct _Wrap_alloc : public _Alloc {};

template <class T> class allocator {
public:
    typedef T value_type;
    template <class _Objty, class _Ty1>
    __declspec(noinline) void construct(_Objty *_Ptr, _Ty1 &&_Val)
    { ::new ((void *)_Ptr) _Objty(_Val); }
};

}

char *getmem(unsigned pool, unsigned size);

template <class T> class UTCPoolAllocatorBase {
public:
    typedef T *pointer;
    template <class U> __forceinline void construct(pointer const p, U &&value) const
    { std::allocator<char>().construct((char *)p, (char &)value); }
    void destroy(pointer p) const { p->~T(); }
};

template <int Pool, class T> class UTCPoolAllocator : public UTCPoolAllocatorBase<T> {
public:
    typedef T value_type;
    typedef T *pointer;
    typedef const T *const_pointer;
    typedef T &reference;
    typedef const T &const_reference;
    typedef unsigned int size_type;
    typedef int difference_type;
    template <class U> struct rebind { typedef UTCPoolAllocator<Pool, U> other; };
    UTCPoolAllocator() {}
    template <class U> UTCPoolAllocator(const UTCPoolAllocator<Pool, U> &) {}
    pointer allocate(size_type n) const { return (pointer)getmem(Pool, n * sizeof(T)); }
    pointer allocate(size_type n, const void *) const { return (pointer)getmem(Pool, n * sizeof(T)); }
    void deallocate(pointer, size_type) const {}
    size_type max_size() const { return (size_type)-1 / sizeof(T); }
};

namespace std {

template <class FwdIt, class Diff, class Tval, class Alloc, class Valty>
void _Uninit_fill_n(FwdIt _First, Diff _Count, const Tval *_Pval, _Wrap_alloc<Alloc> &_Al,
    Valty *, _Nonscalar_ptr_iterator_tag)
{
    for (; 0 < _Count; --_Count, ++_First)
        _Al.construct(_First, *_Pval);
}

}

void force()
{
    std::_Wrap_alloc<UTCPoolAllocator<8, unsigned char> > al;
    typedef void (*UninitFill)(unsigned char *, unsigned int, unsigned char const *,
        std::_Wrap_alloc<UTCPoolAllocator<8, unsigned char> > &, unsigned char *, std::_Nonscalar_ptr_iterator_tag);
    UninitFill fill = &std::_Uninit_fill_n<unsigned char *, unsigned int, unsigned char, UTCPoolAllocator<8, unsigned char>, unsigned char>;
    fill(0, 0, 0, al, 0, std::_Nonscalar_ptr_iterator_tag());
}
