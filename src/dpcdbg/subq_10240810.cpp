// @ 0x10240810 forced 0,1,2,3,4; frame align pad
// std::vector<tagSYM *, UTCPoolAllocator<8, tagSYM *>>::_Reserve, from dpcdbg.obj.
// The original is an LTCG clone whose _Count was folded to 1, and its calls were folded
// by the linker onto the surviving identical COMDATs, so they are named exactly here.
#include "pool.h"
#include <vector>

struct tagSYM;

typedef std::vector<tagSYM *, UTCPoolAllocator<8, tagSYM *> > SymVector;

#pragma warning(disable: 4483)
extern "C" __declspec(noreturn) void __cdecl __identifier("?_Xlen@?$vector@DV?$allocator@D@std@@@std@@IBEXXZ")();

// The linker folded _Grow_to onto vector<unsigned long>'s COMDAT; this reaches that exact
// member (protected, hence the derived class), and the layouts are the same three pointers.
struct UlongVector : std::vector<unsigned long, std::allocator<unsigned long> > {
    static __forceinline unsigned GrowTo(std::vector<unsigned long, std::allocator<unsigned long> > *v, unsigned n)
    {
        return ((UlongVector *)v)->_Grow_to(n);
    }
};

template<>
void SymVector::_Reserve(unsigned)
{
    if (_Unused_capacity() < 1) {
        if (max_size() - size() < 1)
            __identifier("?_Xlen@?$vector@DV?$allocator@D@std@@@std@@IBEXXZ")();
        _Reallocate(UlongVector::GrowTo((std::vector<unsigned long, std::allocator<unsigned long> > *)this, size() + 1));
    }
}

template class std::vector<tagSYM *, UTCPoolAllocator<8, tagSYM *> >;
