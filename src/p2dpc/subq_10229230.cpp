// @ 0x10229230 open 85% regalloc: post-call 8-byte copy reads the temp directly instead of through the returned sret pointer (reverse order); frame 8 vs 0xc
// Library algorithm from p2dpc.obj: copy on vector<bool> iterators.
#include <vector>
#include <algorithm>

typedef std::_Vb_iterator<std::_Wrap_alloc<std::allocator<unsigned int> > > VbIt;

template VbIt std::copy<VbIt, VbIt>(VbIt, VbIt, VbIt);
