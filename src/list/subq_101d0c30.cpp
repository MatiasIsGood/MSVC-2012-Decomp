// build: ltcg
// @ 0x101d0c30 forced frame align pad
// _Tree_buy::_Buynode0 (head node) from the TupleBytecodeInfo set; the
// original COMDAT is shared with the tagMOD map's copy.
#include "pool.h"
#include <set>

namespace DebugInfoClasses {
struct CDPCDbgInfoGenerator {
    struct TupleBytecodeInfo { unsigned int a, b, c; bool operator<(const TupleBytecodeInfo &) const; };
};
}
typedef DebugInfoClasses::CDPCDbgInfoGenerator::TupleBytecodeInfo Tbi;

// The original keeps this allocate out of line.
template <>
__declspec(noinline)
std::_Tree_node<Tbi, void *> *UTCPoolAllocator<8, std::_Tree_node<Tbi, void *> >::allocate(size_t n) const
{
    return (std::_Tree_node<Tbi, void *> *)getmem(8, n * sizeof(std::_Tree_node<Tbi, void *>));
}

template class std::set<Tbi, std::less<Tbi>, UTCPoolAllocator<8, Tbi> >;
