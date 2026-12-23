// @ 0x1018e6e0 exact
// std::vector<unsigned int, UTCPoolAllocator<8, unsigned int> >::_Reserve from typeSysInterface.obj.
// The original's _Xlen call carries vector<char, allocator<char> >'s ICF-folded name.
#include "pool.h"
#include <vector>

typedef std::vector<unsigned int, UTCPoolAllocator<8, unsigned int> > UintVec;

#pragma warning(disable: 4483)
extern "C" __declspec(noreturn) void __cdecl __identifier("?_Xlen@?$vector@DV?$allocator@D@std@@@std@@IBEXXZ")();

template<>
void UintVec::_Reserve(unsigned _Count)
{	// ensure room for _Count new elements, grow exponentially
    if (_Unused_capacity() < _Count)
        {	// need more room, try to increase
        if (max_size() - size() < _Count)
            __identifier("?_Xlen@?$vector@DV?$allocator@D@std@@@std@@IBEXXZ")();
        _Reallocate(_Grow_to(size() + _Count));
        }
}

// _Reserve is protected; expose it to odr-use the specialization above
struct _UintVec : UintVec {
    static void (_UintVec::*_Reserve_ptr())(unsigned)
    {
        return &_UintVec::_Reserve;
    }
};
void (_UintVec::*g_1018e6e0_p)(unsigned) = _UintVec::_Reserve_ptr();

template UintVec::size_type UintVec::_Grow_to(UintVec::size_type) const;
template void UintVec::_Reallocate(UintVec::size_type);
