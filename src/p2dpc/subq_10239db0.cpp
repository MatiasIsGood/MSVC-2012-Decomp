// build: ltcg
// @ 0x10239db0 open 93%
// std::vector<bool>::_Insert_n from p2dpc.obj. The original inlines
// _Vb_iterator::operator+ but keeps the base _Vb_const_iterator::operator+= as a call.
#include <vector>

typedef std::_Wrap_alloc<std::allocator<unsigned int> > VbAlloc;
typedef std::_Vb_const_iterator<VbAlloc> VbConstIt;
typedef std::_Vb_iterator<VbAlloc> VbIt;

namespace std {
// Declared only: no body in the TU, so the call stays a call and an opaque one.
template<> VbConstIt &VbConstIt::operator+=(difference_type _Off);

template<> __forceinline VbIt &VbIt::operator+=(difference_type _Off)
{
    *(_Mybase *)this += _Off;
    return *this;
}

template<> __forceinline VbIt VbIt::operator+(difference_type _Off) const
{
    VbIt _Tmp = *this;
    return (_Tmp += _Off);
}
}

template class std::vector<bool>;
