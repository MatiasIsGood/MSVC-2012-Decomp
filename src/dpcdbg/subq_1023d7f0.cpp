// build: ltcg
// @ 0x1023d7f0 forced frame align pad
// std::_Tree<std::_Tmap_traits<tagSYM *, tagSYMBOL *, ...> >::insert<_Valty> from dpcdbg.obj.
#include "pool.h"
#include <map>

struct tagSYM;
struct tagSYMBOL;

typedef std::_Tree<std::_Tmap_traits<tagSYM *, tagSYMBOL *, std::less<tagSYM *>,
    UTCPoolAllocator<0, std::pair<tagSYM *, tagSYMBOL *> >, true> > TagTree;

// inserting a pair whose key is not const goes through the insert<_Valty> member template
void TagTreeInsert(TagTree *tree, std::pair<tagSYM *, tagSYMBOL *> &&val)
{
    tree->insert(std::move(val));
}

// The original's _Buynode call carries the name of the _Buynode<std::pair<unsigned int, unsigned int> >
// instantiation: the linker folded the identical pair-copying nodes and kept that name. Emit and keep it
// so our link keeps it too.
typedef std::_Tree_node<std::pair<const unsigned int, unsigned int>, void *> UintNode;
typedef std::_Tree_buy<std::pair<const unsigned int, unsigned int>,
    UTCPoolAllocator<0, std::pair<unsigned int, unsigned int> > > UintTreeBuy;

#pragma inline_depth(0)
UintNode *UintBuynode(UintTreeBuy *buy, std::pair<unsigned int, unsigned int> &&val)
{
    return buy->_Buynode(std::move(val));
}
#pragma inline_depth()

void *g_uint_buynode = (void *)&UintBuynode;
