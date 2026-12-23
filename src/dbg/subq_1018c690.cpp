// @ 0x1018c690 exact
// Library vector member from dbg.obj.
#include "pool.h"
#include <vector>

namespace CodeViewInfo {
struct tagLocalIdAndGlobalIdPair {
    unsigned localId;
    unsigned globalId;
};
} // namespace CodeViewInfo

template class std::vector<CodeViewInfo::tagLocalIdAndGlobalIdPair,
    UTCPoolAllocator<8, CodeViewInfo::tagLocalIdAndGlobalIdPair> >;
