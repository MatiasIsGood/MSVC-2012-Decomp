// build: ltcg
// @ 0x10130840 forced 0,1,5,7,8,9,6/2,3,4; frame align pad
// std::vector<TypeSystem::MergedDec2Def, UTCPoolAllocator<38, MergedDec2Def> >::push_back(
//     const MergedDec2Def &) from typeSysBuild.obj. The std pieces are declared by hand so the
// calls keep the original's ICF-folded names: _Reserve is
// vector<TypeSystem::OriginalTR, UTCPoolAllocator<38, OriginalTR> >::_Reserve (a count-1 clone
// that never reads its argument), and the allocator's construct for an lvalue stays out of line.
#include <new>
#include <utility>

namespace TypeSystem {
struct MergedDec2Def { int field_0; int field_4; };
struct OriginalTR { int field_0; int field_4; };
}

template <class T> class UTCPoolAllocatorBase {
public:
    typedef T *pointer;
    template <class U> __declspec(noinline) void construct(pointer const p, U &&value) const
    { new ((void *)p) T(std::forward<U>(value)); }
    void construct(pointer const p, const T &value) const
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
    bool _Inside(const _Ty *_Ptr) const
    { return (_Ptr < _Mylast && _Myfirst <= _Ptr); }
    void _Reserve(unsigned);
public:
    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
    void push_back(const _Ty &);
};

}

typedef std::vector<TypeSystem::MergedDec2Def, UTCPoolAllocator<38, TypeSystem::MergedDec2Def> > MergedVec;
typedef std::vector<TypeSystem::OriginalTR, UTCPoolAllocator<38, TypeSystem::OriginalTR> > TRVec;

template<> void MergedVec::push_back(const TypeSystem::MergedDec2Def &_Val)
{
    if (!_Inside(&_Val))
    {
        if (_Mylast == _Myend)
            ((TRVec *)this)->_Reserve(1);
        this->construct(_Mylast, _Val);
    }
    else
    {
        unsigned _Idx = (unsigned)(&_Val - _Myfirst);
        if (_Mylast == _Myend)
            ((TRVec *)this)->_Reserve(1);
        this->construct(_Mylast, _Myfirst[_Idx]);
    }
    ++_Mylast;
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
