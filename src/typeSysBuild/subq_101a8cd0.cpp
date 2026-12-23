// build: ltcg
// @ 0x101a8cd0 open 87% layout: the original's profile keeps the two construct calls apart (ours tail-merges the shared push/call, 8 bytes) and has a 4-byte frame pad; ftail/tailmerge forces could not reach the site
// std::vector<TypeSystem::TRP *, UTCPoolAllocator<36, TypeSystem::TRP *> >::push_back from typeSysBuild.obj.
// The std pieces are declared by hand so the calls keep the original's ICF-folded names:
// vector<unsigned long, UTCPoolAllocator<4, unsigned long> >::_Inside and
// std::allocator<unsigned int>::construct, while _Reserve is our own noinline clone.
#include "pool.h"

namespace TypeSystem { class TRP; }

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

template<class _Ty> class allocator {
public:
    typedef _Ty value_type;
    void construct(_Ty *, const _Ty &);
};

}

typedef std::vector<TypeSystem::TRP *, UTCPoolAllocator<36, TypeSystem::TRP *> > TRPVec;

__declspec(noinline) void TRPVec::_Reserve(unsigned)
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

void TRPVec::push_back(TypeSystem::TRP *const &_Val)
{
    if (((const std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > *)this)->_Inside((const unsigned long *)&_Val))
    {
        unsigned _Idx = (unsigned)(&_Val - _Myfirst);
        if (_Mylast == _Myend)
            _Reserve(1);
        ((std::allocator<unsigned int> *)this)->construct((unsigned int *)_Mylast, (const unsigned int &)_Myfirst[_Idx]);
        ++_Mylast;
    }
    else
    {
        if (_Mylast == _Myend)
            _Reserve(1);
        ((std::allocator<unsigned int> *)this)->construct((unsigned int *)_Mylast, (const unsigned int &)_Val);
        ++_Mylast;
    }
}