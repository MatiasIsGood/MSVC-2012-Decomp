// build: ltcg
// Library map template members from p2dpc.obj.
#include <map>
#include "pool.h"

struct ptrInfo { int v[9]; };

typedef std::_Tree_buy<std::pair<const unsigned int, ptrInfo>, UTCPoolAllocator<0, std::pair<unsigned int, ptrInfo> > > TreeBuy;
typedef std::_Tree_node<std::pair<const unsigned int, ptrInfo>, void *> Node;

// The original keeps the pool allocator's allocate out of line here.
template <> __declspec(noinline) Node *UTCPoolAllocator<0, Node>::allocate(size_t n) const
{
    return (Node *)getmem(0, n * sizeof(Node));
}

TreeBuy::_Nodeptr (TreeBuy::*g_buynode0)() = &TreeBuy::_Buynode0;

// @ 0x10238890 forced frame align pad
