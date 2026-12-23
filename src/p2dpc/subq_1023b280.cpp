// @ 0x1023b280 open 98% frame: the original frame is 4 bytes larger (sub esp,0x1c vs 0x18) with the unused slot below the locals; c2force frame:align=pad adds the pad above them and shifts every local, so it cannot be proven
#include <vector>

typedef std::_Wrap_alloc<std::allocator<unsigned int> > VbAlloc;
typedef std::_Vb_const_iterator<VbAlloc> VbConstIt;
typedef std::_Vb_iterator<VbAlloc> VbIt;

// The original keeps _Vb_const_iterator::operator!= out of line ...
template<>
__declspec(noinline) bool VbConstIt::operator!=(const VbConstIt& _Right) const
{
    return (!(*this == _Right));
}

// ... and inlines _Vb_iterator::operator+ (leaving the base operator+= a call).
template<>
__forceinline VbIt VbIt::operator+(difference_type _Off) const
{
    VbIt _Tmp = *this;
    return (_Tmp += _Off);
}

template class std::vector<bool, std::allocator<bool> >;
