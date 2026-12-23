// build: ltcg
// @ 0x1017c5b0 open 57% inline: the original inlines the first map-pointer _Uninit_copy and both _Uninit_def_fill_n loops in the warm path (calls them only in the cold piece), while the header instantiation keeps all four out of line; the cold piece also needs its profile placement
// std::deque<tagNODE *, UTCPoolAllocator<28, tagNODE *> >::_Growmap(unsigned int) from node.obj.
#include <deque>
#include "pool.h"

struct tagNODE;

typedef std::deque<tagNODE *, UTCPoolAllocator<28, tagNODE *> > NodeDeque;

template void NodeDeque::_Growmap(unsigned int);
