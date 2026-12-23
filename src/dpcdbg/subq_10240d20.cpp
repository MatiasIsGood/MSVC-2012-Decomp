// build: ltcg
// @ 0x10240d20 open 89% other: c2 stages the second construct argument in the parameter slot and shares one call where the original keeps two calls
// std::vector<unsigned long, std::allocator<unsigned long> >::push_back(const unsigned long &)
// from dpcdbg.obj. The std pieces are declared by hand so the calls keep the
// original's ICF-folded names: allocator<unsigned int>::construct.
#include <new>

namespace std {

template<class _Ty, class _Alloc> class vector {
protected:
    bool _Inside(const _Ty *) const;
    void _Reserve(unsigned);
public:
    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
    _Alloc _Alval;
    void push_back(const _Ty &);
};

template<class _Ty> class allocator {
public:
    typedef _Ty value_type;
    void construct(_Ty *, const _Ty &);
};

}

typedef std::vector<unsigned long, std::allocator<unsigned long> > UlongVec;

__declspec(noinline) void UlongVec::_Reserve(unsigned)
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

void UlongVec::push_back(const unsigned long &_Val)
{
    if (_Inside(&_Val)) {
        unsigned _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend)
            _Reserve(1);
        ((std::allocator<unsigned int> *)&_Alval)->construct((unsigned int *)_Mylast, (const unsigned int &)_Myfirst[_Idx]);
    } else {
        if (_Mylast == _Myend)
            _Reserve(1);
        ((std::allocator<unsigned int> *)&_Alval)->construct((unsigned int *)_Mylast, (const unsigned int &)_Val);
    }
    ++_Mylast;
}
