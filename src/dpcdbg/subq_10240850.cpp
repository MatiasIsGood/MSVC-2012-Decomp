// @ 0x10240850 forced 0,1,2,3,4
// std::vector<unsigned long, std::allocator<unsigned long> >::_Reserve, from dpcdbg.obj.
// The original is an LTCG clone whose _Count was folded to 1, and the _Xlen it calls
// was ICF-folded onto the identical vector<char> one, so it is named exactly here.
#include <vector>

#pragma warning(disable: 4483)
extern "C" __declspec(noreturn) void __cdecl __identifier("?_Xlen@?$vector@DV?$allocator@D@std@@@std@@IBEXXZ")(void);

template <>
void std::vector<unsigned long, std::allocator<unsigned long> >::_Reserve(unsigned int)
{
	if (this->_Unused_capacity() < 1)
	{
		if (this->max_size() - this->size() < 1)
			__identifier("?_Xlen@?$vector@DV?$allocator@D@std@@@std@@IBEXXZ")();
		this->_Reallocate(this->_Grow_to(this->size() + 1));
	}
}

// _Reserve is protected; expose it to odr-use the specialization above
struct _Vec_ulong : std::vector<unsigned long, std::allocator<unsigned long> >
{
	static void (_Vec_ulong::*_Reserve_ptr())(unsigned int)
	{
		return &_Vec_ulong::_Reserve;
	}
};

void (_Vec_ulong::*g_10240850_p)(unsigned int) = _Vec_ulong::_Reserve_ptr();
