// build: ltcg
// @ 0x102292e0 forced frame align pad
// std::_Tree<std::_Tmap_traits<unsigned int, ptrInfo, ...> >::insert<_Valty> from p2dpc.obj.
#include "pool.h"
#include <map>

struct ptrInfo { int v[9]; };

typedef std::_Tree<std::_Tmap_traits<unsigned int, ptrInfo, std::less<unsigned int>,
    UTCPoolAllocator<0, std::pair<unsigned int, ptrInfo> >, false> > PtrTree;

// inserting a pair whose key is not const goes through the insert<_Valty> member template
void InsertPtrInfo(PtrTree *tree, std::pair<unsigned int, ptrInfo> &&val)
{
    tree->insert(std::move(val));
}
