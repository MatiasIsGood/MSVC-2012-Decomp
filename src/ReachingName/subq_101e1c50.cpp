// @ 0x101e1c50 forced inline ??9?$_List_unchecked_const_iterator@V?$_List_val@U?$_List_simple_types@U?$pair@$$CBU?$pair@KK@std@@PAUtagBV@@@std@@@std@@@std@@U_Iterator_base0@2@@std@@QBE_NABV01@@Z no; inline ??8?$_List_unchecked_const_iterator@V?$_List_val@U?$_List_simple_types@U?$pair@$$CBU?$pair@KK@std@@PAUtagBV@@@std@@@std@@@std@@U_Iterator_base0@2@@std@@QBE_NABV01@@Z no
// std::_Hash<_Umap_traits<pair<unsigned long, unsigned long>, tagBV *, ...> >::_Reinsert
// (reinsert every element after the table grew) from ReachingName.obj.
#include <unordered_map>
#include <utility>
#include "pool.h"

struct tagBV;

namespace ReachingName {
class ReachingNameAnalyzer {
public:
    class SymRegPairHash {
    public:
        size_t operator()(const std::pair<unsigned long, unsigned long> &p) const
        {
            return p.first + (p.second << 16);
        }
    };
};
}

typedef std::pair<unsigned long, unsigned long> SymRegPair;
typedef std::_Umap_traits<SymRegPair, tagBV *,
    std::_Uhash_compare<SymRegPair, ReachingName::ReachingNameAnalyzer::SymRegPairHash, std::equal_to<SymRegPair> >,
    UTCPoolAllocator<9, std::pair<SymRegPair, tagBV *> >, false> MustOwnershipTraits;

template class std::_Hash<MustOwnershipTraits>;
