// build: ltcg
// @ 0x1018b620 forced 0,4,5,6,7/1,2,3; frame align pad
// std::vector<unsigned long, UTCPoolAllocator<8, unsigned long> >::push_back(unsigned long &&)
// from dbg.obj. The std pieces are declared by hand so the calls keep the original's ICF-folded
// names: vector<unsigned long, UTCPoolAllocator<4, ...> >::_Inside, this vector's _Reserve,
// allocator<unsigned int>::construct.
#include "pool.h"

namespace std {

template<class _Ty, class _Alloc> class vector {
protected:
    bool _Inside(const _Ty *) const;
    void _Reserve(unsigned);
public:
    template<class _Ty2, class _Alloc2> friend class vector;
    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
    _Alloc _Alval;
    void push_back(_Ty &&);
};

template<class _Ty> class allocator {
public:
    typedef _Ty value_type;
    void construct(_Ty *, const _Ty &);
};

}

typedef std::vector<unsigned long, UTCPoolAllocator<8, unsigned long> > UlongVec8;
typedef std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > UlongVec4;

__declspec(noinline) void UlongVec8::_Reserve(unsigned)
{
    // constant-count clone: the count is never read; the three fields may change
    unsigned long *p = _Myfirst;
    _Myend = p + 1;
    _Mylast = p;
    _Myfirst = p;
}

__declspec(noinline) void std::allocator<unsigned int>::construct(unsigned int *_Ptr, const unsigned int &_Val)
{
    ::new ((void *)_Ptr) unsigned int(_Val);
}

void UlongVec8::push_back(unsigned long &&_Val)
{
    if (((const UlongVec4 *)this)->_Inside(&_Val)) {
        unsigned _Idx = (unsigned)(&_Val - _Myfirst);
        if (_Mylast == _Myend)
            _Reserve(1);
        // the kept COMDAT is allocator<unsigned int>::construct: rebind, do not convert
        ((std::allocator<unsigned int> *)&_Alval)->construct((unsigned int *)_Mylast,
            *(const unsigned int *)&_Myfirst[_Idx]);
    } else {
        if (_Mylast == _Myend)
            _Reserve(1);
        ((std::allocator<unsigned int> *)&_Alval)->construct((unsigned int *)_Mylast,
            *(const unsigned int *)&_Val);
    }
    ++_Mylast;
}
