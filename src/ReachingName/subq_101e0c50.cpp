// @ 0x101e0c50 open 56%
// std::_Hash<_Umap_traits<pair<unsigned long, unsigned long>, tagBV *, ...> >::_Insert
// (insert of a node that already exists in the list) from ReachingName.obj.
// The original's inline decisions (kept _End, _Uhash_compare::operator() and the
// list iterator comparison as calls, inlined the splice) come from its profile;
// this build makes the opposite choices at several sites.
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
typedef std::unordered_map<SymRegPair, tagBV *,
    ReachingName::ReachingNameAnalyzer::SymRegPairHash, std::equal_to<SymRegPair>,
    UTCPoolAllocator<9, std::pair<SymRegPair, tagBV *> > > MustOwnershipMap;

void InsertProbe(MustOwnershipMap &map, const SymRegPair &key, tagBV *value)
{
    map.insert(std::make_pair(key, value));
}
