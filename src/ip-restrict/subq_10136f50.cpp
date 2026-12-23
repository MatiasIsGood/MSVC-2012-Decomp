// build: ltcg /D_HAS_EXCEPTIONS=0
// @ 0x10136f50 open 57% inline: the original keeps less<unsigned int> (folded from less<unsigned long>), the tree iterator comparisons (folded to _String_const_iterator's name) and the ++/-- helpers as calls; the header instantiation inlines them differently and the profile moved the lower/upper-bound paths to the cold area
// Library tree members from ip-restrict.obj: the hinted insert of the restrictness map.
#include "pool.h"
#include <map>
#include <utility>
#include <string>

namespace InterProceduralRestrictAnalysis {
class RestrictnessNode;
}

typedef std::pair<const unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *> SymbolEntry;
typedef std::_Tree_val<std::_Tree_simple_types<SymbolEntry> > SymbolTree;

// The original keeps these as calls under their folded names instead of inlining them.
namespace std {
template <> __declspec(noinline) bool less<unsigned int>::operator()(
    const unsigned int &left, const unsigned int &right) const
{
    return left < right;
}

template <> __declspec(noinline) bool _String_const_iterator<_String_val<_Simple_types<char> > >::operator==(
    const _String_const_iterator<_String_val<_Simple_types<char> > > &right) const
{
    return this->_Ptr == right._Ptr;
}
}

template class std::map<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *, std::less<unsigned long>,
    UTCPoolAllocator<45, std::pair<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *> > >;
