// build: ltcg
// @ 0x1023d080 open 83% regalloc: _Myhead stays in edi (original: ebx) and this is spilled, so only esi/edi are saved and the loop condition is rotated; c2 reserves ebx and refuses reg:__Wherenode$1=ebx
// std::set<BytecodeRange, ...>::_Insert_nohint from dpcdbg.obj.
// _Nil_obj is the empty _Nil the insert helper is called with; it has no public
// name, so it is spelled with the address of the original's byte (0x103fa954).
#define _HAS_EXCEPTIONS 0
#define _Nil_obj g_103fa954
#include "pool.h"
#include <set>

namespace DebugInfoClasses {
struct BytecodeRange { unsigned int a, b; bool operator<(const BytecodeRange &) const; };
}

typedef std::set<DebugInfoClasses::BytecodeRange, std::less<DebugInfoClasses::BytecodeRange>, UTCPoolAllocator<8, DebugInfoClasses::BytecodeRange> > RangeSet;
typedef std::_Tree_val<std::_Tree_simple_types<DebugInfoClasses::BytecodeRange> > RangeTree;

namespace std {

// Declared only: no body in the TU, so the iterator comparison stays a call.
template<>
bool _Tree_const_iterator<RangeTree>::operator==(
    const _Tree_const_iterator<RangeTree> &_Right) const;

}

template class std::set<DebugInfoClasses::BytecodeRange, std::less<DebugInfoClasses::BytecodeRange>, UTCPoolAllocator<8, DebugInfoClasses::BytecodeRange> >;
