// build: ltcg
// @ 0x101323f0 forced 0,1,5,7,8,9,6/2,3,4; frame align pad
// std::vector<TypeSystem::MergedTR, UTCPoolAllocator<37, TypeSystem::MergedTR> >::push_back
// from typeSysBuild.obj. The std pieces are declared by hand so the calls keep the
// original's ICF-folded names: _Reserve, and the pool allocator's construct for
// TypeSystem::OriginalTR, which stays out of line and does not read `this`.
// The original inlined construct only in the hot non-element path.
#include <new>
#include <utility>

namespace TypeSystem {
struct MergedTR {
    unsigned field_0;
    unsigned field_4;
};
struct OriginalTR {
    int field_0;
    int field_4;
};
}

template <class T> class UTCPoolAllocatorBase {
public:
    __declspec(noinline) void construct(T *const p, const T &value) const;
};

template <class T> void UTCPoolAllocatorBase<T>::construct(T *const p, const T &value) const
{
    new ((void *)p) T(value);
}

template <int Pool, class T> class UTCPoolAllocator : public UTCPoolAllocatorBase<T> {
public:
    typedef T value_type;
    typedef T *pointer;
    typedef unsigned int size_type;
    template <class U> struct rebind { typedef UTCPoolAllocator<Pool, U> other; };
    UTCPoolAllocator() {}
    template <class U> UTCPoolAllocator(const UTCPoolAllocator<Pool, U> &) {}
};

namespace std {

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

void std::vector<TypeSystem::MergedTR, UTCPoolAllocator<37, TypeSystem::MergedTR> >::push_back(const TypeSystem::MergedTR &_Val)
{
    if (_Inside(&_Val))
    {
        unsigned _Idx = (unsigned)(&_Val - _Myfirst);
        if (_Mylast == _Myend)
            _Reserve(1);
        ((UTCPoolAllocatorBase<TypeSystem::OriginalTR> &)*this).construct(
            (TypeSystem::OriginalTR *)_Mylast, *(const TypeSystem::OriginalTR *)&_Myfirst[_Idx]);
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
