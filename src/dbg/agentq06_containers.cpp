// @ 0x1018bf10 forced conv ??$_Insert_nohint@ABKU_Nil@std@@@?$_Tree@V?$_Tset_traits@KU?$less@K@std@@V?$UTCPoolAllocator@$03K@@$0A@@std@@@std@@IAE?AU?$pair@V?$_Tree_const_iterator@V?$_Tree_val@U?$_Tree_simple_types@K@std@@@std@@@std@@_N@1@_NABKU_Nil@1@@Z dead=2
// @ 0x1018c710 exact
// @ 0x1018c9b0 forced 0,2,3,4,5,1
// @ 0x100fe710 exact
// Library container members from dbg.obj, instantiated from the compiler's own headers.
// _Nil_obj is the empty _Nil the insert helpers are called with; it has no public name, so it is spelled with the
// address of the original's byte (0x103fa8f9), which is what the comparison knows it by.
#define _Nil_obj g_103fa8f9
#include "pool.h"
#include <set>
#include <unordered_map>
#include <vector>

namespace Stl {
class ByteStringHash {};
struct ByteStringEqualTo {};
} // namespace Stl

namespace CodeViewInfo {
struct tagLocalIdAndGlobalIdPair {
    unsigned localId;
    unsigned globalId;
};
} // namespace CodeViewInfo

template class std::set<unsigned long, std::less<unsigned long>, UTCPoolAllocator<4, unsigned long> >;

typedef std::vector<unsigned long, UTCPoolAllocator<8, unsigned long> > ULongVec;
template ULongVec::iterator ULongVec::insert<ULongVec::iterator>(ULongVec::const_iterator, ULongVec::iterator, ULongVec::iterator);

typedef std::vector<CodeViewInfo::tagLocalIdAndGlobalIdPair, UTCPoolAllocator<8, CodeViewInfo::tagLocalIdAndGlobalIdPair> > LocalIdVec;
template LocalIdVec::size_type LocalIdVec::_Grow_to(LocalIdVec::size_type) const;

typedef std::_Umap_traits<const char *, unsigned,
                          std::_Uhash_compare<const char *, Stl::ByteStringHash, Stl::ByteStringEqualTo>,
                          UTCPoolAllocator<4, std::pair<const char *, unsigned> >, false> StringOffsetTraits;
typedef std::_Hash<StringOffsetTraits> StringOffsetHash;
template void StringOffsetHash::_Init(StringOffsetHash::size_type);
