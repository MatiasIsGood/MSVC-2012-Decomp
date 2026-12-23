// build: ltcg
// @ 0x10130940 forced 0,1,5,7,8,9,6/2,3,4; frame align pad
// std::vector<unsigned int, UTCPoolAllocator<38, unsigned int> >::push_back(const unsigned int &)
// from typeSysBuild.obj. The std pieces are declared by hand so the calls keep the
// original's ICF-folded names: the allocator's construct in the aliasing path stays out
// of line, and _Reserve is a constant-argument clone that never reads its count.
#include <new>
#include <utility>

template <class T> class UTCPoolAllocatorBase {
public:
    typedef T *pointer;
    template <class U> void construct(pointer const p, U &&value) const
    { if (p) new ((void *)p) T(std::forward<U>(value)); }
    void construct(pointer const p, const T &value) const
    { if (p) new ((void *)p) T(value); }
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
};

namespace std {

template<class _Ty, class _Alloc> class vector : public _Alloc {
    template<class, class> friend class vector;
protected:
    bool _Inside(const _Ty *_Ptr) const
    { return (_Ptr < _Mylast && _Myfirst <= _Ptr); }
    void _Reserve(unsigned);
public:
    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
    void push_back(const _Ty &);
};

template<class _Ty> class allocator {
public:
    typedef _Ty value_type;
    void construct(_Ty *, const _Ty &);
};

}

__declspec(noinline) void std::allocator<unsigned int>::construct(unsigned int *_Ptr, const unsigned int &_Val)
{
    ::new ((void *)_Ptr) unsigned int(_Val);
}

void std::vector<unsigned int, UTCPoolAllocator<38, unsigned int> >::push_back(const unsigned int &_Val)
{
    if (_Inside(&_Val))
    {
        unsigned _Idx = (unsigned)(&_Val - _Myfirst);
        if (_Mylast == _Myend)
            _Reserve(1);
        ((std::allocator<unsigned int> *)this)->construct(_Mylast, _Myfirst[_Idx]);
        ++_Mylast;
    }
    else
    {
        if (_Mylast == _Myend)
            _Reserve(1);
        this->construct(_Mylast, _Val);
        ++_Mylast;
    }
}

template<class _Ty, class _Alloc>
__declspec(noinline) void std::vector<_Ty, _Alloc>::_Reserve(unsigned)
{
    // constant-count clone: the count is never read; the three fields may change
    _Ty *p = _Myfirst;
    _Myend = p + 1;
    _Mylast = p;
    _Myfirst = p;
}
