// @ 0x1018b5d0 forced 0,2,4,5,1,3; frame align pad
// std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> >::_Buy from dbg.obj.
// The original link kept vector<char>'s _Xlen as the name of the ICF-folded body,
// so the call below goes through it.
#include "pool.h"
#include <vector>

typedef std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > UlongVec;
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
template<> __declspec(noinline) bool UlongVec::_Buy(size_type _Capacity)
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

struct UlongVecAccess : UlongVec {
    bool Buy(unsigned n) { return _Buy(n); }
};

void UseBuy(UlongVecAccess *v, unsigned n) { v->Buy(n); }
