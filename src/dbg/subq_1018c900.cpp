// @ 0x1018c900 exact
// std::vector<CodeViewInfo::tagLocalIdAndGlobalIdPair, UTCPoolAllocator<8, ...> >::_Reserve
// from dbg.obj (the local/global id table of the CodeView emitter). The original's
// _Xlen call was ICF-folded onto vector<char>::_Xlen, so it is called by that name.
#include "pool.h"
#include <vector>

namespace CodeViewInfo {
struct tagLocalIdAndGlobalIdPair {
    unsigned localId;
    unsigned globalId;
};
} // namespace CodeViewInfo

typedef std::vector<CodeViewInfo::tagLocalIdAndGlobalIdPair,
                    UTCPoolAllocator<8, CodeViewInfo::tagLocalIdAndGlobalIdPair> > LocalIdVec;

#pragma warning(disable: 4483)
extern "C" __declspec(noreturn) void __cdecl __identifier("?_Xlen@?$vector@DV?$allocator@D@std@@@std@@IBEXXZ")();

template<>
void LocalIdVec::_Reserve(unsigned _Count)
{	// ensure room for _Count new elements, grow exponentially
    if (_Unused_capacity() < _Count)
        {	// need more room, try to increase
        if (max_size() - size() < _Count)
            __identifier("?_Xlen@?$vector@DV?$allocator@D@std@@@std@@IBEXXZ")();
        _Reallocate(_Grow_to(size() + _Count));
        }
}

// _Reserve is protected; expose it to odr-use the specialization above
struct _LocalIdVec : LocalIdVec {
    static void (_LocalIdVec::*_Reserve_ptr())(unsigned)
    {
        return &_LocalIdVec::_Reserve;
    }
};
void (_LocalIdVec::*g_1018c900_p)(unsigned) = _LocalIdVec::_Reserve_ptr();

template LocalIdVec::size_type LocalIdVec::_Grow_to(LocalIdVec::size_type) const;
template void LocalIdVec::_Reallocate(LocalIdVec::size_type);
