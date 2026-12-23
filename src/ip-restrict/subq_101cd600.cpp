// build: ltcg /D_HAS_EXCEPTIONS=0
// Library tree members from ip-restrict.obj.
#include "pool.h"
#include <map>
#include <utility>

namespace InterProceduralRestrictAnalysis {
class RestrictnessNode;
}

typedef std::pair<const unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *> SymbolEntry;
typedef std::_Tree_val<std::_Tree_simple_types<SymbolEntry> > SymbolTree;

// The original keeps both of these as calls instead of inlining them.
namespace std {
template <> __declspec(noinline) bool less<unsigned long>::operator()(
    const unsigned long &left, const unsigned long &right) const
{
    return left < right;
}

template <> __declspec(noinline) bool _Tree_const_iterator<SymbolTree>::operator==(
    const _Tree_const_iterator<SymbolTree> &right) const
{
    return this->_Ptr == right._Ptr;
}
}

// @ 0x101cd600 exact
template class std::map<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *, std::less<unsigned long>,
    UTCPoolAllocator<45, std::pair<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *> > >;
