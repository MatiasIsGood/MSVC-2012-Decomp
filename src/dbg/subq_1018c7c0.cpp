// build: ltcg
// std::vector<std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> >,
//             UTCPoolAllocator<4, std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > > >::_Reallocate
// from dbg.obj. Hand-declared std pieces: the original calls _Umove, size, _Destroy_range and the
// imported _Container_base0::_Orphan_all out of line.
#include <new>

namespace std {

struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};

template <class T, class A> class vector;
template <class T, class A> void _Destroy_range(T *_First, T *_Last, A &_Al);

template <class T, class A>
class vector : public _Container_base0 {
public:
    typedef T *pointer;
    typedef unsigned size_type;
    __declspec(noinline) size_type size() const;
    ~vector() { if (this->_Myfirst) A().deallocate(this->_Myfirst, this->_Myend - this->_Myfirst); }
protected:
    pointer _Myfirst;
    pointer _Mylast;
    pointer _Myend;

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
__declspec(noinline) void _Destroy_range(T *_First, T *_Last, A &_Al)
{
    for (; _First != _Last; ++_First)
        _Al.destroy(_First);
}

template <class T, class A>
void vector<T, A>::_Reallocate(size_type _Count)
{
    pointer _Ptr = A().allocate(_Count);
    _Umove(this->_Myfirst, this->_Mylast, _Ptr);
    size_type _Size = size();
    if (this->_Myfirst != pointer())
        {	// destroy and deallocate old array
        _Destroy_range(this->_Myfirst, this->_Mylast, A());
        A().deallocate(this->_Myfirst, this->_Myend - this->_Myfirst);
        }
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
    void destroy(T *p) const { p->~T(); }
};

// @ 0x1018c7c0 open 81% other: the original's cold _Destroy_range call materializes dead arguments (push [ebp+8], edx=_Mylast, push ecx) and sits in a moved-away cold piece; ours pushes one dead arg only and stays inline
template void std::vector<std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> >,
                          UTCPoolAllocator<4, std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > > >::_Reallocate(unsigned);
