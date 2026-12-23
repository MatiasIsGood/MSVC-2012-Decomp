// @ 0x1018c7a0 exact
// _Uninit_def_fill_n for the CodeView local/global id pairs, from dbg.obj.
#include "pool.h"
#include <memory>

namespace CodeViewInfo {
struct tagLocalIdAndGlobalIdPair {
    unsigned localId;
    unsigned globalId;
};
} // namespace CodeViewInfo

template void std::_Uninit_def_fill_n<CodeViewInfo::tagLocalIdAndGlobalIdPair *, unsigned int,
    UTCPoolAllocator<8, CodeViewInfo::tagLocalIdAndGlobalIdPair>,
    CodeViewInfo::tagLocalIdAndGlobalIdPair>(CodeViewInfo::tagLocalIdAndGlobalIdPair *, unsigned int,
    std::_Wrap_alloc<UTCPoolAllocator<8, CodeViewInfo::tagLocalIdAndGlobalIdPair> > &,
    CodeViewInfo::tagLocalIdAndGlobalIdPair *,
    std::_Nonscalar_ptr_iterator_tag);
