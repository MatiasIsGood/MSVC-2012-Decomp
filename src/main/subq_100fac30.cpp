// @ 0x100fac30 exact
// std::vector<MEMALLO *, UTCPoolAllocator<48, MEMALLO *> >::_Reserve from main.obj.
// The original's _Grow_to call was ICF-folded onto
// vector<unsigned int, UTCPoolAllocator<8, unsigned int> >::_Grow_to, and its _Xlen onto
// vector<char, allocator<char> >::_Xlen, so they are reached by those names.
#include "pool.h"
#include <vector>

struct MEMALLO;

typedef std::vector<MEMALLO *, UTCPoolAllocator<48, MEMALLO *> > MallocVec;
typedef std::vector<unsigned int, UTCPoolAllocator<8, unsigned int> > UintVec;

// _Grow_to is protected; a derived class names it with a using-declaration.
struct _UintVec : UintVec {
    using UintVec::_Grow_to;
};

#pragma warning(disable: 4483)
extern "C" __declspec(noreturn) void __cdecl __identifier("?_Xlen@?$vector@DV?$allocator@D@std@@@std@@IBEXXZ")();

template<>
void MallocVec::_Reserve(unsigned _Count)
{	// ensure room for _Count new elements, grow exponentially
    if (_Unused_capacity() < _Count)
        {	// need more room, try to increase
        if (max_size() - size() < _Count)
            __identifier("?_Xlen@?$vector@DV?$allocator@D@std@@@std@@IBEXXZ")();
        _Reallocate(((_UintVec *)this)->_Grow_to(size() + _Count));
        }
}

// _Reserve is protected; expose it to odr-use the specialization above
struct _MallocVec : MallocVec {
    static void (_MallocVec::*_Reserve_ptr())(unsigned)
    {
        return &_MallocVec::_Reserve;
    }
};
void (_MallocVec::*g_100fac30_p)(unsigned) = _MallocVec::_Reserve_ptr();

template UintVec::size_type UintVec::_Grow_to(UintVec::size_type) const;
template void MallocVec::_Reallocate(MallocVec::size_type);
