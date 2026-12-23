// @ 0x1023c8b0 exact
// _Tree_buy::_Buynode(TupleBytecodeInfo&&) from the TupleBytecodeInfo set in dpcdbg.obj.
// build: ltcg
#include "pool.h"
#include <set>

namespace DebugInfoClasses {
struct CDPCDbgInfoGenerator {
    struct TupleBytecodeInfo { unsigned int a, b, c; bool operator<(const TupleBytecodeInfo &) const; };
};
}

typedef DebugInfoClasses::CDPCDbgInfoGenerator::TupleBytecodeInfo Tbi;
typedef UTCPoolAllocator<8, std::_Tree_node<Tbi, void *> > TbiNodeAlloc;

extern "C" __declspec(nothrow) void opaque_construct(void *_Ptr, const Tbi *_Val);

namespace std {
// The node construct is a call in the original: keep it out of line, and make its
// body opaque (a call) so the node pointer cannot stay in a scratch register.
template <> __declspec(noinline)
void _Alloc_construct::_Fn<TbiNodeAlloc, Tbi, Tbi>(
    _Wrap_int, TbiNodeAlloc &, Tbi *_Ptr, Tbi &&_Val)
{
    opaque_construct(_Ptr, &_Val);
}
}

typedef std::set<Tbi, std::less<Tbi>, UTCPoolAllocator<8, Tbi> > TbiSet;
template class std::set<Tbi, std::less<Tbi>, UTCPoolAllocator<8, Tbi> >;
