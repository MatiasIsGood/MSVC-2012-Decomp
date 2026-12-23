// build: ltcg
// @ 0x10053e90 forced 0,1,5,7,8,9,6/2,3,4; frame align pad
// std::vector<TypeSystem::Vftable *, UTCPoolAllocator<8, TypeSystem::Vftable *> >::push_back(
//     TypeSystem::Vftable * const &) from typeSysInterface.obj. The std pieces are declared by
// hand so the calls keep the original's ICF-folded names: _Reserve, and
// allocator<unsigned int>::construct (the pool allocator's construct body, kept under that
// COMDAT name by the original link), which stays out of line and does not read `this`.
// The original inlined construct only in the hot non-element path.
#include <new>
#include <utility>

namespace TypeSystem { struct Vftable; }

template <int Pool, class T> class UTCPoolAllocator {
public:
    typedef T value_type;
    typedef T *pointer;
    typedef unsigned int size_type;
    template <class U> struct rebind { typedef UTCPoolAllocator<Pool, U> other; };
    UTCPoolAllocator() {}
    template <class U> UTCPoolAllocator(const UTCPoolAllocator<Pool, U> &) {}
};

namespace std {

template <class T> class allocator {
public:
    typedef T *pointer;
    __declspec(noinline) void construct(pointer p, const T &value);
};

template <class T> __declspec(noinline) void allocator<T>::construct(pointer p, const T &value)
{
    new ((void *)p) T(value);
}

template<class _Ty, class _Alloc> class vector : public _Alloc {
    template<class, class> friend class vector;
protected:
    bool _Inside(const _Ty * _Ptr) const { return _Ptr < _Mylast && _Myfirst <= _Ptr; }
    void _Reserve(unsigned);
public:
    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
    void push_back(const _Ty &);
};

}

void std::vector<TypeSystem::Vftable *, UTCPoolAllocator<8, TypeSystem::Vftable *> >::push_back(TypeSystem::Vftable * const &_Val)
{
    if (_Inside(&_Val))
    {
        unsigned _Idx = (unsigned)(&_Val - _Myfirst);
        if (_Mylast == _Myend)
            _Reserve(1);
        // the original's construct COMDAT kept vector<unsigned int>'s allocator name
        ((std::allocator<unsigned int> &)*this).construct((unsigned int *)_Mylast, *(const unsigned int *)&_Myfirst[_Idx]);
        ++_Mylast;
    }
    else
    {
        if (_Mylast == _Myend)
            _Reserve(1);
        if (_Mylast != 0)
            *_Mylast = _Val;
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
