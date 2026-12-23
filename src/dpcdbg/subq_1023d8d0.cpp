// @ 0x1023d8d0 forced 0,2,1,3; frame align pad
// std::set<BytecodeRange, less, UTCPoolAllocator<8>>::insert(first, last): range insert,
// one value at a time through the set's own insert(const value_type &) overload.
#include "pool.h"
#include <set>

namespace DebugInfoClasses {
struct BytecodeRange { unsigned int a, b; bool operator<(const BytecodeRange &) const; };
}

typedef std::set<DebugInfoClasses::BytecodeRange, std::less<DebugInfoClasses::BytecodeRange>,
    UTCPoolAllocator<8, DebugInfoClasses::BytecodeRange> > RangeSet;
typedef std::_Tree_val<std::_Tree_simple_types<DebugInfoClasses::BytecodeRange> > RangeTreeVal;
typedef std::_Tree_const_iterator<RangeTreeVal> RangeIter;

// The original calls the iterator comparison out of line; the header defines it inline,
// so this specialization declaration keeps it an external call.
template<> bool RangeIter::operator!=(const RangeIter &) const;

template void RangeSet::insert<RangeIter>(RangeIter, RangeIter);
