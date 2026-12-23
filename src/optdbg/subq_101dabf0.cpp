// build: ltcg /EHs-c-
// @ 0x101dabf0 exact
// std::_Hash<std::_Umap_traits<std::pair<unsigned long, unsigned long>, tagBV *,
//     std::_Uhash_compare<..., ReachingNameAnalyzer::SymRegPairHash, std::equal_to<...> >,
//     UTCPoolAllocator<9, std::pair<std::pair<unsigned long, unsigned long>, tagBV *> >, false> >::_Hash.
#include "pool.h"
#include <vector>
#include <list>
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
typedef std::_Umap_traits<std::pair<unsigned long, unsigned long>, tagBV *, std::_Uhash_compare<std::pair<unsigned long, unsigned long>, ReachingName::ReachingNameAnalyzer::SymRegPairHash, std::equal_to<std::pair<unsigned long, unsigned long> > >, UTCPoolAllocator<9, std::pair<std::pair<unsigned long, unsigned long>, tagBV *> >, false> BvTraits;
typedef std::_List_base_types<std::pair<const std::pair<unsigned long, unsigned long>, tagBV *>,
    UTCPoolAllocator<9, std::pair<std::pair<unsigned long, unsigned long>, tagBV *> > > BvListTypes;

// The original keeps the list base constructor as an out-of-line call.
template <> __declspec(noinline) std::_List_alloc<false, BvListTypes>::_List_alloc(
    const std::_List_alloc<false, BvListTypes>::_Alloc &) {
    this->_Myhead = _Buyheadnode();
}

template class std::_Hash<BvTraits>;
