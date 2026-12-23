// build: ltcg
// @ 0x10240530 forced 0,1,2,3,4,5; frame align pad
// std::vector<const DEFRANGESYMHLSL *, UTCPoolAllocator<8, const DEFRANGESYMHLSL *> >::_Buy
// from dpcdbg.obj. The original link kept vector<char>'s _Xlen as the name of the
// ICF-folded body, so the call below goes through it.
#include "pool.h"
#include <vector>

struct DEFRANGESYMHLSL;

typedef std::vector<const DEFRANGESYMHLSL *, UTCPoolAllocator<8, const DEFRANGESYMHLSL *> > DefRangeVec;
typedef std::vector<char, std::allocator<char> > CharVec;

namespace std {
template<> __declspec(noinline) void CharVec::_Xlen() const
{
    _Xlength_error("vector<T> too long");
}
}

// A derived class reaches the protected members of vector.
struct CharVecAccess : CharVec {
    void Xlen() const { _Xlen(); }
};

namespace std {
template<> __declspec(noinline) bool DefRangeVec::_Buy(size_type _Capacity)
{
    this->_Myfirst = pointer();
    this->_Mylast = pointer();
    this->_Myend = pointer();

    if (_Capacity == 0)
        return (false);
    if (max_size() < _Capacity)
        ((const CharVecAccess *)this)->Xlen();
    this->_Myfirst = this->_Getal().allocate(_Capacity);
    this->_Mylast = this->_Myfirst;
    this->_Myend = this->_Myfirst + _Capacity;
    return (true);
}
}

struct DefRangeVecAccess : DefRangeVec {
    bool Buy(unsigned n) { return _Buy(n); }
};

void UseBuy(DefRangeVecAccess *v, unsigned n) { v->Buy(n); }
