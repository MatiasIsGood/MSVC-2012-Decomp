// @ 0x10240d80 forced frame align pad
// build: ltcg
// std::vector<const DEFRANGESYMHLSL *, UTCPoolAllocator<8, ...> >::push_back(T &&) from dpcdbg.obj.
// The std pieces are declared by hand so the calls keep the original's ICF-folded names:
// vector<unsigned long>::_Inside, vector<tagSYM *>::_Reserve, allocator<unsigned int>::construct.
#include "pool.h"

struct DEFRANGESYMHLSL;
struct tagSYM;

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

typedef std::vector<const DEFRANGESYMHLSL *, UTCPoolAllocator<8, const DEFRANGESYMHLSL *> > DefRangeVec;
typedef std::vector<unsigned long, std::allocator<unsigned long> > UlongVec;
typedef std::vector<tagSYM *, UTCPoolAllocator<8, tagSYM *> > SymVec;

__declspec(noinline) void SymVec::_Reserve(unsigned)
{
    // constant-count clone: the count is never read; the three fields may change
    _Ty *p = _Myfirst;
    _Myend = p + 1;
    _Mylast = p;
    _Myfirst = p;
}

__declspec(noinline) void std::allocator<unsigned int>::construct(unsigned int *_Ptr, const unsigned int &_Val)
{
    ::new ((void *)_Ptr) unsigned int(_Val);
}

void DefRangeVec::push_back(const DEFRANGESYMHLSL *&&_Val)
{
    if (((const UlongVec *)this)->_Inside((const unsigned long *)&_Val)) {
        unsigned _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend)
            ((SymVec *)this)->_Reserve(1);
        ((std::allocator<unsigned int> *)&_Alval)->construct((unsigned int *)_Mylast, (const unsigned int &)_Myfirst[_Idx]);
    } else {
        if (_Mylast == _Myend)
            ((SymVec *)this)->_Reserve(1);
        ((std::allocator<unsigned int> *)&_Alval)->construct((unsigned int *)_Mylast, (const unsigned int &)_Val);
    }
    ++_Mylast;
}
