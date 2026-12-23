// @ 0x101e0d90 forced frame align pad
// std::_Hash member from ReachingName.obj: insert of a must-ownership map node.
#include "pool.h"
#include <unordered_map>
#include <utility>

struct tagBV;

namespace ReachingName {
class ReachingNameAnalyzer {
public:
    class SymRegPairHash {
    public:
        size_t operator()(const std::pair<unsigned long, unsigned long> &) const;
    };
};
}

typedef std::pair<std::pair<unsigned long, unsigned long>, tagBV *> BVKeyPair;
typedef std::pair<const std::pair<unsigned long, unsigned long>, tagBV *> BVValue;
typedef std::_Umap_traits<std::pair<unsigned long, unsigned long>, tagBV *,
    std::_Uhash_compare<std::pair<unsigned long, unsigned long>,
        ReachingName::ReachingNameAnalyzer::SymRegPairHash,
        std::equal_to<std::pair<unsigned long, unsigned long> > >,
    UTCPoolAllocator<9, BVKeyPair>, false> BvTraits;
typedef std::_Hash<BvTraits> BvHash;

template class std::_Hash<BvTraits>;

template std::pair<BvHash::iterator, bool> BvHash::insert<BVKeyPair>(BVKeyPair &&);
