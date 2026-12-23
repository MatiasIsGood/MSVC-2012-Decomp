// build: ltcg
// @ 0x10240c60 exact
// std::set<BytecodeRange, ...>::insert (std::_Tree member) from dpcdbg.obj.
// _Nil_obj is the empty _Nil the insert helper is called with; it has no public name, so it is
// spelled with the address of the original's byte (0x103fa954), which is what the comparison
// knows it by.
#define _Nil_obj g_103fa954
#include "pool.h"
#include <set>

namespace DebugInfoClasses {
struct BytecodeRange { unsigned int a, b; bool operator<(const BytecodeRange &) const; };
}
typedef std::set<DebugInfoClasses::BytecodeRange, std::less<DebugInfoClasses::BytecodeRange>, UTCPoolAllocator<8, DebugInfoClasses::BytecodeRange> > RangeSet;
template class std::set<DebugInfoClasses::BytecodeRange, std::less<DebugInfoClasses::BytecodeRange>, UTCPoolAllocator<8, DebugInfoClasses::BytecodeRange> >;
