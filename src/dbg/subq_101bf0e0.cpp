// build: ltcg
// @ 0x101bf0e0 forced frame align pad
// std::vector<unsigned long, UTCPoolAllocator<8, unsigned long> >::push_back(const unsigned long &)
// from dbg.obj. The std pieces are declared by hand so the calls keep the original's ICF-folded
// names: vector<unsigned long, UTCPoolAllocator<4, ...> >::_Inside, vector<unsigned long,
// UTCPoolAllocator<8, ...> >::_Reserve, and the allocator's construct, which stays out of line
// and does not read `this`.
#include <new>
#include <utility>

template <class T> class UTCPoolAllocatorBase {
public:
    typedef T *pointer;
    template <class U> __declspec(noinline) void construct(pointer const p, U &&value) const
    { new ((void *)p) T(std::forward<U>(value)); }
    __declspec(noinline) void construct(pointer const p, const T &value) const
    { new ((void *)p) T(value); }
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
    bool _Inside(const _Ty *) const;
    void _Reserve(unsigned);
public:
    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
    void push_back(const _Ty &);
};

}

void std::vector<unsigned long, UTCPoolAllocator<8, unsigned long> >::push_back(const unsigned long &_Val)
{
    if (((const vector<unsigned long, UTCPoolAllocator<4, unsigned long> > *)this)->_Inside(&_Val))
    {
        unsigned _Idx = (unsigned)(&_Val - _Myfirst);
        if (_Mylast == _Myend)
            _Reserve(1);
        this->construct(_Mylast, _Myfirst[_Idx]);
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
