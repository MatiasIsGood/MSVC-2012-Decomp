// build: ltcg
// @ 0x1023d140 open 89% regalloc: c2 reserves ebx as base pointer here, so _Myhead cannot stay in a callee-saved register as in the original (this build spills this and reuses edi); the iterator operator== is inlined in this best-percentage variant and the frame has a 4-byte pad (frame:align=pad applies, 4 bytes added). Same wall as the sibling 0x1023d080.
// std::_Tree<_Tset_traits<TupleBytecodeInfo, less, UTCPoolAllocator<8, ...>,
// false>>::_Insert_nohint<TupleBytecodeInfo &&, _Nil> from dpcdbg.obj.
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <set>
#include <utility>

namespace DebugInfoClasses {
struct CDPCDbgInfoGenerator {
    struct TupleBytecodeInfo {
        unsigned int a, b, c;
        bool operator<(const TupleBytecodeInfo &) const;
    };
};
}

typedef DebugInfoClasses::CDPCDbgInfoGenerator::TupleBytecodeInfo Tbi;
typedef std::set<Tbi, std::less<Tbi>, UTCPoolAllocator<8, Tbi> > TbiSet;

// Instantiates _Insert_nohint through the rvalue insert, as in the original.
void TbiInsert(TbiSet &_Set, Tbi &_Val)
{
    _Set.insert(std::move(_Val));
}

template class std::set<Tbi, std::less<Tbi>, UTCPoolAllocator<8, Tbi> >;
