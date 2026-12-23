// @ 0x10240c90 exact
// _Tree::insert(_Ty&&) from the TupleBytecodeInfo set in dpcdbg.obj.
// build: ltcg
// The VC11 header's std::_Nil_obj static is the byte at g_103fa954 in the
// original object; rename it so the reference carries that address name.
#define _Nil_obj g_103fa954
#include "pool.h"
#include <set>

namespace DebugInfoClasses {
struct CDPCDbgInfoGenerator {
    struct TupleBytecodeInfo { unsigned int a, b, c; bool operator<(const TupleBytecodeInfo &) const; };
};
}
typedef std::set<DebugInfoClasses::CDPCDbgInfoGenerator::TupleBytecodeInfo, std::less<DebugInfoClasses::CDPCDbgInfoGenerator::TupleBytecodeInfo>, UTCPoolAllocator<8, DebugInfoClasses::CDPCDbgInfoGenerator::TupleBytecodeInfo> > TbiSet;
template class std::set<DebugInfoClasses::CDPCDbgInfoGenerator::TupleBytecodeInfo, std::less<DebugInfoClasses::CDPCDbgInfoGenerator::TupleBytecodeInfo>, UTCPoolAllocator<8, DebugInfoClasses::CDPCDbgInfoGenerator::TupleBytecodeInfo> >;
