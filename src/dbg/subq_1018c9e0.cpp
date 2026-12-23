// build: ltcg
// @ 0x1018c9e0 exact
// std::vector<CodeViewInfo::tagLocalIdAndGlobalIdPair,
//     UTCPoolAllocator<8, CodeViewInfo::tagLocalIdAndGlobalIdPair> >::_Umove:
// the move-construct helper vector calls when it grows, from dbg.obj.
#include "pool.h"
#include <vector>

namespace CodeViewInfo {
struct tagLocalIdAndGlobalIdPair {
    unsigned localId;
    unsigned globalId;
};
} // namespace CodeViewInfo

typedef std::vector<CodeViewInfo::tagLocalIdAndGlobalIdPair,
                    UTCPoolAllocator<8, CodeViewInfo::tagLocalIdAndGlobalIdPair> > LocalIdVec;

void __fastcall collect_local_ids(LocalIdVec &ids, CodeViewInfo::tagLocalIdAndGlobalIdPair id)
{
    ids.reserve(4);
    ids.push_back(id);
}
