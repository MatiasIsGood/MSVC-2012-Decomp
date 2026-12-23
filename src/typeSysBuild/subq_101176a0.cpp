// @ 0x101176a0 forced 0,1,5,7,8,9,6/2,3,4; frame align pad
// build: ltcg
// std::vector<TypeSystem::VftableSlot *, UTCPoolAllocator<34, TypeSystem::VftableSlot *> >::push_back
// from typeSysBuild.obj. The std pieces are declared by hand so the cold path keeps the
// original's ICF-folded name allocator<unsigned int>::construct.
#include <new>

namespace TypeSystem {
struct VftableSlot;
}
using TypeSystem::VftableSlot;

template <int Pool, class T>
class UTCPoolAllocator {
public:
    typedef T value_type;
    typedef T *pointer;
    typedef unsigned size_type;
    template <class U> struct rebind { typedef UTCPoolAllocator<Pool, U> other; };
    UTCPoolAllocator() {}
    template <class U> UTCPoolAllocator(const UTCPoolAllocator<Pool, U> &) {}
    pointer allocate(size_type n) const;
    void deallocate(pointer, size_type) const {}
    void construct(pointer p, const T &v) const { if (p) *p = v; }
    void destroy(pointer) const {}
};

namespace std {

template <class _Ty, class _Alloc> class vector {
protected:
    bool _Inside(const _Ty *_Ptr) const { return _Ptr < _Mylast && _Myfirst <= _Ptr; }
    void _Reserve(unsigned);
public:
    template <class, class> friend class vector;
    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
    _Alloc _Alval;
    void push_back(const _Ty &);
};

template <class _Ty> class allocator {
public:
    typedef _Ty value_type;
    __declspec(noinline) void construct(_Ty *, const _Ty &);
};

} // namespace std

template <class _Ty>
__declspec(noinline) void std::allocator<_Ty>::construct(_Ty *p, const _Ty &v)
{
    ::new ((void *)p) _Ty(v);
}

typedef std::vector<TypeSystem::VftableSlot *, UTCPoolAllocator<34, TypeSystem::VftableSlot *> > Vvs;

// The link's _Reserve clone for the constant 1 push_back passes: the count is folded,
// so the argument is never read.
template <>
__declspec(noinline) void Vvs::_Reserve(unsigned int)
{
    TypeSystem::VftableSlot **p = _Myfirst;
    _Myend = p + 1;
    _Mylast = p;
}

template <>
void Vvs::push_back(TypeSystem::VftableSlot *const &_Val)
{
    if (_Inside(&_Val)) {
        unsigned _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend)
            _Reserve(1);
        ((std::allocator<unsigned int> *)this)->construct((unsigned int *)_Mylast, (const unsigned int &)_Myfirst[_Idx]);
    } else {
        if (_Mylast == _Myend)
            _Reserve(1);
        _Alval.construct(_Mylast, _Val);
    }
    ++_Mylast;
}
