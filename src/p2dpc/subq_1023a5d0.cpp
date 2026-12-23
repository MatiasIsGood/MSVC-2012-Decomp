// build: ltcg
// @ 0x1023a5d0 forced frame align pad
// std::vector<sub_match<const char *>, UTCPoolAllocator<8, ...>>::_Reallocate from p2dpc.obj.
// Hand-declared std pieces: the original calls _Umove, size and the imported
// _Container_base0::_Orphan_all out of line.
#include <new>

namespace std {

// Same name, size (12) and layout role as the real element.
template <class BidIt>
class sub_match {
public:
    BidIt first;
    BidIt second;
    bool matched;
};

struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};

template <class T, class A>
class vector : public _Container_base0 {
public:
    typedef T *pointer;
    typedef unsigned size_type;
    __declspec(noinline) size_type size() const;
protected:
    pointer _Myfirst;
    pointer _Mylast;
    pointer _Myend;
    A _Alval;

    template <class Iter> pointer _Umove(Iter _First, Iter _Last, pointer _Ptr);
    void _Reallocate(size_type _Count);
    template <class U, class B> friend class vector;
};

template <class T, class A>
__declspec(noinline) typename vector<T, A>::size_type vector<T, A>::size() const
{
    return this->_Mylast - this->_Myfirst;
}

template <class T, class A>
template <class Iter>
__declspec(noinline) typename vector<T, A>::pointer vector<T, A>::_Umove(Iter _First, Iter _Last, pointer _Ptr)
{
    for (; _First != _Last; ++_First, ++_Ptr)
        new ((void *)_Ptr) T(*_First);
    return _Ptr;
}

template <class T, class A>
void vector<T, A>::_Reallocate(size_type _Count)
{
    pointer _Ptr = this->_Alval.allocate(_Count);
    _Umove(this->_Myfirst, this->_Mylast, _Ptr);
    size_type _Size = size();
    this->_Orphan_all();
    this->_Myend = _Ptr + _Count;
    this->_Mylast = _Ptr + _Size;
    this->_Myfirst = _Ptr;
}

} // namespace std

char *__fastcall getmem(unsigned pool, unsigned size);

template <int Pool, class T>
class UTCPoolAllocator {
public:
    typedef T value_type;
    typedef T *pointer;
    typedef unsigned size_type;
    template <class U> struct rebind { typedef UTCPoolAllocator<Pool, U> other; };

    UTCPoolAllocator() {}
    template <class U> UTCPoolAllocator(const UTCPoolAllocator<Pool, U> &) {}
    pointer allocate(size_type n) const { return (pointer)getmem(Pool, n * sizeof(T)); }
    void deallocate(pointer, size_type) const {}     // a pool is freed as a whole
};

template void std::vector<std::sub_match<const char *>,
                          UTCPoolAllocator<8, std::sub_match<const char *> > >::_Reallocate(unsigned);
