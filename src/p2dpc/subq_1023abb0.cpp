// @ 0x1023abb0 forced 0,1,2,3,4,5,6
// std::vector<bool, std::allocator<bool> >::_Trim(unsigned) from p2dpc.obj.
// _Xlen stays a call in the original, so its body is kept out of this file.
#include <vector>

template<> void std::vector<bool, std::allocator<bool> >::_Xlen() const;

template class std::vector<bool, std::allocator<bool> >;
