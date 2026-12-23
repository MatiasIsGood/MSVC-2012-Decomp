// @ 0x1018c000 open 97% layout: the _Xlength_error block of the too-long test sits inline after
// the compare; the original has it at the start of the cold area, before the rebalance blocks.
// The set instantiation alone gives every instruction, and _Xlength_error stays an import call.
// std::_Tree<std::_Tset_traits<unsigned long, std::less<unsigned long>,
//     UTCPoolAllocator<4, unsigned long>, false> >::_Insert_at<std::_Nil> from dbg.obj:
// the set insert rebalance (_Lrotate/_Rrotate) and the too-long check.
#include "pool.h"
#include <set>

template class std::set<unsigned long, std::less<unsigned long>, UTCPoolAllocator<4, unsigned long> >;
