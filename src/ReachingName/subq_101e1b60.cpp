// Library unordered_map member from ReachingName.obj:
// std::_Hash<...>::_Check_size, the table-growing check.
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

// @ 0x101e1b60 forced frame align pad
template class std::_Hash<MustOwnershipTraits>;
