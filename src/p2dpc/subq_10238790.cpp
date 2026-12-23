// build: ltcg
// @ 0x10238790 forced 0,1,2,3,4,5
// std::vector<unsigned int, std::allocator<bool> >::_Buy from p2dpc.obj.
// The original link kept vector<char>'s _Xlen as the name of this ICF-folded
// body, so the call below goes through it.
#include <vector>

typedef std::vector<unsigned int, std::allocator<bool> > UIntVec;
typedef std::vector<char, std::allocator<char> > CharVec;

namespace std {
template<> __declspec(noreturn, noinline) void CharVec::_Xlen() const
{
    _Xlength_error("vector<T> too long");
}
}

// A derived class reaches the protected members of vector.
struct CharVecAccess : CharVec {
    __declspec(noreturn) void Xlen() const { _Xlen(); }
};

namespace std {
template<> __declspec(noinline) unsigned int *_Allocate<unsigned int>(size_t _Count, unsigned int *)
{
    void *_Ptr = 0;
    if (_Count == 0)
        ;
    else if (((size_t)(-1) / sizeof(unsigned int) < _Count))
        _Xbad_alloc();
    else
        _Ptr = ::operator new(_Count * sizeof(unsigned int));
    return ((unsigned int *)_Ptr);
}

template<> __declspec(noinline) bool UIntVec::_Buy(size_type _Capacity)
{
    this->_Myfirst = pointer();
    this->_Mylast = pointer();
    this->_Myend = pointer();

    if (_Capacity == 0)
        return (false);
    if (((size_type)(-1) / sizeof(value_type)) < _Capacity)
        ((const CharVecAccess *)this)->Xlen();
    this->_Myfirst = (pointer)_Allocate<unsigned int>(_Capacity, (unsigned int *)0);
    this->_Mylast = this->_Myfirst;
    this->_Myend = this->_Myfirst + _Capacity;
    return (true);
}
}

struct UIntVecAccess : UIntVec {
    bool Buy(unsigned n) { return _Buy(n); }
};

void UseBuy(UIntVecAccess *v, unsigned n) { v->Buy(n); }
